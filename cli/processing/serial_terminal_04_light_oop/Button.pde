//written as part of the Serial Terminal Program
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
