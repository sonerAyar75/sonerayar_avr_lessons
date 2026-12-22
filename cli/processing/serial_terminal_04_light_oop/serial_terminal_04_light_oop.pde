// SERIAL TERMINAL – Soner Ayar 

import javax.swing.JFileChooser;
import java.awt.Frame;
import processing.serial.*;
import java.util.*;
import java.awt.datatransfer.*;
import java.awt.dnd.*;
import java.awt.*;


Serial myPort;
boolean connected;
String[] ports;
int portIndex = 0;
int[] baudRates = {9600, 19200, 38400, 57600, 115200, 250000};
int baudIndex = 0;

PFont font;
ArrayList<String> lines = new ArrayList<String>();
int maxLines = 500;

String inputLine = "";
ArrayList<String> history = new ArrayList<String>();
int histIndex = -1;

boolean showTimestamp = false;
boolean autoScroll = true;
int scrollOffset = 0;
int terminalTop;
int lineHeight = 13;
int padding = 8;

String portName = "";
int lastRefreshTime = 0;

// BUTTON ARRAY
// -------------------------------------------------
ArrayList<Button> buttons = new ArrayList<Button>();

// SETUP
// -------------------------------------------------
void setup() {
  size(414, 620);
  PImage icon = loadImage("icon.png");
  if (icon != null) surface.setIcon(icon);
  surface.setTitle("Serial Terminal Lite");
  surface.setResizable(false);

  font = createFont("Consolas", 12);
  textFont(font);

  refreshPorts();
  connected = false;
  addLine("Cross platform serial terminal by Soner Ayar.");

  setupButtons();
}

// SETUP BUTTONS
// -----------------------------------------------------------------------
void setupButtons() {
  int y = padding;
  int leftX = padding;
  int w = 68;
  int h = 22;
  int gap = 4;

  terminalTop = padding + h + gap;

  // 0 – Port info -> only info box - not a button
  
  // 1 – " < "
  leftX += w + gap;
  buttons.add(new Button(leftX, y, w/4, h, "<",
    () -> { if (myPort == null) portIndex = (portIndex - 1 + ports.length) % ports.length; }));

  // 2 – " > "
  leftX += w/4 + gap;
  buttons.add(new Button(leftX, y, w/4, h, ">",
    () -> { if (myPort == null) portIndex = (portIndex + 1) % ports.length; }));

  // 3 – Baud
  leftX += w/4 + gap;
  buttons.add(new Button(leftX, y, w, h, "",
    () -> { if (myPort == null) { baudIndex = (baudIndex + 1) % baudRates.length; addLine("Baud: " + baudRates[baudIndex]); }}));

  // 4 – Connect / Disconnect
  leftX += w + gap;
  buttons.add(new Button(leftX, y, w, h, "",
    () -> { if (myPort == null) connectPort(); else disconnectPort(); }));

  // 5 – Clear
  leftX += w + gap;
  buttons.add(new Button(leftX, y, w, h, "Clear",
    () -> lines.clear()));

  // 6 – Save Log
  leftX += w + gap;
  buttons.add(new Button(leftX, y, w, h, "Save Log",
    () -> saveLog()));
}


// DRAW
// -------------------------------------------------
void draw() {
  background(30);

  // 500 ms'de bir port listesini yenile
  if (millis() - lastRefreshTime > 500) {
    refreshPorts();
    lastRefreshTime = millis();
  }

  drawControlBar();
  drawTerminal();
  drawScrollbar();
}

