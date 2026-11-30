/*
  NEXUS — DHT11 temperature and humidity
  Board: classic 5V Arduino Nano
  DATA: D2
  Library: DHT sensor library by Adafruit
  Dependency: Adafruit Unified Sensor
*/

#include <DHT.h>

const byte DHT_PIN = 2;
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  float humidity = dht.readHumidity();
  float temperatureC = dht.readTemperature();

  if (isnan(humidity) || isnan(temperatureC)) {
    Serial.println("DHT11 read failed. Check power, GND and DATA on D2.");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperatureC, 1);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");
  }

  delay(2000); // DHT11 should not be polled rapidly
}
