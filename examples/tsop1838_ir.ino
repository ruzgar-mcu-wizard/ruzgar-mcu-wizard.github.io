/*
  NEXUS — TSOP1838 IR receiver
  Board: classic 5V Arduino Nano
  OUT: D2
  Library: Arduino-IRremote (install via Library Manager)
*/

#define IR_RECEIVE_PIN 2
#include <IRremote.hpp>

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("TSOP1838 ready. Point an IR remote at the receiver.");
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.print("Protocol: ");
    Serial.print(IrReceiver.decodedIRData.protocol);
    Serial.print(" | Address: 0x");
    Serial.print(IrReceiver.decodedIRData.address, HEX);
    Serial.print(" | Command: 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);

    IrReceiver.resume();
  }
}
