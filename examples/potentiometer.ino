/*
  NEXUS — 5K Linear Potentiometer
  Board: classic 5V Arduino Nano
  Signal: A0
  Wiring: one outer pin -> 5V, other outer pin -> GND, center/wiper -> A0
*/

const byte POT_PIN = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(POT_PIN);       // 0..1023
  float voltage = raw * (5.0 / 1023.0);

  Serial.print("ADC: ");
  Serial.print(raw);
  Serial.print(" / 1023   Approx. wiper voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" V");

  delay(100);
}
