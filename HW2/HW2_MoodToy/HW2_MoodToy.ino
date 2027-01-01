const byte PRESSED = LOW;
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

int mood = 10;
unsigned long lastTouch = 0, lastLoss = 0;

void showMood() {
  if (mood <= 10) {
    byte g = mood * 255 / 10;
    rgb(255 - g, g, 0);
  } else {
    byte b = (mood - 10) * 255 / 10;
    rgb(0, 255 - b, b);
  }
  Serial.print(F("Mood = "));
  Serial.println(mood);
}
void setup() {
  preparePins();
  Serial.begin(9600);
  lastTouch = millis();
  showMood();
}
void loop() {
  unsigned long now = millis();
  if (changed(now)) {
    lastTouch = now;
    if (down && mood < 20) {
      ++mood;
      showMood();
    }
  }
  if (down || mood == 0) return;
  if (now - lastTouch >= 5000UL && now - lastLoss >= 1000UL) {
    lastLoss = now;
    --mood;
    showMood();
  }
}
