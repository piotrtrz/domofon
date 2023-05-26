#include "ESP8266WiFi.h"
#include "ESPAsyncWebServer.h"
#include "html.h"
#include "wifi.h"

#define RELAY_GPIO 0
#define RELAY_DEFAULT true

unsigned long startMillis = millis();
unsigned long currentMillis;
const unsigned long period = 500;
bool relayState = RELAY_DEFAULT;

AsyncWebServer server(80);

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_GPIO, OUTPUT);
  digitalWrite(RELAY_GPIO, RELAY_DEFAULT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting to WiFi..");
    delay(1000);
  }

  Serial.println(WiFi.localIP());
  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);

  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send_P(200, "text/html", index_html);
  });

  server.on("/open", HTTP_GET, [](AsyncWebServerRequest* request) {
    if (relayState == RELAY_DEFAULT) {
      startMillis = millis();
      relayState = !RELAY_DEFAULT;
      digitalWrite(RELAY_GPIO, relayState);
      Serial.println("Set relay ON");
    }
    request->send(200, "text/plain", "OK");
  });

  server.onNotFound([](AsyncWebServerRequest* request) {
    request->send(404);
  });

  server.begin();
}

void loop() {
  if (relayState != RELAY_DEFAULT && millis() - startMillis >= period) {
    relayState = RELAY_DEFAULT;
    digitalWrite(RELAY_GPIO, relayState);
    Serial.println("Set relay OFF");
  }
}