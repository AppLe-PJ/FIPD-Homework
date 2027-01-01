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

const bool HEARTBEAT = true;
const unsigned long LONG_MS = 800;
byte mode = 0;
unsigned long startPress = 0, startEffect = 0;
bool longHandled = false;

void controls(unsigned long now) {
  bool edge = changed(now);
  if (edge) {
    if (down) {
      startPress = now;
      longHandled = false;
    } else if (!longHandled && now - startPress < LONG_MS) {
      colorIndex = (colorIndex + 1) % N_COLORS;
      startEffect = now;
    }
  }
  if (!longHandled && now - startPress >= LONG_MS && (down || edge)) {
    mode = (mode + 1) % (HEARTBEAT ? 4 : 3);
    startEffect = now;
    longHandled = true;
  }
}

byte brightness(unsigned long t) {
  if (mode == 0) return 255;
  if (mode == 1) return (t % 600UL < 300UL) ? 255 : 0;
  if (mode == 2) {
    unsigned long phase = t % 1800UL;
    unsigned long distance = phase < 900UL ? 900UL - phase : phase - 900UL;
    return 5 + distance * 250UL / 900UL;
  }
  unsigned long beat = t % 1150UL;
  return (beat < 110UL || (beat >= 235UL && beat < 395UL)) ? 255 : 0;
}

byte scaled(byte channel, byte level) {
  return (unsigned int)colors[colorIndex][channel] * level / 255U;
}
void setup() {
  preparePins();
  rgb(255, 0, 0);
}
void loop() {
  unsigned long now = millis();
  controls(now);
  byte level = brightness(now - startEffect);
  rgb(scaled(0, level), scaled(1, level), scaled(2, level));
}
