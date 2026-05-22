#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHTesp.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

DHTesp dhtSensor;

const int DHT_PIN = 15;

void setup() {
  Serial.begin(115200);

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  Wire.begin(21, 22);

  // Correct OLED address
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    return;
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);

  Serial.println("Weather Station Started");
}

void loop() {

  TempAndHumidity data = dhtSensor.getTempAndHumidity();

  Serial.print("Temp: ");
  Serial.print(data.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  display.clearDisplay();

  display.setCursor(0, 10);
  display.println("IoT Weather Station");

  display.setCursor(0, 30);
  display.print("Temp: ");
  display.print(data.temperature);
  display.println(" C");

  display.setCursor(0, 45);
  display.print("Humidity: ");
  display.print(data.humidity);
  display.println("%");

  display.display();

  delay(2000);
}