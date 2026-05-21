#include <Arduino.h>
#include <HID-Project.h>
#include <HID-Settings.h>

#define ENC_CLK A0
#define ENC_DT  A1
#define ENC_SW  A2

class MacroButton {
public:
  uint8_t pin;
  void (*onPress)();

  MacroButton(uint8_t p, void (*cb)()) : pin(p), onPress(cb) {}

  void update() {
    boolean state = !digitalRead(pin);
    if (state == pressed || (millis() - lastPressed <= debounceTime))
      return;
    lastPressed = millis();
    if (state && onPress) onPress();
    pressed = state;
  }

private:
  const unsigned long debounceTime = 30;
  unsigned long lastPressed = 0;
  boolean pressed = false;
};

class RotaryEncoder {
public:
  RotaryEncoder(uint8_t clk, uint8_t dt, uint8_t sw,
                void (*right)(), void (*left)(), void (*press)())
    : pinCLK(clk), pinDT(dt), pinSW(sw),
      onRight(right), onLeft(left), onPress(press) {}

  void begin() {
    pinMode(pinCLK, INPUT_PULLUP);
    pinMode(pinDT,  INPUT_PULLUP);
    pinMode(pinSW,  INPUT_PULLUP);
    lastCLK = digitalRead(pinCLK);
  }

  void update() {
    boolean clk = digitalRead(pinCLK);
    if (!clk && lastCLK) {             // front descendant uniquement
      if (millis() - lastTurn > 5) {
        if (digitalRead(pinDT)) { if (onRight) onRight(); }
        else                    { if (onLeft)  onLeft();  }
        lastTurn = millis();
      }
    }
    lastCLK = clk;                     // toujours mis à jour, hors debounce
    boolean sw = !digitalRead(pinSW);
    if (sw != swPressed && millis() - lastSW > 50) {
      lastSW = millis();
      if (sw && onPress) onPress();
      swPressed = sw;
    }
  }

private:
  uint8_t pinCLK, pinDT, pinSW;
  void (*onRight)();
  void (*onLeft)();
  void (*onPress)();
  boolean lastCLK   = false;
  boolean swPressed = false;
  unsigned long lastTurn = 0;
  unsigned long lastSW   = 0;
};

void combo(KeyboardKeycode k1, KeyboardKeycode k2 = KEY_RESERVED, KeyboardKeycode k3 = KEY_RESERVED) {
  Keyboard.press(k1);
  if (k2 != KEY_RESERVED) Keyboard.press(k2);
  if (k3 != KEY_RESERVED) Keyboard.press(k3);
  delay(10);
  Keyboard.releaseAll();
}

// Row 1 — Build & Debug  (pins 2, 3, 4, 5)
void actBuild()     { combo(KEY_LEFT_CTRL, KEY_LEFT_SHIFT, KEY_B); }  // VSCode: Tasks: Run Build Task
void actDebug()     { combo(KEY_F5); }                                 // Start / Continue
void actStepOver()  { combo(KEY_F10); }
void actDebugStop() { combo(KEY_LEFT_SHIFT, KEY_F5); }                 // Stop debug

// Row 2 — Navigation  (pins 6, 7, 8, 9)
void actTerminal()  { combo(KEY_LEFT_CTRL, (KeyboardKeycode)0x35); }   // Ctrl+` toggle terminal
void actQuickOpen() { combo(KEY_LEFT_CTRL, KEY_P); }                   // Quick open file
void actPalette()   { combo(KEY_LEFT_CTRL, KEY_LEFT_SHIFT, KEY_P); }   // Command palette
void actSearch()    { combo(KEY_LEFT_CTRL, KEY_LEFT_SHIFT, KEY_F); }   // Search in files

// Row 3 — Editor  (pins 10, 16, 14, 15)
void actComment()   { combo(KEY_LEFT_CTRL, KEY_SLASH); }               // Toggle line comment
void actFormat()    { combo(KEY_LEFT_SHIFT, KEY_LEFT_ALT, KEY_F); }    // Format document (Linux/Win)
void actUndo()      { combo(KEY_LEFT_CTRL, KEY_Z); }
void actRedo()      { combo(KEY_LEFT_CTRL, KEY_LEFT_SHIFT, KEY_Z); }

// Encoder — zoom in/out, toggle sidebar
void actZoomIn()    { combo(KEY_LEFT_CTRL, KEY_EQUAL); }
void actZoomOut()   { combo(KEY_LEFT_CTRL, KEY_MINUS); }
void actSidebar()   { combo(KEY_LEFT_CTRL, KEY_B); }

MacroButton buttons[] = {
  MacroButton(2,  actBuild),
  MacroButton(3,  actDebug),
  MacroButton(4,  actStepOver),
  MacroButton(5,  actDebugStop),
  MacroButton(6,  actTerminal),
  MacroButton(7,  actQuickOpen),
  MacroButton(8,  actPalette),
  MacroButton(9,  actSearch),
  MacroButton(10, actComment),
  MacroButton(16, actFormat),
  MacroButton(14, actUndo),
  MacroButton(15, actRedo),
};

RotaryEncoder encoder(ENC_CLK, ENC_DT, ENC_SW, actZoomIn, actZoomOut, actSidebar);

void setup() {
  for (auto& b : buttons)
    pinMode(b.pin, INPUT_PULLUP);
  encoder.begin();
  Keyboard.begin();
  Consumer.begin();
}

void loop() {
  for (auto& b : buttons)
    b.update();
  encoder.update();
}
