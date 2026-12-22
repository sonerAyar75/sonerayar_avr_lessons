/**
  Serial CMD-like Terminal for Processing
  - List serial ports, connect/disconnect
  - Terminal view with scroll, timestamp option
  - Input line, send on Enter, history with Up/Down
  - Clear log, Save log
  - Baud rate field
  Usage: paste into Processing (Java mode) and run.
*/

import processing.serial.*;
import java.util.*;

Serial myPort;
String[] ports;
int portIndex = 0;
int baud = 9600;

PFont f;
ArrayList<String> lines = new ArrayList<String>();
int maxLines = 2000;

String inputLine = "";
ArrayList<String> history = new ArrayList<String>();
int histIndex = -1;

boolean showTimestamp = true;
int lineHeight = 16;
int margin = 8;
int terminalTop;

boolean autoScroll = true;
int scrollOffset = 0;

void setup() {
  size(900, 500);
  f = createFont("Monospaced", 12);
  textFont(f);
  terminalTop = 50;
  refreshPorts();
  frameRate(30);
  addLine("[INFO] Terminal started. Ports refreshed.");
}

void draw() {
  background(30);
  drawHeader();
  drawTerminal();
  drawInputArea();
  drawButtons();
}

void drawHeader() {
  fill(200);
  textSize(14);
  textAlign(LEFT, CENTER);
  //text("Serial Terminal - sonerAyar", margin, 38);
  textSize(12);
  text("Ports: " + (ports.length>0 ? ports[portIndex] : "No ports found") , 270, 20);
  text("Baud: " + baud, 520, 18);
  text("Timestamp: " + (showTimestamp ? "ON" : "OFF"), 650, 18);
}

void drawTerminal() {
  // terminal background
  int tH = height - terminalTop - 70;
  fill(10);
  stroke(70);
  rect(margin, terminalTop, width - margin*2, tH);
  // show lines with scrolling
  pushClip(margin+2, terminalTop+2, width - margin*2 - 4, tH - 4);
  fill(255);
  textAlign(LEFT, TOP);
  //textSize(12);
  textSize(12);
  int visible = (tH - 8) / lineHeight+5;
  int start = max(0, max(0, lines.size() - visible - scrollOffset));
  for (int i = 0; i < visible && (start + i) < lines.size(); i++) {
    String s = lines.get(start + i);
    text(s, margin+10, terminalTop + 6 + i*lineHeight);
  }
  popClip();
}

void drawInputArea() {
  // input background
  int y = height - 50;
  fill(20);
  stroke(80);
  rect(margin, y, width - margin*2, 40);
  fill(255);
  textAlign(LEFT, CENTER);
  textSize(13);
  text("> " + inputLine + (frameCount % 30 < 15 ? "|" : " "), margin+10, y + 20);
  // instructions
  textSize(11);
  fill(140);
  textAlign(RIGHT, CENTER);
  text("Enter: send  |  Up/Down: history  |  Mouse wheel: scroll", width - margin - 10, y + 20);
}

void drawButtons() {
  // simple rectangular buttons
  int bx = margin;
  int by = 10;
  int bw = 100;
  int bh = 24;
  // Refresh ports
  drawButton(bx, by, bw, bh, "Refresh");
  // Prev port
  drawButton(bx+bw+6, by, 30, bh, "<");
  // Next port
  drawButton(bx+bw+6+36, by, 30, bh, ">");
  // Connect / Disconnect
  drawButton(bx+bw+6+36+36+6, by, 120, bh, myPort==null ? "Connect" : "Disconnect");
  // Clear
  drawButton(width-3*bw-30, by, bw, bh, "Clear");
  // Save
  drawButton(width-2*bw-18, by, bw, bh, "Save Log");
  // Toggle Timestamp
  drawButton(width-bw-6, by, bw, bh, showTimestamp ? "TS: ON" : "TS: OFF");
  // Baud input display (not text field, click to change)
  fill(200);
  textAlign(CENTER, CENTER);
  textSize(11);
  rectMode(CORNER);
  stroke(80);
  rect(520-40, by, 80, bh);
  fill(10);
  text(baud, 520, by + bh/2);
  rectMode(CORNER);
}

void drawButton(int x, int y, int w, int h, String label) {
  fill(50);
  stroke(100);
  rect(x, y, w, h, 4);
  fill(220);
  textAlign(CENTER, CENTER);
  textSize(11);
  text(label, x + w/2, y + h/2);
}

