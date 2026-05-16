#include "DHTesp.h"
#include "WiFi.h"
#include "HTTPClient.h"

const int DHT_PIN = 15;
DHTesp dhtSensor;

const char* ssid = "Wokwi-GUEST";
const char* password = "";
String apiKey = "R1HYA0KBSQ2KBXE5";

// Simple AI classification function
String classifyTemp(float temp, float hum) {
  if (temp >= 45) return "DANGER";
  else if (temp >= 33) return "WARNING";
  else return "NORMAL";
}

void setup() {
  Serial.begin(115200);
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Connected!");
}

void loop() {
  TempAndHumidity data = dhtSensor.getTempAndHumidity();
  float temp = data.temperature;
  float hum = data.humidity;
  String status = classifyTemp(temp, hum);

  Serial.println("Temp: " + String(temp) + "°C  Humidity: " + String(hum) + "%");
  Serial.println("AI Classification: " + status);
  Serial.println("---");

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://api.thingspeak.com/update?api_key=" + apiKey +
                 "&field1=" + String(temp) +
                 "&field2=" + String(hum);
    http.begin(url);
    http.GET();
    http.end();
  }
  delay(20000);
}