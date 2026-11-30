# NEXUS — 5V Arduino Nano and 3.3V modules

The classic Arduino Nano (ATmega328P) uses 5V logic. A module powered from 3.3V may have inputs that are **not 5V tolerant**.

## Choose the direction first

### Nano output → 3.3V module input

Reduce the 5V Nano signal to a safe 3.3V level. For a slow, one-way digital signal, a resistor divider can work:

    Nano D2 ---- 1kΩ ----+---- 3.3V module input
                         |
                        2kΩ
                         |
                        GND

A 5V HIGH becomes approximately 3.3V. For faster signals, multiple channels, or a design that needs defined logic thresholds, use a suitable level translator or buffer instead.

### 3.3V module output → Nano input

The ATmega328P's guaranteed HIGH threshold is 0.6 × VCC. At a 5V Nano supply, that is 3.0V.

The MLX90614 B-version is a 3.0V nominal device (2.6–3.6V operating range). Its specified output HIGH is VDD − 0.25V, which is only about 2.75V at 3.0V supply. That is below the Nano's guaranteed 3.0V HIGH threshold. Even at 3.3V supply, the specified margin is very small. For a dependable MLX90614 PWM reading, use a 3.3V-input / 5V-output buffer, such as a suitable 5V-powered 74HCT-family buffer, between the module output and Nano D2.

## Notes for this kit

- The MLX90614 example reads PWM on **D2**. The Nano pin is an input in that sketch; it is not driving the sensor.
- Potentiometer and NTC examples use **A0**. Keep the analog voltage between Nano GND and the Nano's VCC. A 3.3V analog signal is within range, but it will use only part of the ADC range.
- A 5V Nano driving a WS2812B powered at 5V already provides a 5V data signal. If a different 3.3V controller is used, a 5V logic buffer such as a 74AHCT125 can improve data-level margin.
- Generic bidirectional BSS138 boards are intended mainly for open-drain buses such as I²C. Do not assume they are the right choice for every push-pull PWM or data signal.

## Power and ground

A level shifter changes signal voltage; it does **not** convert the module's supply voltage. Power each module from its specified rail and connect grounds together.

Never feed 5V into a 3.3V-only supply pin.

## Datasheet references

- [Melexis MLX90614 datasheet](https://www.melexis.com/en/documents/documentation/datasheets/datasheet-mlx90614)
- [Microchip ATmega328P datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-Automotive-Microcontrollers-ATmega328P_Datasheet.pdf)
