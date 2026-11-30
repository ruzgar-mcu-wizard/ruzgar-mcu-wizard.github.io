# NEXUS Sensor Kit — Arduino Nano Examples

These examples target the **classic 5V Arduino Nano (ATmega328P, 16 MHz)**. Each sketch is standalone: open and upload one sketch at a time.

## Pin convention

| Function | Nano pin |
|---|---|
| Digital sensor / module output | **D2** |
| Servo signal | **D2** |
| Motor-driver control input | **D2** |
| WS2812B data input | **D2** |
| Analog sensors | **A0** |

The two analog examples use A0. Every digital example uses D2.

## Sketches

| Module | Sketch | Library |
|---|---|---|
| 5K linear potentiometer | [potentiometer.ino](potentiometer.ino) | Built in |
| 10k NTC thermistor | [ntc_thermistor.ino](ntc_thermistor.ino) | Built in |
| MLX90614 (PWM configured in EEPROM) | [mlx90614_pwm.ino](mlx90614_pwm.ino) | Built in |
| TSOP1838 IR receiver | [tsop1838_ir.ino](tsop1838_ir.ino) | Arduino-IRremote |
| TTP223 touch | [ttp223_touch.ino](ttp223_touch.ino) | Built in |
| DHT11 | [dht11.ino](dht11.ino) | DHT sensor library by Adafruit |
| WS2812B, Adafruit version | [ws2812b_adafruit.ino](ws2812b_adafruit.ino) | Adafruit NeoPixel |
| WS2812B, FastLED version | [ws2812b_fastled.ino](ws2812b_fastled.ino) | FastLED |
| Rumble motors | [rumble_motor.ino](rumble_motor.ino) | Built in |
| MG90 continuous-rotation servo | [mg90_continuous_servo.ino](mg90_continuous_servo.ino) | Servo (Arduino AVR Boards) |

## Reference documents

- [Logic-level shifting](logic_level_shifting.md)
- [USB-A port and cable notes](usb_connections.md)

## Library installation

Use Arduino IDE Library Manager and install the library named in the corresponding sketch. For DHT11, install **DHT sensor library** by Adafruit and its **Adafruit Unified Sensor** dependency.

## Important electrical notes

- The classic Nano uses **5V logic**. Do not connect a Nano output directly to an input that is only rated for 3.3V.
- A 3.3V sensor output is not automatically guaranteed to meet a 5V Nano's input-high threshold. In particular, the MLX90614 B-version is specified for 3.0V nominal operation (2.6–3.6V), and its output HIGH is specified as VDD − 0.25V. Use a suitable 3.3V-input / 5V-output buffer for a robust PWM connection to the Nano.
- The MLX90614 sketch reads the **PWM pin**, not I²C. PWM mode is enabled in the sensor's EEPROM. The sketch assumes **single PWM format** and uses the standard EEPROM temperature range of **−20°C to +120°C**. Change the two constants in the sketch if your EEPROM temperature limits were customized. The sketch does not write to EEPROM or change the sensor configuration.
- In PWM mode, the MLX90614's SCL input must be held HIGH. Some breakout boards handle this on the PCB; check your exact board. If SCL is exposed, follow the module's PWM wiring instructions.
- The rumble motors have no built-in driver. **Never connect a motor directly to D2 or a Nano power pin.** Use an appropriately rated transistor/MOSFET driver, a motor supply, common ground, and a flyback diode for a brushed DC motor.
- Power the servo and WS2812B from a suitable supply when required. Connect the supply ground to Nano GND. Do not route motor, servo, or LED current through the Nano's onboard regulator.
- The NTC example expects a separate **10kΩ fixed resistor** for its voltage divider. It prints raw ADC and voltage values because the exact thermistor beta/calibration value is not specified.
- USB-A breakouts and cables are connection accessories, not GPIO sensors. Do not connect USB D+ or D− to arbitrary Nano pins.

## Manufacturer reference

The MLX90614 PWM timing, EEPROM scaling, and electrical limits are described in the [Melexis MLX90614 datasheet](https://www.melexis.com/en/documents/documentation/datasheets/datasheet-mlx90614). The Nano input thresholds are listed in the [Microchip ATmega328P datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-Automotive-Microcontrollers-ATmega328P_Datasheet.pdf).
