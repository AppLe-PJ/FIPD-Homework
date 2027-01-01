const byte PRESSED = HIGH;
const byte BUTTON_PIN = 2;
const byte LED_PIN = 3;
void setup() {
  pinMode(BUTTON_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState == PRESSED) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
  static int lastState = -1;
  if (lastState != buttonState) {
    Serial.println(buttonState);
    lastState = buttonState;
  }
}
