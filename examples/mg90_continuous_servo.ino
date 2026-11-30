/*
  NEXUS — MG90 continuous-rotation servo
  Board: classic 5V Arduino Nano
  Signal: D2
  Library: Servo (included with Arduino AVR Boards)

  Continuous-rotation servos use pulse width for direction/speed, not angle.
  Neutral is commonly near 1500 us, but adjust for your individual servo.
  Power the servo from a suitable external 5V supply and connect grounds.
*/

#include <Servo.h>

const byte SERVO_PIN = 2;
Servo driveServo;

const int STOP_US = 1500; // Adjust until the servo remains still

void setup() {
  driveServo.attach(SERVO_PIN);
  driveServo.writeMicroseconds(STOP_US);
  delay(1000);
}

void loop() {
  driveServo.writeMicroseconds(1700); // Rotate one direction
  delay(1000);

  driveServo.writeMicroseconds(STOP_US);
  delay(1000);

  driveServo.writeMicroseconds(1300); // Rotate the other direction
  delay(1000);

  driveServo.writeMicroseconds(STOP_US);
  delay(1500);
}
