# NEXUS — 5V Nano and 3.3V modules

The classic Arduino Nano runs at 5V logic. A 3.3V-powered sensor may have inputs that are **not** 5V tolerant.

## When shifting is needed

- **Nano D2 -> 3.3V-only sensor input:** shift 5V down to a safe 3.3V logic level.
- **3.3V sensor output -> Nano input:** the ATmega328P's guaranteed HIGH threshold at 5V VCC is 3.0V, so a clean 3.3V output is normally recognized as HIGH. Check the sensor's output level and the Nano's supply/thresholds.
- **Nano -> WS2812B powered at 5V:** use a 5V logic buffer such as a 74AHCT125 if the LED does not reliably recognize 3.3V data. With a 5V Nano, the data signal is already 5V logic.
- **Analog outputs:** do not blindly use a digital level shifter. Ensure the analog voltage never exceeds the Nano's A0 input range (GND to VCC); use an appropriate divider/buffer if necessary.

## Simple one-way 5V-to-3.3V divider

For a slow digital signal, a resistor divider can be used:

    Nano D2 ---- 1kΩ ----+---- 3.3V module input
                         |
                        2kΩ
                         |
                        GND

This gives approximately 3.3V from a 5V HIGH. Confirm the module's input current and timing requirements. For fast signals or multiple channels, use a proper logic-level translator.

## Power and ground
A level shifter changes signal voltage; it does **not** convert the module's supply voltage. Power the module from its correct rail and connect grounds together.

Never feed 5V into a 3.3V-only supply pin.
