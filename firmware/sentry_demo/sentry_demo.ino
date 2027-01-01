// Sentry demo: feel and see loud sounds on the wrist.
// Reference sketch written afterwards. It is NOT the code of the team's prototype,
// and the hardware below is an assumption. Not tested on hardware.
//
// ESP32, analog microphone module (MAX4466 or similar) on GPIO 34,
// vibration motor through a transistor on GPIO 25, SSD1306 128x64 I2C display (SDA 21, SCL 22).

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int MIC_PIN = 34;
const int MOTOR_PIN = 25;
const unsigned long WINDOW_MS = 50;     // length of one loudness measurement
const float TRIGGER_RATIO = 2.5;        // how far above the background counts as an alert
const int MIN_LEVEL = 300;              // ignore anything quieter than this (ADC counts)
const int WINDOWS_NEEDED = 4;           // about 0.2 s of sound, so single clicks are ignored

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool hasDisplay = false;
float background = 100;
int loudWindows = 0;

// Peak-to-peak level over one window.
int soundLevel() {
  int low = 4095, high = 0;
  unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    int v = analogRead(MIC_PIN);
    low = min(low, v);
    high = max(high, v);
  }
  return high - low;
}

void show(const char *text) {
  if (!hasDisplay) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(4, 24);
  display.print(text);
  display.display();
}

// Three clear pulses, easy to tell apart from an accidental bump.
void alert() {
  show("SOUND!");
  for (int i = 0; i < 3; i++) {
    digitalWrite(MOTOR_PIN, HIGH);
    delay(300);
    digitalWrite(MOTOR_PIN, LOW);
    delay(150);
  }
  delay(1000);
  show("Listening");
}

void setup() {
  pinMode(MOTOR_PIN, OUTPUT);
  hasDisplay = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  show("Listening");
  for (int i = 0; i < 40; i++) background = 0.9 * background + 0.1 * soundLevel();
}

void loop() {
  int level = soundLevel();
  bool loud = level > MIN_LEVEL && level > background * TRIGGER_RATIO;
  if (loud) {
    loudWindows++;
  } else {
    loudWindows = 0;
    background = 0.98 * background + 0.02 * level;  // follow the room slowly
  }
  if (loudWindows >= WINDOWS_NEEDED) {
    alert();
    loudWindows = 0;
  }
}
