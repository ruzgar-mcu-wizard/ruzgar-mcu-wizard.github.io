# NEXUS — USB-A port and cables

These are USB wiring accessories, not sensors. They do not need an Arduino sketch or GPIO pin.

- **USB-A data port:** pass-through breakout for USB VBUS, GND, D+ and D−.
- **USB-A data cable:** carries the same four USB connections.
- **USB-A power cable:** carries VBUS and GND only; it has no USB data connection.

## Important
- USB VBUS is nominally 5V. Confirm the host/device role and power arrangement before connecting.
- Do not connect two 5V power sources together accidentally.
- Do not connect USB D+ or D− to arbitrary Nano GPIO pins. USB uses a differential data pair and requires a suitable USB interface.
- Keep D+ and D− wiring paired and reasonably short.
- Check the module pinout; wire colors are not a guarantee of pin assignment.
