
import processing.serial.*;
import java.util.*;

Serial myPort;
String[] ports;
int portIndex = 0;
int baud = 9600;

PFont f;
ArrayList<String> lines = new ArrayList<String>();
int maxLines = 200;

String inputLine = "";
ArrayList<String> history = new ArrayList<String>();
int histIndex = -1;

boolean showTimestamp = false;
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

// DRAWERS-----------------------------------------------------------------
void draw() {
  background(30);
  drawHeader();
  drawTerminal();
  drawInputArea();
  drawButtons();
}

// ---------------------------HEADER----------------------------------------
void drawHeader() {
  fill(0, 255, 0, 255);
  //textSize(14);
  textAlign(LEFT, CENTER);
  //text("Serial Terminal - Soner Ayar", margin, 20);
  textSize(18);
  text(" [" + (ports.length>0 ? ports[portIndex] + "] ": "No ports found") , 320, 22);
  //text("Baud: " + baud, 520, 18);
  //text("Timestamp: " + (showTimestamp ? "ON" : "OFF"), 650, 18);
}

// --------------------------TERMINAL-----------------------------------
void drawTerminal() {
  int tH = height - terminalTop - 70;
  fill(0);
  stroke(70);
  rect(margin, terminalTop, width - margin*2, tH);

  fill(0, 255, 0, 255);
  textAlign(LEFT, TOP);
  textSize(14);

  int visible = (tH - 8) / lineHeight;
  int start = max(0, max(0, lines.size() - visible - scrollOffset));
  for(int i = 0; i < visible && (start + i) < lines.size(); i++){
    String s = lines.get(start + i);
    text(s, margin+10, terminalTop + 8 + i*lineHeight);
  }
}

// --------------------------INPUT AREA-------------------------------
void drawInputArea(){
  int y = height - 50;
  fill(20);
  stroke(80);
  rect(margin, y, width - margin*2, 40);
  fill(0, 255, 255, 255);
  textAlign(LEFT, CENTER);
  textSize(20);
  text("> " + inputLine + (frameCount % 30 < 15 ? "|" : " "), margin+10, y + 20);

  textSize(11);
  fill(0, 255, 255, 255);
  textAlign(RIGHT, CENTER);
  text("Enter: send  |  Up/Down: history  |  Mouse wheel: scroll", width - margin - 10, y + 20);
}

// -----------------------------BUTTONS-------------------------------
void drawButtons(){
  int bx = margin;
  int by = 10;
  int bw = 100;
  int bh = 24;

  drawButton(bx, by, bw, bh, "Refresh");
  drawButton(bx+bw+6, by, 30, bh, "<");
  drawButton(bx+bw+6+36, by, 30, bh, ">");
  drawButton(bx+bw+6+36+36+6, by, 120, bh, myPort==null ? "Connect" : "Disconnect");
  drawButton(width-3*bw-30, by, bw, bh, "Clear");
  drawButton(width-2*bw-18, by, bw, bh, "Save Log");
  drawButton(width-bw-6, by, bw, bh, showTimestamp ? "TS: ON" : "TS: OFF");

  fill(0, 255, 0, 50);
  textAlign(CENTER, CENTER);
  textSize(16);
  rectMode(CORNER);
  stroke(80);
  rect(520-40, by, 80, bh, 4);
  fill(255);
  text(baud, 520, by + bh/2);
  rectMode(CORNER);
}

// -------------------BUTTON TEMPLETE----------------------
void drawButton(int x, int y, int w, int h, String label){
  fill(50);
  stroke(100);
  rect(x, y, w, h, 4);
  fill(0, 255, 0, 255);
  textAlign(CENTER, CENTER);
  textSize(14);
  text(label, x + w/2, y + h/2);
}

// FUNCTIONS------------------------------------------------
// ----------------------MOUSE PRESS------------------------
void mousePressed(){
  int bx = margin;
  int by = 10;
  int bw = 100;
  int bh = 24;

  if(overRect(bx, by, bw, bh)){ 
    refreshPorts(); 
    addLine("[INFO] Ports refreshed."); 
    return; 
  }
  
  if(overRect(bx+bw+6, by, 30, bh)){
    if(ports.length>0) portIndex = (portIndex - 1 + ports.length) % ports.length; 
    return; 
  }
  
  if(overRect(bx+bw+6+36, by, 30, bh)){ 
    if(ports.length>0) 
      portIndex = (portIndex + 1) % ports.length; 
      return; 
  }
  
  if(overRect(bx+bw+6+36+36+6, by, 120, bh)){ 
    if(myPort==null) connectPort(); 
    else disconnectPort(); 
    return; 
  }
  
  if(overRect(width-3*bw-30, by, bw, bh)){ 
    lines.clear(); 
    addLine("[INFO] Cleared."); 
    return; 
  }
  
  if(overRect(width-2*bw-18, by, bw, bh)){ 
    saveLog(); 
    return; 
  }
  
  if(overRect(width-bw-6, by, bw, bh)){ 
    showTimestamp = !showTimestamp; 
    addLine("[INFO] Timestamp " + (showTimestamp ? "enabled." : "disabled.")); 
    return; 
  }
  
  if(overRect(520-40, by, 80, bh)){
    int[] commons = {9600, 19200, 38400, 57600, 115200, 250000};
    int idx = 0;
    for (int i=0;i<commons.length;i++) if (commons[i]==baud) idx = i;
    idx = (idx+1) % commons.length;
    baud = commons[idx];
    addLine("[INFO] Baud set to " + baud);
    return;
  }
}