void mousePressed() {
  int bx = margin;
  int by = 10;
  int bw = 100;
  int bh = 24;
  // Refresh
  if (overRect(bx, by, bw, bh)) {
    refreshPorts();
    addLine("[INFO] Ports refreshed.");
    return;
  }
  // Prev port
  if (overRect(bx+bw+6, by, 30, bh)) {
    if (ports.length>0) {
      portIndex = (portIndex - 1 + ports.length) % ports.length;
    }
    return;
  }
  // Next port
  if (overRect(bx+bw+6+36, by, 30, bh)) {
    if (ports.length>0) {
      portIndex = (portIndex + 1) % ports.length;
    }
    return;
  }
  // Connect / Disconnect
  if (overRect(bx+bw+6+36+36+6, by, 120, bh)) {
    if (myPort==null) connectPort();
    else disconnectPort();
    return;
  }
  // Clear
  if (overRect(width-3*bw-30, by, bw, bh)) {
    lines.clear();
    addLine("[INFO] Cleared.");
    return;
  }
  // Save Log
  if (overRect(width-2*bw-18, by, bw, bh)) {
    saveLog();
    return;
  }
  // Toggle Timestamp
  if (overRect(width-bw-6, by, bw, bh)) {
    showTimestamp = !showTimestamp;
    addLine("[INFO] Timestamp " + (showTimestamp ? "enabled." : "disabled."));
    return;
  }
  // Baud area clicked -> cycle common bauds
  if (overRect(520-40, by, 80, bh)) {
    int[] commons = {9600, 19200, 38400, 57600, 115200, 250000};
    int idx = 0;
    for (int i=0;i<commons.length;i++) if (commons[i]==baud) idx = i;
    idx = (idx+1) % commons.length;
    baud = commons[idx];
    addLine("[INFO] Baud set to " + baud);
    return;
  }
}

void keyPressed() {
  if (keyCode == UP) {
    if (history.size()>0) {
      if (histIndex == -1) histIndex = history.size() - 1;
      else histIndex = max(0, histIndex - 1);
      inputLine = history.get(histIndex);
    }
    return;
  } else if (keyCode == DOWN) {
    if (history.size()>0 && histIndex != -1) {
      histIndex = min(history.size() - 1, histIndex + 1);
      inputLine = history.get(histIndex);
      if (histIndex == history.size() - 1) { /* keep */ }
    }
    return;
  } else if (key == BACKSPACE) {
    if (inputLine.length() > 0) {
      inputLine = inputLine.substring(0, inputLine.length()-1);
    }
    return;
  } else if (key == ENTER || key == RETURN) {
    sendInput();
    return;
  } else if (key == CODED) {
    // ignore other coded keys here
    return;
  } else {
    // printable chars
    if (key != '\u0000') inputLine += key;
  }
}

void sendInput() {
  if (inputLine.length() == 0) return;
  String toSend = inputLine;
  // append newline when sending (modify if you want CR/LF)
  if (myPort != null) {
    myPort.write(toSend + "\n");
    addLine("[TX] " + toSend);
  } else {
    addLine("[WARN] Not connected. (would send): " + toSend);
  }
  history.add(toSend);
  if (history.size() > 200) history.remove(0);
  histIndex = -1;
  inputLine = "";
  autoScroll = true;
  scrollOffset = 0;
}

void connectPort() {
  if (ports.length == 0) {
    addLine("[ERROR] No ports found.");
    return;
  }
  try {
    if (myPort != null) myPort.stop();
    myPort = new Serial(this, ports[portIndex], baud);
    myPort.bufferUntil('\n'); // get data line by line
    addLine("[INFO] Connected to " + ports[portIndex] + " @ " + baud);
  } catch(Exception e) {
    myPort = null;
    addLine("[ERROR] Could not open port: " + e.getMessage());
  }
}

void disconnectPort() {
  if (myPort != null) {
    myPort.stop();
    addLine("[INFO] Disconnected.");
    myPort = null;
  }
}

void serialEvent(Serial p) {
  try {
    String in = p.readString();
    if (in == null) return;
    // strip CR if needed
    in = in.replace("\r", "");
    String[] parts = split(in, '\n');
    for (String s : parts) {
      if (s.length() == 0) continue;
      addLine("[RX] " + s);
    }
  } catch(Exception e) {
    addLine("[ERROR] serialEvent: " + e.getMessage());
  }
}

void addLine(String s) {
  String out = s;
  if (showTimestamp) {
    String t = nf(hour(),2) + ":" + nf(minute(),2) + ":" + nf(second(),2);
    out = "[" + t + "] " + s;
  }
  lines.add(out);
  if (lines.size() > maxLines) {
    // remove earliest
    while (lines.size() > maxLines) lines.remove(0);
  }
  if (autoScroll) scrollOffset = 0;
}

void refreshPorts() {
  ports = Serial.list();
  if (ports == null) ports = new String[0];
  if (ports.length == 0) {
    ports = new String[] { "No ports" };
    portIndex = 0;
  } else {
    portIndex = constrain(portIndex, 0, ports.length-1);
  }
}

void saveLog() {
  String ts = year() + nf(month(),2) + nf(day(),2) + "_" + nf(hour(),2) + nf(minute(),2) + nf(second(),2);
  String filename = "serial_log_" + ts + ".txt";
  String[] arr = new String[lines.size()];
  arr = lines.toArray(arr);
  saveStrings(filename, arr);
  addLine("[INFO] Saved log to " + filename);
}

// helper: detect mouse over rect
boolean overRect(int x, int y, int w, int h) {
  return mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h;
}


// scroll with mouse wheel
void mouseWheel(MouseEvent event) {
  float e = event.getCount();
  scrollOffset += (int)e;
  scrollOffset = max(0, scrollOffset);
}

// simple clip push/pop (Processing doesn't have clip by default older versions; use push/pop matrix and mask)
void pushClip(int x, int y, int w, int h) {
  // Use hint(DISABLE_DEPTH_TEST) not needed; this is a basic approach: use clip only if available
  // Modern Processing has clip(); older maybe not — guard with try
  try { clip(x, y, w, h); } catch(Exception e) {}
}

void popClip() {
  try { noClip(); } catch(Exception e) {}
}
