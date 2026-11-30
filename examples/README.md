# NEXUS Sensor Kit — Arduino Nano Examples

Examples target the **classic 5V Arduino Nano (ATmega328P, 16 MHz)**.

## Pin convention
- Digital modules and signal outputs: **D2**
- Analog modules: **A0**
- WS2812B data: **D2**
- Motor/servo control signal: **D2**

Each sketch is standalone. Upload only the sketch for the module you are testing.

## Examples

| Module | Sketch | Library |
|---|---|---|
| 5K linear potentiometer | [potentiometer.ino](potentiometer.ino) | Built-in |
| 10k NTC thermistor | [ntc_thermistor.ino](ntc_thermistor.ino) | Built-in |
| MLX90614 (EEPROM-configured PWM) | [mlx90614_pwm.ino](mlx90614_pwm.ino) | Built-in |
| TSOP1838 IR receiver | [tsop1838_ir.ino](tsop1838_ir.ino) | Arduino-IRremote |
| TTP223 touch | [ttp223_touch.ino](ttp223_touch.ino) | Built-in |
| DHT11 | [dht11.ino](dht11.ino) | DHT sensor library |
| WS2812B | [ws2812b_adafruit.ino](ws2812b_adafruit.ino) | Adafruit NeoPixel |
| WS2812B | [ws2812b_fastled.ino](ws2812b_fastled.ino) | FastLED |
| Rumble motors | [rumble_motor.ino](rumble_motor.ino) | Built-in |
| MG90 continuous-rotation servo | [mg90_continuous_servo.ino](mg90_continuous_servo.ino) | Servo |
| USB-A port/cables | [usb_connections.md](usb_connections.md) | No sketch |
| 5V/3.3V interfacing | [logic_level_shifting.md](logic_level_shifting.md) | Wiring guide |

## Important electrical notes

- The Nano's GPIO pins are **5V logic**. Never connect a 5V Nano output directly to a 3.3V-only input unless that input is explicitly 5V tolerant.
- A 3.3V output is usually readable by a 5V ATmega328P input: at 5V VCC, the guaranteed HIGH threshold is 3.0V. Keep wiring short and verify the exact device's logic thresholds.
- The MLX90614 example reads its **PWM output**. It does not use I²C and does not change EEPROM settings. The sensor must already be configured for PWM in EEPROM.
- The rumble motors must be driven through a suitable transistor/MOSFET driver. **Never power a motor directly from a Nano GPIO pin.**
- Power servos and LED strips from a suitable external supply when needed, and connect grounds together. Do not draw motor/servo/LED current through the Nano's 5V regulator.
- USB-A data wiring is a pass-through connection, not a GPIO sensor. Read the USB notes before connecting it.

Library installation: use Arduino IDE Library Manager and search for the library named in each sketch.
