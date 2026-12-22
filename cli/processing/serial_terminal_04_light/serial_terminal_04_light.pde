//SERIAL TERMINAL - Soner Ayar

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
int terminalTop;  // BUTONLAR -> padding + buttonH + padding -> 8+26+8 -> 42
int lineHeight = 13; // 18
int padding = 8;

Component dropComponent;

// Butonlar
float[] btnX, btnY, btnW, btnH;
String[] btnLabels;
Runnable[] btnActions;

String portName = "";
int lastRefreshTime = 0;  // refresh kontrolü

void setup() {
  size(414, 620);
  
  PImage icon = loadImage("icon.png");
  if(icon!=null) surface.setIcon(icon);
  
  surface.setTitle("Serial Terminal Lite");
  surface.setResizable(false);

  font = createFont("Consolas", 12);
  textFont(font);
  
  refreshPorts();
  connected = false;
  addLine("Cross platform serial terminal by Soner Ayar.");

  btnX = new float[8];
  btnY = new float[8];
  btnW = new float[8];
  btnH = new float[8];
  btnLabels = new String[8];
  btnActions = new Runnable[8];
  
  setupButtons();
}

public class Button{
  private int startX;
  private int startY;
  Button(int startX, int startY, int w, int h, String label){
    
  }
}

void setupButtons() {
  // <
  btnActions[0] = () -> { if (myPort == null) portIndex = (portIndex - 1 + ports.length) % ports.length; };
  // >
  btnActions[1] = () -> { if (myPort == null) portIndex = (portIndex + 1) % ports.length; };
  // baud
  btnActions[2] = () -> { if (myPort == null) { baudIndex = (baudIndex + 1) % baudRates.length; addLine("Baud: " + baudRates[baudIndex]); } };
  // connect
  btnActions[3] = () -> { if (myPort == null) connectPort(); else disconnectPort(); };
  // clear
  btnActions[4] = () -> { lines.clear(); };
  // save
  btnActions[5] = () -> saveLog();
  // ts
  // btnActions[6] = () -> { showTimestamp = !showTimestamp; addLine("Timestamp " + (showTimestamp ? "ON" : "OFF")); };
  
}

void draw() {
  background(30);
  
  //refresh her 500ms
  if(millis() - lastRefreshTime > 500) {
    refreshPorts();
    lastRefreshTime = millis();
  }
  
  drawControlBar();   // BUTONLAR + COM
  drawTerminal();
  drawScrollbar();
}

