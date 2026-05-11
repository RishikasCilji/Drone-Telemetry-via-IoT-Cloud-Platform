#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"

#define WIFI_SSID "JioFiber-4G"      
#define WIFI_PASS "Cilji#18" 

#define AIO_SERVER "io.adafruit.com"
#define AIO_SERVERPORT 1883
#define AIO_USERNAME "sahi33" // e.g. "rishika_cilji"
#define AIO_KEY "aio_aGfF98lLt9wyFcVGfKgFa2ujDC18"      // Copy from Adafruit IO → My Key

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

// Create feeds
Adafruit_MQTT_Publish latitude  = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/latitude");
Adafruit_MQTT_Publish longitude = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/longitude");
Adafruit_MQTT_Publish altitude  = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/altitude");
Adafruit_MQTT_Publish battery   = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/battery");
Adafruit_MQTT_Publish latencyFeed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/latency");

// 4. Setup Function
void setup() {
  Serial.begin(115200);
  delay(1000);

  // Connect to Wi-Fi
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n Wi-Fi connected!");
  Serial.print("ESP32 IP address: ");
  Serial.println(WiFi.localIP());

  // Connect to Adafruit IO
  connectToMQTT();
}


void loop() {
  if (!mqtt.connected()) {
    connectToMQTT();
  }
  mqtt.processPackets(10000);

  // Generate simulated telemetry data
  float lat = 28.6 + ((float)random(-100, 100) / 10000.0);
  float lon = 77.2 + ((float)random(-100, 100) / 10000.0);
  int alt   = random(50, 150);
  int batt  = random(20, 100);

  // Measure latency for publishing
  unsigned long start = millis();

  bool ok1 = latitude.publish(lat);
  bool ok2 = longitude.publish(lon);
  bool ok3 = altitude.publish((int32_t)alt);
  bool ok4 = battery.publish((int32_t)batt);

  unsigned long end = millis();
  unsigned long latency = end - start;

  // Publish latency value to its feed
  bool ok5 = latencyFeed.publish((int32_t)latency);

  // Print results
  Serial.printf("📡 Sent → lat: %.6f, lon: %.6f, alt: %d, batt: %d | Latency: %lu ms\n",
                lat, lon, alt, batt, latency);

  if (!ok1) Serial.println("⚠️ Failed to publish latitude");
  if (!ok2) Serial.println("⚠️ Failed to publish longitude");
  if (!ok3) Serial.println("⚠️ Failed to publish altitude");
  if (!ok4) Serial.println("⚠️ Failed to publish battery");
  if (!ok5) Serial.println("⚠️ Failed to publish latency");

  delay(10000);  // send every 15 sec
}


void connectToMQTT() {
  Serial.print("Connecting to Adafruit IO MQTT... ");
  int8_t ret;
  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Retrying MQTT in 5 seconds...");
    mqtt.disconnect();
    delay(5000);
  }
  Serial.println(" MQTT Connected!");
}

