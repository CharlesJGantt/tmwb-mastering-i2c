# Mastering I2C Communication on Arduino

A ready-to-upload Arduino sketch that reads temperature, humidity, and barometric pressure from a BME280 sensor and displays the values in real time on an SSD1306 OLED — all over a shared I2C bus using just two data lines.

This repository accompanies the full guide on The Maker's Workbench:
**[Mastering I2C Communication on Arduino: Protocol, Wiring, and Real-World Projects](https://themakersworkbench.com/mastering-i2c-communication-arduino-protocol-wiring-and-real-world-projects)**

## Sketch

### `i2c_weather_display/` — BME280 + OLED Weather Display

Initializes both a BME280 environmental sensor and a 128x64 SSD1306 OLED display on the same I2C bus. Reads temperature, humidity, and pressure every two seconds and renders the values on the OLED.

**Example serial output (if a device fails to initialize):**
```
Could not find BME280 sensor!
```

**Example OLED output:**
```
I2C Weather Station
-------------------
Temp: 23.45 C
Humidity: 48.12 %
Pressure: 1013.25 hPa
```

Both devices share the same SDA and SCL lines but respond independently thanks to unique I2C addresses — the BME280 at `0x76` and the OLED at `0x3C`.

## How to Use

1. Install the required libraries from the Arduino Library Manager:
   - **Adafruit SSD1306**
   - **Adafruit BME280 Library**
   - (Adafruit GFX Library and Adafruit BusIO install automatically as dependencies)
2. Open `i2c_weather_display/i2c_weather_display.ino` in the Arduino IDE.
3. Select your board and port.
4. Upload the sketch.
5. Open the Serial Monitor at **9600 baud** to confirm both devices initialize.
6. The OLED will begin displaying live sensor readings.

## Wiring

Both the BME280 and SSD1306 OLED connect to the same SDA and SCL lines in parallel.

| Signal | Arduino Uno / Nano | Arduino Mega | ESP32  |
|--------|-------------------|-------------|--------|
| SDA    | A4                | Pin 20      | GPIO21 |
| SCL    | A5                | Pin 21      | GPIO22 |
| VCC    | 3.3V              | 3.3V        | 3.3V   |
| GND    | GND               | GND         | GND    |

**Voltage warning:** Both the BME280 and SSD1306 operate at 3.3V logic. If you're using a 5V Arduino like the Uno, use a bidirectional logic level shifter to avoid damaging the components — or use module breakouts that include on-board voltage regulation.

**ESP8266 (NodeMCU / Wemos D1 Mini):** SDA = D2 (GPIO4), SCL = D1 (GPIO5). Initialize with `Wire.begin(4, 5);`

**Pull-up resistors:** Most BME280 and SSD1306 breakout boards include pull-ups on-board. If yours do not, add 4.7k ohm resistors between SDA/SCL and VCC. Only one set of pull-ups is needed per bus.

## Recommended Hardware

These are the components used in the full guide.

| Component | Notes | Amazon | Temu |
|-----------|-------|--------|------|
| Arduino Uno | Main controller for all examples | [Amazon](https://amzn.to/4tUwm1b) | [Temu](https://temu.to/k/p5583km24vk) |
| BME280 Sensor (3.3V) | Temperature, humidity, pressure | [Amazon](https://amzn.to/4aB6sIq) | [Temu](https://temu.to/k/pagxaex7ug4) |
| BME280 Sensor (5V) | 5V-safe alternative with on-board regulator | [Amazon](https://amzn.to/4sbIwRO) | [Temu](https://temu.to/k/pagxaex7ug4) |
| SSD1306 OLED Display | 128x64 I2C OLED for displaying readings | [Amazon](https://amzn.to/3N1Ky88) | [Temu](https://temu.to/k/pif1q95iof5) |
| TCA9548A I2C Multiplexer | For resolving address conflicts with identical devices | [Amazon](https://amzn.to/4aBhz42) | [Temu](https://temu.to/k/p948q6iwxco) |
| Bidirectional Level Shifter | Mixing 3.3V and 5V devices safely | [Amazon](https://amzn.to/3ZY7sQD) | [Temu](https://temu.to/k/pgobwy9w2wj) |
| Breadboard | Prototyping all circuits | [Amazon](https://amzn.to/4ucObsP) | [Temu](https://temu.to/k/pguop8kzzg2) |
| Jumper Wire Kit | Connecting all components | [Amazon](https://amzn.to/4tXcH0A) | [Temu](https://temu.to/k/pgzmldy5spe) |

## Troubleshooting

If the OLED stays blank or the BME280 returns no data:

1. **Check your wiring** — Confirm SDA and SCL are on the correct pins for your board and that both devices share the same bus lines.
2. **Scan the bus** — Use an [I2C scanner](https://github.com/CharlesJGantt/tmwb-arduino-i2c-scanner) to verify both devices appear at the expected addresses (`0x76` for BME280, `0x3C` for OLED).
3. **Check power** — Both modules need 3.3V. Make sure VCC is connected and the module's power LED (if present) is on.
4. **Check pull-up resistors** — Add 4.7k ohm resistors between SDA/SCL and VCC if your modules don't have them built in.
5. **Check the BME280 address** — Some modules default to `0x77` instead of `0x76`. Change the address in the sketch if needed.
6. **Check return codes** — Use `Wire.endTransmission()` return values to diagnose failures: `0` = success, `2` = NACK on address (device not found), `3` = NACK on data.
7. **Bus lock-up** — If communication works at startup but fails later, send nine SCL clock pulses to clear the bus, then re-initialize with `Wire.begin()`.

## Full Guide

For a complete walkthrough of how the I2C protocol works, board-specific pin assignments, pull-up resistor sizing, advanced techniques like I2C multiplexing with the TCA9548A, multi-Arduino communication, and ESP32 dual-bus configurations, read the full article:

**[Mastering I2C Communication on Arduino: Protocol, Wiring, and Real-World Projects](https://themakersworkbench.com/mastering-i2c-communication-arduino-protocol-wiring-and-real-world-projects)** on [The Maker's Workbench](https://themakersworkbench.com)

## License

MIT License. See [LICENSE](LICENSE) for details.
