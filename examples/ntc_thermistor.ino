/*
  NEXUS — 10k NTC Thermistor (raw divider example)
  Board: classic 5V Arduino Nano
  Signal: A0

  Divider wiring:
    5V --- NTC ---+--- A0
                  |
                 10k fixed resistor
                  |
                 GND

  This sketch reports raw ADC and divider voltage. It intentionally does
  not invent a temperature calibration: use the thermistor's beta value
  or Steinhart-Hart coefficients for accurate Celsius readings.
*/

const byte NTC_PIN = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(NTC_PIN);
  float voltage = raw * (5.0 / 1023.0);

  Serial.print("ADC: ");
  Serial.print(raw);
  Serial.print(" / 1023   Divider voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  delay(500);
}
