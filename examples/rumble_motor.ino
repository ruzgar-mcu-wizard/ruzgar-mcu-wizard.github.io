/*
  NEXUS — Rumble motor driver test
  Board: classic 5V Arduino Nano
  Driver control input: D2

  IMPORTANT: The motor module has no driver. Do NOT connect a motor directly
  to D2 or the Nano's 5V pin. Use a suitable logic-level N-MOSFET or transistor
  driver, an external motor supply rated for the motor, common GND, and a
  flyback diode across a brushed DC motor. Verify the exact motor rating.
*/

const byte MOTOR_DRIVER_PIN = 2;

void setup() {
  pinMode(MOTOR_DRIVER_PIN, OUTPUT);
  digitalWrite(MOTOR_DRIVER_PIN, LOW);
}

void loop() {
  digitalWrite(MOTOR_DRIVER_PIN, HIGH); // Driver ON
  delay(300);

  digitalWrite(MOTOR_DRIVER_PIN, LOW);  // Driver OFF
  delay(1200);
}
