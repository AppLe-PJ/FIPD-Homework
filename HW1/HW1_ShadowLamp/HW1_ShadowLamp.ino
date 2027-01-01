const byte PRESSED = HIGH;
const byte BUTTON_PIN = 2;
const byte RED_PIN = 10, GREEN_PIN = 11, BLUE_PIN = 9;

void preparePins() {
  pinMode(BUTTON_PIN, INPUT);
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, HIGH);
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void rgb(byte r, byte g, byte b) {
  analogWrite(RED_PIN,   255 - r);
  analogWrite(GREEN_PIN, 255 - g);
  analogWrite(BLUE_PIN,  255 - b);
}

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

const byte colors[][3] = {
  {255,0,0}, {0,255,0}, {0,0,255}, {255,65,0}, {0,205,255}, {160,0,255}
};
const byte N_COLORS = sizeof(colors) / sizeof(colors[0]);
byte colorIndex = 0;

void showColor() {
  rgb(colors[colorIndex][0], colors[colorIndex][1], colors[colorIndex][2]);
}
void setup() {
  preparePins();
  showColor();
}
void loop() {
  if (changed(millis()) && down) {
    colorIndex = (colorIndex + 1) % N_COLORS;
    showColor();
  }
}