// --------------------KEY PRESS-----------------------------------
void keyPressed(){
  if(keyCode == UP){ 
    if(history.size()>0){ 
      if(histIndex==-1) histIndex = history.size()-1; 
      else histIndex = max(0,histIndex-1); 
      inputLine = history.get(histIndex); 
    } 
    return; 
  }
  
  if(keyCode == DOWN){ 
    if(history.size()>0 && histIndex!=-1){ 
      histIndex = min(history.size()-1, histIndex+1); 
      inputLine = history.get(histIndex); 
    } 
    return; 
  }
  
  if(keyCode == LEFT){ 
    lines.clear();
    addLine("[INFO] Cleared."); 
    return; 
  }
  
  if(key == BACKSPACE){ 
    if(inputLine.length()>0) inputLine = inputLine.substring(0,inputLine.length()-1); 
    return; 
  }
  
  if(key == ENTER || key == RETURN){ 
    sendInput(); 
    return; 
  }
  
  if(key == CODED) return;
  if(key != '\u0000') inputLine += key;
  
}

// --------------------SEND INPUT------------------------------
void sendInput(){
  if(inputLine.length()==0) return;
  try{
    if(myPort != null){
      myPort.write(inputLine+"\n");
      
      // TX (echo)-------------------------------------------------------------
      // The echo can be cancelled from the MCU also!
      // addLine("[TX] " + inputLine);
    }else addLine("[WARN] Not connected: " + inputLine);
  }catch(Exception e){ addLine("[ERROR] Write failed: "+e.getMessage()); }
  
  history.add(inputLine);
  if(history.size()>200) history.remove(0);
  histIndex=-1;
  inputLine="";
  autoScroll=true;
  scrollOffset=0;
}

// -----------------REFRESH PORTS----------------------
void refreshPorts(){
  ports = Serial.list();
  if(ports==null) ports=new String[0];
  if(ports.length==0) ports=new String[]{"No ports"};
  portIndex = constrain(portIndex,0,ports.length-1);
}

// --------------------CONNECT--------------
void connectPort(){
  if(ports.length==0 || ports[0].equals("No ports")){ 
    addLine("[ERROR] No ports found."); 
    return; 
  }
  
  try{
    if(myPort!=null) myPort.stop();
    myPort = new Serial(this, ports[portIndex], baud);
    myPort.bufferUntil('\n');
    addLine("[INFO] Connected to " + ports[portIndex] + " @ " + baud);
  }catch(Exception e){ 
    myPort=null; 
    addLine("[ERROR] Could not open port: " + e.getMessage()); 
  }
  
}

// --------------------DISCONNECT---------------
void disconnectPort(){
  if(myPort!=null){
    try{ 
      myPort.stop(); 
      addLine("[INFO] Disconnected."); 
      
    }catch(Exception e){ addLine("[WARN] Stop error: "+e.getMessage()); }
    
    myPort=null;
    
  }else addLine("[INFO] Port not open.");
  
}

// ------------------SERIAL EVENT-----------------
void serialEvent(Serial p){
  try{
    String in = p.readString();
    if (in==null) return;
    in = in.replace("\r","");
    String[] parts = split(in,'\n');
    
    //RX---------------------------------------------
    for(String s : parts) if(s.length()>0) 
    //addLine("[RX] "+s);
    addLine(s);
  }catch(Exception e) { addLine("[ERROR] serialEvent: "+e.getMessage()); }
  
}

// ----------------ADD LINE TO TERMINAL---------------------
void addLine(String s){
  String out = s;
  if(showTimestamp){
    String t = nf(hour(),2)+":"+nf(minute(),2)+":"+nf(second(),2);
    out = "["+t+"] "+s;
  }
  
  lines.add(out);
  while(lines.size()>maxLines) lines.remove(0);
  if(autoScroll) scrollOffset=0;
}

// -------------------LOG--------------------------
void saveLog(){
  String ts = year()+nf(month(),2)+nf(day(),2)+"_"+nf(hour(),2)+nf(minute(),2)+nf(second(),2);
  String filename="serial_log_"+ts+".txt";
  String[] arr = lines.toArray(new String[0]);
  saveStrings(filename, arr);
  addLine("[INFO] Saved log to " + filename);
}

boolean overRect(int x,int y,int w,int h) { return mouseX>=x && mouseX<=x+w && mouseY>=y && mouseY<=y+h; }

// --------------------MOUSE WHEEL---------------------
void mouseWheel(MouseEvent event){ 
  scrollOffset += (int)event.getCount(); 
  if(scrollOffset<0) scrollOffset=0; 
}
