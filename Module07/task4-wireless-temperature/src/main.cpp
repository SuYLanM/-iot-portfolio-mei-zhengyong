#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(4);
DallasTemperature sensors(&oneWire);
WebServer server(80);

float temperature = DEVICE_DISCONNECTED_C;
unsigned long conversionStarted = 0;
unsigned long sampleNumber = 0;

const char PAGE[] = R"HTML(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Module 7 - Temperature</title>
</head>
<body>
<h1>ESP32 Temperature</h1>
<p id="temperature">Waiting for data...</p>
<p id="status">Connecting...</p>
<p id="sample"></p>
<script>
async function update() {
  try {
    const response = await fetch('/data', {
      cache: 'no-store',
      signal: AbortSignal.timeout(3000)
    });
    if (!response.ok) throw new Error('HTTP error');
    const data = await response.json();

    document.getElementById('temperature').textContent =
      data.valid ? data.temperature.toFixed(2) + ' °C'
                 : 'Temperature sensor unavailable';

    document.getElementById('status').textContent =
      'Connected — updated ' + new Date().toLocaleTimeString();

    document.getElementById('sample').textContent =
      'Sample: ' + data.sample;
  } catch (error) {
    document.getElementById('temperature').textContent =
      'No current reading';
    document.getElementById('status').textContent =
      'Connection lost — reconnect to Module7-ESP32';
  }
  setTimeout(update, 1000);
}
update();
</script>
</body>
</html>
)HTML";

void setup() {
    digitalWrite(23, LOW);
    pinMode(23, OUTPUT);
    Serial.begin(115200);

    sensors.begin();
    sensors.setResolution(12);
    sensors.setWaitForConversion(false);
    sensors.requestTemperatures();
    conversionStarted = millis();

    WiFi.mode(WIFI_AP);
    if (!WiFi.softAP("Module7-ESP32", "module7123")) {
        Serial.println("Wi-Fi hotspot failed");
        while (true) delay(1000);
    }

    server.on("/", []() {
        server.send(200, "text/html; charset=utf-8", PAGE);
    });

    server.on("/data", []() {
        bool valid = temperature != DEVICE_DISCONNECTED_C;
        String json = "{\"valid\":";
        json += valid ? "true" : "false";
        json += ",\"temperature\":";
        json += valid ? String(temperature, 2) : "null";
        json += ",\"sample\":";
        json += String(sampleNumber);
        json += "}";

        server.sendHeader("Cache-Control", "no-store");
        server.send(200, "application/json", json);
    });

    server.begin();
    Serial.print("Open http://");
    Serial.println(WiFi.softAPIP());
}

void loop() {
    server.handleClient();

    if (millis() - conversionStarted >= 750) {
        temperature = sensors.getTempCByIndex(0);
        sampleNumber++;

        Serial.print("Temperature: ");
        if (temperature == DEVICE_DISCONNECTED_C) {
            Serial.println("Sensor unavailable");
        } else {
            Serial.println(temperature, 2);
        }

        sensors.requestTemperatures();
        conversionStarted = millis();
    }
}