// BUTONLAR
void drawControlBar() {
  int y = padding;
  int leftX = padding;
  int w = 68; 
  int h = 22; //26
  int gap = 4;
  
  terminalTop = padding + h + gap;

  // Sol taraf:
  // port info box
  if(myPort != null) 
    fill(0, 255, 0, 100);
  else 
    fill(65);
    
  rect(leftX, y, w, h, 4);

  fill(#00FF88);
  textAlign(CENTER, CENTER);
  textSize(13);
  
  // Bağlıysa myPort üzerinden portName göster, bağlı değilse portIndex kullan
  text(myPort != null ? portName : ports[portIndex], leftX + 35, y + h/2);

  // <
  leftX += w + gap;
  drawButton(leftX, y, w/4, h, "<", 0);
  // >
  leftX += w/4 + gap;
  drawButton(leftX, y, w/4, h, ">", 1);
  // baud
  leftX += w/4 + gap;
  drawButton(leftX, y, w, h, baudRates[baudIndex] + "", 2);
  // connect
  leftX += w + gap;
  drawButton(leftX, y, w, h, myPort == null ? "Open" : "Close", 3);
  // clear
  leftX += w + gap;
  drawButton(leftX, y, w, h, "Clear", 4);
  // save
  leftX += w + gap;
  drawButton(leftX, y, w, h, "Save Log", 5);
  // ts
  //leftX += w + gap;
  //drawButton(leftX, y, w, h, showTimestamp ? "TS: ON" : "TS: OFF", 6);
  //rightX -= w + gap;
  
}

void drawButton(int x, int y, int w, int h, String label, int idx) {
  boolean hover = mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h;
  fill(hover ? 65 : 45);
  stroke(hover ? #00FF88 : 90);
  strokeWeight(hover ? 2 : 1);
  rect(x, y, w, h, 4);

  fill(hover ? #00FF88 : #00CC66);
  textAlign(CENTER, CENTER);
  textSize(14);
  text(label, x + w/2, y + h/2);

  btnX[idx] = x;
  btnY[idx] = y;
  btnW[idx] = w;
  btnH[idx] = h;
  btnLabels[idx] = label;

}

void drawTerminal() {
  int termY = terminalTop;
  int termH = height - termY - padding; // terminal yüksekliği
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
  
  visible -= 1; // try & error... for bottom padding...

  // log satırları
  for (int i = 0; i < visible && (start + i) < lines.size(); i++) {
      String line = lines.get(start + i);
      float maxW = width - padding*2 - 30;
      if (textWidth(line) > maxW) {
        // Simple wrap (or use text() with box)
        text(line.substring(0, (int)(maxW / textWidth("m")) - 1) + "...", 0, i * lineHeight);
      } else {
        text(line, 0, i * lineHeight);
      }
  }
  
  //int blink = (millis() / 500) % 2; // 500ms on/off
  //String cursor = blink == 0 ? "█" : "";
  //String cursor = blink == 0 ? "_" : "";
  
  //text("> " + inputLine + cursor, 0, (min(visible, lines.size() - start)) * lineHeight);
  //text("> " + inputLine + (frameCount % 30 < 15 ? "|" : " "), 0, (min(visible, lines.size() - start)) * lineHeight);
  text("> " + inputLine + (frameCount % 30 < 15 ? "_" : " "), 0, (min(visible, lines.size() - start)) * lineHeight);
  //text("> " + inputLine + (frameCount % 30 < 15 ? "█" : " "), 0, (min(visible, lines.size() - start)) * lineHeight);
  popMatrix();
  
  // Auto-scroll kontrolü
  if (autoScroll) scrollOffset = 0;
}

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

// mousePressed() 
void mousePressed() {
  for (int i = 0; i < btnX.length; i++) {
    // Butonun bir labeli yoksa atla
    if (btnW[i] <= 0 || btnH[i] <= 0) continue;
    if (mouseX >= btnX[i] && mouseX <= btnX[i] + btnW[i] &&
        mouseY >= btnY[i] && mouseY <= btnY[i] + btnH[i]) {
      if (btnActions[i] != null) btnActions[i].run();
      //delay(120);
      break;
    }
  }
}

void mouseWheel(MouseEvent e) {
  int termH = height - terminalTop - padding;
  int visible = termH / lineHeight;

  scrollOffset += e.getCount();
  scrollOffset = constrain(scrollOffset, 0, max(0, lines.size() - visible));

  autoScroll = scrollOffset == 0; //scroll en alta gelirse auto-scroll tekrar aktif
}

void keyPressed() {
  // History UP
  if (keyCode == UP) {
    if (history.size() > 0) {
      histIndex = histIndex == -1 ? history.size() - 1 : max(0, histIndex - 1);
      inputLine = history.get(histIndex);
    }
    return;
  }
  // History DOWN
  if (keyCode == DOWN) {
    if (history.size() > 0 && histIndex != -1) {
      histIndex = min(history.size() - 1, histIndex + 1);
      inputLine = histIndex < history.size() ? history.get(histIndex) : "";
    }
    return;
  }
  // Backspace
  if (key == BACKSPACE && inputLine.length() > 0){
    inputLine = inputLine.substring(0, inputLine.length() - 1);
    return;
  }
  // Enter
  if (key == ENTER || key == RETURN) {
    sendInput();    // inputLine gönderilecek ve lines listesine eklenecek
    return;
  }
  // Kodlu tuşları yok say
  if (key == CODED || key == '\0') return;

  // Normal karakter
  inputLine += key;
}

void sendInput() {
  if (inputLine.isEmpty()) return;

  if (myPort != null) myPort.write(inputLine + "\n");
  else addLine("Not connected: " + inputLine);

  // History kontrolü: ardışık tekrar ekleme
  if (history.isEmpty() || !history.get(history.size() - 1).equals(inputLine)) {
    history.add(inputLine);
  }

  if (history.size() > 200) history.remove(0);
  histIndex = -1;
  inputLine = "";
  autoScroll = true;
  scrollOffset = 0;
}

int oldPortsLength = 0;

//-------------REFRESH PORTS------------------
void refreshPorts() {
  String[] newPorts = Serial.list();

  // Eğer hiç port yoksa "No ports" göster
  if (newPorts.length == 0) {
    ports = new String[]{"No ports"};
  } else {
    ports = newPorts;
  }

  // hemen portIndex'i mevcut aralığa kısıtla (bunu çizimden önce yapmak önemli)
  portIndex = constrain(portIndex, 0, ports.length - 1);

  // Eğer bir port eksildiyse kontrol et
  if (oldPortsLength > newPorts.length) {
    boolean stillExists = false;

    // Hâlâ bağlı olunan port mevcut mu?
    if (portName != null && !portName.isEmpty()) {
      for (int i = 0; i < newPorts.length; i++) {
        if (portName.equals(newPorts[i])) {
          stillExists = true;
          break;
        }
      }
    }

    // Artık yoksa bağlantıyı kes
    if (!stillExists && portName != null && !portName.isEmpty()) {
      addLine("Port disappeared: " + portName + " — disconnecting.");
      disconnectPort();
      portIndex = 0; // Güvenli varsayılan değer
    }
  }

  oldPortsLength = newPorts.length;
}

void connectPort() {
  if (ports.length == 0 || ports[0].equals("No ports")) {
    addLine("No port.");
    return;
  }
  try {
    if (myPort != null) {
      myPort.stop();
      connected = false;
    }
    myPort = new Serial(this, ports[portIndex], baudRates[baudIndex]);
    myPort.bufferUntil('\n');
    addLine("Connected: " + ports[portIndex] + " @ " + baudRates[baudIndex]);
    portName = ports[portIndex];
  }
  catch (Exception e) {
    myPort = null;
    addLine("Failed: " + e.getMessage());
  }
}

void disconnectPort() {
  if (myPort != null) {
    try {
      myPort.stop();
    }
    catch (Exception e) {
      // ignore stop errors
    }
    addLine("Disconnected.");
    myPort = null;
  }
  // Temizle
  portName = "";
}

// serialEvent
void serialEvent(Serial p) {
  try {
    String in = p.readStringUntil('\n');
    if (in != null) {
      in = in.trim();
      if (!in.isEmpty()) {
        synchronized(lines) {
          // only add inside sync
          addLine(in);
        }
      }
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
    
    // default filename
    String ts = year() + nf(month(), 2) + nf(day(), 2) + "_" + nf(hour(), 2) + nf(minute(), 2) + nf(second(), 2);
    chooser.setSelectedFile(new File("serial_log_" + ts + ".txt"));
    
    int result = chooser.showSaveDialog(null);
    if (result != JFileChooser.APPROVE_OPTION) {
      addLine("Save canceled.");
      return;
    }
    
    File f = chooser.getSelectedFile();
    saveStrings(f.getAbsolutePath(), lines.toArray(new String[0]));
    addLine("Log saved: " + f.getName());
  }
  catch (Exception e) {
    addLine("Save failed: " + e.getMessage());
  }
}

/*
// for future usage... maybe...
void loadLogFile() {
  try {
    JFileChooser chooser = new JFileChooser();
    chooser.setDialogTitle("Select log file to load");
    int result = chooser.showOpenDialog(null);
    if (result != JFileChooser.APPROVE_OPTION) {
      addLine("Load canceled.");
      return;
    }

    File f = chooser.getSelectedFile();
    String[] loaded = loadStrings(f);
    lines.clear();
    for (String l : loaded) lines.add(l);
    addLine("Loaded: " + f.getName());
    scrollOffset = 0;
  }
  catch (Exception e) {
    addLine("Load failed: " + e.getMessage());
  }
}
*/
