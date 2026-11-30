/*
  NEXUS — MLX90614 PWM output
  Board: classic 5V Arduino Nano
  Signal: D2

  The MLX90614 must already be configured for PWM in its EEPROM.
  This sketch reads the PWM waveform directly; it does NOT use I2C.

  It prints duty cycle and frequency-related pulse timing. Convert duty
  cycle to temperature only after confirming the PWM temperature range
  programmed in this sensor's EEPROM / exact datasheet configuration.
*/

const byte MLX_PWM_PIN = 2;
const unsigned long PULSE_TIMEOUT_US = 25000UL;

void setup() {
  pinMode(MLX_PWM_PIN, INPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long highUs = pulseIn(MLX_PWM_PIN, HIGH, PULSE_TIMEOUT_US);
  unsigned long lowUs  = pulseIn(MLX_PWM_PIN, LOW, PULSE_TIMEOUT_US);

  if (highUs == 0 || lowUs == 0) {
    Serial.println("No valid PWM detected. Check D2, GND, power and EEPROM PWM mode.");
    delay(500);
    return;
  }

  unsigned long periodUs = highUs + lowUs;
  float dutyPercent = (100.0 * highUs) / periodUs;
  float frequencyHz = 1000000.0 / periodUs;

  Serial.print("HIGH: ");
  Serial.print(highUs);
  Serial.print(" us | LOW: ");
  Serial.print(lowUs);
  Serial.print(" us | Duty: ");
  Serial.print(dutyPercent, 2);
  Serial.print("% | Frequency: ");
  Serial.print(frequencyHz, 1);
  Serial.println(" Hz");

  delay(200);
}
