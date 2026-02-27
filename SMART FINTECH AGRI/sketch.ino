#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22

#define POT1 34
#define POT2 35
#define POT3 32
#define POT4 33

const char* ssid = "Wokwi-GUEST";
const char* password = "";

String apiKey = "99W50UTR8F9G8HAS";

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  dht.begin();

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void loop() {

  int pot1 = analogRead(POT1);
  int pot2 = analogRead(POT2);
  int pot3 = analogRead(POT3);
  int pot4 = analogRead(POT4);

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;

    String url = "http://api.thingspeak.com/update?api_key=" + apiKey +
                 "&field1=" + String(pot1) +
                 "&field2=" + String(pot2) +
                 "&field3=" + String(pot3) +
                 "&field4=" + String(pot4) +
                 "&field5=" + String(temperature) +
                 "&field6=" + String(humidity);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.println("Data sent to ThingSpeak!");
    } else {
      Serial.println("Upload failed!");
    }

    http.end();
  }

  delay(20000); // ThingSpeak rule: min 15 sec
}
