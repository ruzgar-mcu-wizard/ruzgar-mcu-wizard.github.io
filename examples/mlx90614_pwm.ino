/*
  NEXUS — MLX90614 single-PWM temperature reader
  Board: classic 5V Arduino Nano (ATmega328P)
  PWM output: through a suitable 3.3V-to-5V buffer, then Nano D2
  Sensor supply: use the voltage specified for your exact module

  The module must already be configured for SINGLE PWM output in EEPROM.
  This sketch reads the PWM waveform directly; it does not use I2C and
  does not write to EEPROM.

  The standard MLX90614 PWM temperature range is -20 to +120 C.
  If the module's EEPROM rescale limits were customized, change the two
  constants below to match those EEPROM values.

  In PWM mode, the sensor's SCL input must be held HIGH. Some breakout
  boards do this on the PCB. Check the exact board before wiring.

  The MLX90614 B-version output HIGH can be below the Nano's guaranteed
  5V input-HIGH threshold, so use a suitable 3.3V-input / 5V-output
  buffer between the sensor's PWM output and D2.
*/

const byte MLX_PWM_PIN = 2;

// Standard MLX90614 PWM EEPROM scaling limits.
// Change these if your module was programmed with a custom range.
const float EEPROM_TEMP_MIN_C = -20.0f;
const float EEPROM_TEMP_MAX_C = 120.0f;

// Long enough for the MLX90614's configurable single-PWM period.
const unsigned long PULSE_TIMEOUT_US = 150000UL;

void setup() {
  pinMode(MLX_PWM_PIN, INPUT);
  Serial.begin(9600);
  delay(300); // Allow the sensor to finish its power-on settling time.

  Serial.println(F("NEXUS MLX90614 PWM reader"));
  Serial.println(F("Assumes single PWM, EEPROM range -20..120 C."));
}

void loop() {
  // The complete HIGH width includes the start interval and encoded data.
  unsigned long highUs = pulseIn(MLX_PWM_PIN, HIGH, PULSE_TIMEOUT_US);
  unsigned long lowUs  = pulseIn(MLX_PWM_PIN, LOW, PULSE_TIMEOUT_US);

  if (highUs == 0 || lowUs == 0) {
    Serial.println(F("No complete PWM period. Check VCC, GND, D2 and PWM mode."));
    delay(500);
    return;
  }

  unsigned long periodUs = highUs + lowUs;
  float duty = (float)highUs / (float)periodUs;

  // Single-PWM valid data normally occupies 12.5% to 62.5% duty.
  // The datasheet identifies 87.5% as the fatal EEPROM error indication.
  if (duty > 0.82f && duty < 0.93f) {
    Serial.println(F("MLX90614 fatal EEPROM error indication (about 87.5% duty)."));
    delay(500);
    return;
  }

  if (duty < 0.10f || duty > 0.65f) {
    Serial.print(F("Unexpected single-PWM duty cycle: "));
    Serial.print(duty * 100.0f, 2);
    Serial.println(F("%; check PWM format, wiring and sensor status."));
    delay(300);
    return;
  }

  // Melexis single-PWM conversion:
  // T = 2 * (D - 0.125) * (Tmax - Tmin) + Tmin
  // where D is HIGH_TIME / PERIOD and Tmin/Tmax are EEPROM rescale limits.
  float temperatureC =
      2.0f * (duty - 0.125f) *
      (EEPROM_TEMP_MAX_C - EEPROM_TEMP_MIN_C) +
      EEPROM_TEMP_MIN_C;

  float frequencyHz = 1000000.0f / (float)periodUs;

  Serial.print(F("Object temperature: "));
  Serial.print(temperatureC, 2);
  Serial.print(F(" C | Duty: "));
  Serial.print(duty * 100.0f, 2);
  Serial.print(F("% | Period: "));
  Serial.print(periodUs);
  Serial.print(F(" us | Frequency: "));
  Serial.print(frequencyHz, 1);
  Serial.println(F(" Hz"));

  delay(150);
}
