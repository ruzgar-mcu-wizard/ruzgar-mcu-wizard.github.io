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

The ATmega328P's guaranteed HIGH threshold is approximately 0.6 × VCC. At a 5V Nano supply, that is 3.0V. A 3.3V signal may therefore work, but the margin can be small.

For the 3.3V MLX90614, the specified output HIGH can be close to the Nano's threshold. If the PWM signal is noisy or unreliable, use a suitable 3.3V-input / 5V-output buffer. Check the exact sensor output specification before choosing the circuit.

## Notes for this kit

- The MLX90614 example reads PWM on **D2**. The Nano pin is an input in that sketch; it is not driving the sensor.
- Potentiometer and NTC examples use **A0**. Keep the analog voltage between Nano GND and the Nano's VCC. A 3.3V analog signal is within range, but it will use only part of the ADC range.
- A 5V Nano driving a WS2812B powered at 5V already provides a 5V data signal. If a different 3.3V controller is used, a 5V logic buffer such as a 74AHCT125 can improve data-level margin.
- Generic bidirectional BSS138 boards are intended mainly for open-drain buses such as I²C. Do not assume they are the right choice for every push-pull PWM or data signal.

## Power and ground

A level shifter changes signal voltage; it does **not** convert the module's supply voltage. Power each module from its specified rail and connect grounds together.

Never feed 5V into a 3.3V-only supply pin.
