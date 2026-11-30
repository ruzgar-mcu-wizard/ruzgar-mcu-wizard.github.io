/*
  NEXUS — TTP223 capacitive touch
  Board: classic 5V Arduino Nano
  OUT: D2
*/

const byte TOUCH_PIN = 2;
int previousState = -1;

void setup() {
  pinMode(TOUCH_PIN, INPUT);
  Serial.begin(9600);
}

void loop() {
  int state = digitalRead(TOUCH_PIN);

  if (state != previousState) {
    Serial.println(state == HIGH ? "TOUCHED" : "RELEASED");
    previousState = state;
  }

  delay(10);
}
