// SERIAL TERMINAL – Soner Ayar (Büyük Ekran + Button Sınıfı + Güvenli Tuşlar + Ek Özellikler)
// Processing 4.4.10 Java

import javax.swing.JFileChooser;
import java.awt.Frame;
import processing.serial.*;
import java.util.*;
import java.awt.datatransfer.*;
import java.awt.dnd.*;
import java.awt.*;

Serial myPort;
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
int lineHeight = 18;
int padding = 8;

String portName = "";
int lastRefreshTime = 0;

// -------------------------------------------------
//  BUTON SINIFI
// -------------------------------------------------
class Button {
  float x, y, w, h;
  String label;
  Runnable action;
  boolean enabled = true;

  Button(float x, float y, float w, float h, String label, Runnable action) {
    this.x = x;  this.y = y;  this.w = w;  this.h = h;
    this.label = label;
    this.action = action;
  }

  boolean contains(float mx, float my) {
    return enabled && mx >= x && mx <= x + w && my >= y && my <= y + h;
  }

  void run() {
    if (action != null) action.run();
  }

  void draw() {
    boolean hover = contains(mouseX, mouseY);
    fill(hover ? 65 : 45);
    stroke(hover ? #00FF88 : 90);
    strokeWeight(hover ? 2 : 1);
    rect(x, y, w, h, 4);

    fill(hover ? #00FF88 : #00CC66);
    textAlign(CENTER, CENTER);
    textSize(14);
    text(label, x + w/2, y + h/2);
  }
}

// -------------------------------------------------
ArrayList<Button> buttons = new ArrayList<Button>();

void setup() {
  size(1000, 620);
  PImage icon = loadImage("icon.png");
  if (icon != null) surface.setIcon(icon);
  surface.setTitle("CML - Cross Platform Serial Terminal by Soner Ayar");
  surface.setResizable(false);

  font = createFont("Consolas", 14);
  textFont(font);

  refreshPorts();
  addLine("CML - Cross platform serial terminal written with Processing 4.4.10 Java. Soner Ayar @ 25.11.12");

  setupButtons();
  println("Ready!");
}

// -------------------------------------------------
//  BUTONLARIN OLUŞTURULMASI (BÜYÜK EKRAN + EKSTRA BUTONLAR)
// -------------------------------------------------
void setupButtons() {
  int y = padding;
  int h = 26;
  int gap = 8;
  int w = 110;

  terminalTop = padding + h + gap;

  // Sol: <, >, Connect
  float leftX = padding + 148;
  buttons.add(new Button(leftX, y, w/4, h, "<",
    () -> { if (myPort == null) portIndex = (portIndex - 1 + ports.length) % ports.length; }));
  leftX += w/4 + gap;
  buttons.add(new Button(leftX, y, w/4, h, ">",
    () -> { if (myPort == null) portIndex = (portIndex + 1) % ports.length; }));
  leftX += w/4 + gap;
  buttons.add(new Button(leftX, y, w, h, "",
    () -> { if (myPort == null) connectPort(); else disconnectPort(); }));

  // Sağ: Clear, Save Log, Load Log, Copy All, TS, Baud
  float rightX = width - padding - w;
  buttons.add(new Button(rightX, y, w, h, "Clear",
    () -> lines.clear()));
  rightX -= w + gap;
  buttons.add(new Button(rightX, y, w, h, "Save Log",
    () -> saveLog()));
  rightX -= w + gap;
  buttons.add(new Button(rightX, y, w, h, "Load Log",
    () -> loadLog()));
  rightX -= w + gap;
  buttons.add(new Button(rightX, y, w, h, "Copy All",
    () -> copyToClipboard()));
  rightX -= w + gap;
  buttons.add(new Button(rightX, y, w, h, "",
    () -> { showTimestamp = !showTimestamp; addLine("Timestamp " + (showTimestamp ? "ON" : "OFF")); }));
  rightX -= w + gap;
  buttons.add(new Button(rightX, y, w, h, "",
    () -> { if (myPort == null) { baudIndex = (baudIndex + 1) % baudRates.length; addLine("Baud: " + baudRates[baudIndex]); }}));
}

// -------------------------------------------------
void draw() {
  background(30);

  if (millis() - lastRefreshTime > 500) {
    refreshPorts();
    lastRefreshTime = millis();
  }

  drawControlBar();
  drawTerminal();
  drawScrollbar();
}

// -------------------------------------------------
void drawControlBar() {
  int y = padding;
  int h = 26;

  // Port info kutusu
  fill(myPort != null ? color(0, 255, 0, 100) : 65);
  rect(padding, y, 140, h, 4);
  fill(#00FF88);
  textAlign(CENTER, CENTER);
  textSize(16);
  text(myPort != null ? portName + " | " + baudRates[baudIndex] : ports[portIndex], padding + 70, y + h/2);

  // Dinamik etiketler
  buttons.get(2).label = myPort == null ? "Connect" : "Disconnect";
  buttons.get(4).label = showTimestamp ? "TS: ON" : "TS: OFF";
  buttons.get(5).label = baudRates[baudIndex] + "";

  // Butonları çiz
  for (Button b : buttons) b.draw();
}

// -------------------------------------------------
void mousePressed() {
  for (Button b : buttons) {
    if (b.contains(mouseX, mouseY)) {
      b.run();
      break;
    }
  }
}

// -------------------------------------------------
void drawTerminal() {
  int termY = terminalTop;
  int termH = height - termY - padding;
  fill(22);
  stroke(70);
  rect(padding, termY, width - padding*2, termH, 5);

  fill(0, 255, 120);
  textAlign(LEFT, TOP);
  textSize(14);

  int visible = termH / lineHeight;
  int start = max(0, lines.size() - visible - scrollOffset);

  pushMatrix();
  translate(padding + 10, termY + 10);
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

  int blink = (millis() / 500) % 2;
  String cursor = blink == 0 ? "█" : " ";
  text("> " + inputLine + cursor, 0, (min(visible, lines.size() - start)) * lineHeight);
  popMatrix();

  if (autoScroll) scrollOffset = 0;
}

// -------------------------------------------------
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

  fill(60); noStroke(); rect(barX, barY, 6, barH, 3);
  fill(130); rect(barX, thumbY, 6, thumbH, 3);
}

// -------------------------------------------------
void mouseWheel(MouseEvent e) {
  int termH = height - terminalTop - padding;
  int visible = termH / lineHeight;
  scrollOffset += e.getCount();
  scrollOffset = constrain(scrollOffset, 0, max(0, lines.size() - visible));
  autoScroll = scrollOffset == 0;
}

// -------------------------------------------------
//  GÜVENLİ keyPressed()
// -------------------------------------------------
void keyPressed() {
  if (keyCode == java.awt.event.KeyEvent.VK_BACK_SPACE) {
    if (inputLine.length() > 0) {
      inputLine = inputLine.substring(0, inputLine.length() - 1);
    }
    return;
  }

  if (keyCode == java.awt.event.KeyEvent.VK_ENTER) {
    sendInput();
    return;
  }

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

  if (key == CODED) return;

  if (key >= 32 && key <= 126) {
    inputLine += key;
  }
}

// -------------------------------------------------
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

// -------------------------------------------------
//  YENİ: Log Yükle
// -------------------------------------------------
void loadLog() {
  try {
    JFileChooser chooser = new JFileChooser();
    chooser.setDialogTitle("Select log file to load");
    if (chooser.showOpenDialog(null) != JFileChooser.APPROVE_OPTION) {
      addLine("Load canceled.");
      return;
    }
    File f = chooser.getSelectedFile();
    String[] loaded = loadStrings(f);
    lines.clear();
    for (String l : loaded) lines.add(l);
    addLine("Loaded: " + f.getName());
    scrollOffset = 0;
    autoScroll = true;
  } catch (Exception e) {
    addLine("Load failed: " + e.getMessage());
  }
}

// -------------------------------------------------
//  YENİ: Tüm logu panoya kopyala
// -------------------------------------------------
void copyToClipboard() {
  StringBuilder sb = new StringBuilder();
  for (String line : lines) sb.append(line).append("\n");
  StringSelection selection = new StringSelection(sb.toString());
  Clipboard clipboard = Toolkit.getDefaultToolkit().getSystemClipboard();
  clipboard.setContents(selection, selection);
  addLine("Log copied to clipboard.");
}

// -------------------------------------------------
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
