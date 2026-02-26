/*
 * I2C Weather Display — BME280 + SSD1306 OLED
 *
 * Reads temperature, humidity, and barometric pressure from a BME280
 * sensor over I2C and displays the values on a 128x64 SSD1306 OLED
 * display. Both devices share the same SDA/SCL bus.
 *
 * Full guide:
 *   https://themakersworkbench.com/mastering-i2c-communication-arduino-protocol-wiring-and-real-world-projects
 *
 * GitHub repo:
 *   https://github.com/CharlesJGantt/tmwb-mastering-i2c
 *
 * Required libraries (install via Arduino Library Manager):
 *   - Adafruit SSD1306
 *   - Adafruit BME280
 *   - Adafruit GFX Library  (installed automatically as a dependency)
 *   - Adafruit BusIO        (installed automatically as a dependency)
 *
 * Wiring (Arduino Uno / Nano):
 *   BME280 SDA  -> A4
 *   BME280 SCL  -> A5
 *   BME280 VCC  -> 3.3V
 *   BME280 GND  -> GND
 *   OLED SDA    -> A4
 *   OLED SCL    -> A5
 *   OLED VCC    -> 3.3V
 *   OLED GND    -> GND
 *
 * The Maker's Workbench
 */

#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BME280.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_BME280 bme;

void setup() {
    Wire.begin();
    Serial.begin(9600);

    // Initialize display
    if (!display.begin(0x3C)) {
        Serial.println("SSD1306 allocation failed");
        while (1);
    }
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // Initialize BME280 sensor
    if (!bme.begin(0x76)) {
        Serial.println("Could not find BME280 sensor!");
        while (1);
    }
}

void loop() {
    float temp     = bme.readTemperature();
    float humidity = bme.readHumidity();
    float pressure = bme.readPressure() / 100.0F;

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("I2C Weather Station");
    display.println("-------------------");
    display.print("Temp: ");
    display.print(temp);
    display.println(" C");
    display.print("Humidity: ");
    display.print(humidity);
    display.println(" %");
    display.print("Pressure: ");
    display.print(pressure);
    display.println(" hPa");
    display.display();

    delay(2000); // Update every 2 seconds
}