// DRAW CONTRO BAR
// ------------------------------------------------------------------------------------------
void drawControlBar() {
  int y = padding;
  int leftX = padding;
  int w = 68;
  int h = 22;

  // Port info box (green if connected)
  fill(myPort != null ? color(0, 255, 0, 100) : 65);
  rect(leftX, y, w, h, 4);
  fill(#00FF88);
  textAlign(CENTER, CENTER);
  textSize(13);
  text(myPort != null ? portName : ports[portIndex], leftX + 35, y + h/2);

  // Dinamik labels (Baud & Connect)
  buttons.get(2).label = baudRates[baudIndex] + "";
  buttons.get(3).label = myPort == null ? "Open" : "Close";

  // Draw all Buttons
  for (Button b : buttons) b.draw();
}

// DRAW TERMINAL
// --------------------------------------------------------------------------------------------
void drawTerminal() {
  int termY = terminalTop;
  int termH = height - termY - padding;
  fill(0);
  stroke(70);
  rect(padding, termY, width - padding*2, termH, 5);

  fill(0, 255, 120);
  textAlign(LEFT, TOP);
  textSize(12);

  int visible = termH / lineHeight;
  int start = max(0, lines.size() - visible - scrollOffset);

  pushMatrix();
  translate(padding + 6, termY + 6);
  visible -= 1;

  for (int i = 0; i < visible && (start + i) < lines.size(); i++) {
    String line = lines.get(start + i);
    float maxW = width - padding*2 - 30;
    if (textWidth(line) > maxW) {
      text(line.substring(0, (int)(maxW / textWidth("m")) - 1) + "...", 0, i * lineHeight);
    } else {
      text(line, 0, i * lineHeight);
    }
  }

  text("> " + inputLine + (frameCount % 30 < 15 ? "_" : " "), 0, (min(visible, lines.size() - start)) * lineHeight);
  popMatrix();

  if (autoScroll) scrollOffset = 0;
}

// DRAW SCROLLBAR
// -------------------------------------------------------------------------------
void drawScrollbar() {
  int termH = height - terminalTop - 70;
  int visible = termH / lineHeight;
  if (lines.size() <= visible) return;

  int barX = width - padding - 8;
  int barY = terminalTop;
  int barH = termH;
  int thumbH = max(20, (int)(barH * visible / (float)lines.size()));
  int maxScroll = max(0, lines.size() - visible);
  int thumbY = barY + (int)(scrollOffset * (barH - thumbH) / (float)maxScroll);

  fill(60);
  noStroke();
  rect(barX, barY, 6, barH, 3);
  fill(130);
  rect(barX, thumbY, 6, thumbH, 3);
}

// MOUSE CLICK ACTION
// ------------------------------------------------------------------------------
void mousePressed() {
  for (Button b : buttons) {
    if (b.contains(mouseX, mouseY)) {
      b.run();
      break;
    }
  }
}

// MOUSE WHEEL ACTION
// ------------------------------------------------------------------------------
void mouseWheel(MouseEvent e) {
  int termH = height - terminalTop - padding;
  int visible = termH / lineHeight;
  scrollOffset += e.getCount();
  scrollOffset = constrain(scrollOffset, 0, max(0, lines.size() - visible));
  autoScroll = scrollOffset == 0;
}

// KEY PRESS ACTIONS -> using keycode is important for escapes.
// ------------------------------------------------------------------------------
void keyPressed() {
  if (keyCode == java.awt.event.KeyEvent.VK_UP) {
    if (history.size() > 0) {
      histIndex = histIndex == -1 ? history.size() - 1 : max(0, histIndex - 1);
      inputLine = history.get(histIndex);
    }
    return;
  }
  
  if (keyCode == java.awt.event.KeyEvent.VK_DOWN) {
    if (history.size() > 0 && histIndex != -1) {
      histIndex = min(history.size() - 1, histIndex + 1);
      inputLine = histIndex < history.size() ? history.get(histIndex) : "";
    }
    return;
  }
  
  if (keyCode == java.awt.event.KeyEvent.VK_BACK_SPACE && inputLine.length() > 0) {
    inputLine = inputLine.substring(0, inputLine.length() - 1);
    return;
  }
  
  if (keyCode == java.awt.event.KeyEvent.VK_ENTER) {
    sendInput();
    return;
  }
  
  if (key == CODED || key == '\0') return;
  
  // Sadece yazdırılabilir ASCII karakterleri kabul et
  if (key >= 32 && key <= 126 || key == '\n' || key == '\t') {
    inputLine += key;
  }
}

// SEND INPUT on ENTER
// -------------------------------------------------------------------------
void sendInput() {
  if (inputLine.isEmpty()) return;
  if (myPort != null) myPort.write(inputLine + "\n");
  else addLine("Not connected: " + inputLine);

  if (history.isEmpty() || !history.get(history.size() - 1).equals(inputLine))
    history.add(inputLine);
  if (history.size() > 200) history.remove(0);
  histIndex = -1;
  inputLine = "";
  autoScroll = true;
  scrollOffset = 0;
}

// REFRESH PORTS
// -------------------------------------------------
int oldPortsLength = 0;

void refreshPorts() {
  String[] newPorts = Serial.list();
  ports = newPorts.length == 0 ? new String[]{"No ports"} : newPorts;
  portIndex = constrain(portIndex, 0, ports.length - 1);

  if (oldPortsLength > newPorts.length && portName != null && !portName.isEmpty()) {
    boolean still = false;
    for (String p : newPorts) if (portName.equals(p)) { still = true; break; }
    if (!still) {
      addLine("Port disappeared: " + portName + " — disconnecting.");
      disconnectPort();
      portIndex = 0;
    }
  }
  oldPortsLength = newPorts.length;
}

// CONNECT PORTS
// -----------------------------------------------------------------------------------
void connectPort() {
  if (ports.length == 0 || ports[0].equals("No ports")) { addLine("No port."); return; }
  try {
    if (myPort != null) myPort.stop();
    myPort = new Serial(this, ports[portIndex], baudRates[baudIndex]);
    myPort.bufferUntil('\n');
    addLine("Connected: " + ports[portIndex] + " @ " + baudRates[baudIndex]);
    portName = ports[portIndex];
  } catch (Exception e) {
    myPort = null;
    addLine("Failed: " + e.getMessage());
  }
}

// DISCONNECT PORTS
// -----------------------------------------------------------------------------------
void disconnectPort() {
  if (myPort != null) {
    try { myPort.stop(); } catch (Exception ignored) {}
    addLine("Disconnected.");
    myPort = null;
  }
  portName = "";
}

void serialEvent(Serial p) {
  try {
    String in = p.readStringUntil('\n');
    if (in != null) {
      in = in.trim();
      if (!in.isEmpty()) addLine(in);
    }
  } catch (Exception e) {
    addLine("RX error: " + e.getMessage());
  }
}

void addLine(String s) {
  String out = showTimestamp ?
    "[" + nf(hour(), 2) + ":" + nf(minute(), 2) + ":" + nf(second(), 2) + "] " + s : s;
  lines.add(out);
  if (lines.size() > maxLines) lines.remove(0);
  if (autoScroll) scrollOffset = 0;
}

void saveLog() {
  try {
    JFileChooser chooser = new JFileChooser();
    chooser.setDialogTitle("Select folder and filename to save log");
    String ts = year() + nf(month(), 2) + nf(day(), 2) + "_" + nf(hour(), 2) + nf(minute(), 2) + nf(second(), 2);
    chooser.setSelectedFile(new java.io.File("serial_log_" + ts + ".txt"));
    if (chooser.showSaveDialog(null) != JFileChooser.APPROVE_OPTION) {
      addLine("Save canceled.");
      return;
    }
    java.io.File f = chooser.getSelectedFile();
    saveStrings(f.getAbsolutePath(), lines.toArray(new String[0]));
    addLine("Log saved: " + f.getName());
  } catch (Exception e) {
    addLine("Save failed: " + e.getMessage());
  }
}
