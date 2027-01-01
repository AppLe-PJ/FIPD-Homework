const byte PRESSED = HIGH;
const byte BUTTON_PIN = 2;
const byte LED_PIN = 3;

bool down = false;
bool changed(unsigned long now) {
  static bool previousRaw = false;
  static unsigned long since = 0;
  bool raw = digitalRead(BUTTON_PIN) == PRESSED;
  if (raw != previousRaw) {
    previousRaw = raw;
    since = now;
  }
  if (raw == down || now - since < 25UL) return false;
  down = raw;
  return true;
}

const unsigned int halfPeriod[] = {0, 600, 300, 150};
byte mode = 0;
bool lit = true;
unsigned long lastToggle = 0;
void setup() {
  pinMode(BUTTON_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
}
void loop() {
  unsigned long now = millis();
  if (changed(now) && down) {
    mode = (mode + 1) % 4;
    lastToggle = now;
    lit = true;
  }
  if (mode != 0 && now - lastToggle >= halfPeriod[mode]) {
    lit = !lit;
    lastToggle = now;
  }
  digitalWrite(LED_PIN, lit ? HIGH : LOW);
}
