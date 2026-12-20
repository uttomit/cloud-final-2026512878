/*
 * Scenario S11: Rare Books Library
 * ESP32-S3 + DHT22 -> MQTT -> Azure IoT Hub
 * Device ID : s11-2026512878
 * Interval  : 60 seconds
 */
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <math.h>
#include <time.h>

// ---------- Wi-Fi ----------
const char* WIFI_SSID     = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";
const int   WIFI_CHANNEL  = 6;

// ---------- IoT Hub ----------
const char* IOTHUB_HOST = "uttom-s11-iot-hub.azure-devices.net";
const char* DEVICE_ID   = "s11-2026512878";
const char* SCENARIO    = "S11";
const char* SAS_TOKEN   = "SharedAccessSignature sr=uttom-s11-iot-hub.azure-devices.net%2Fdevices%2Fs11-2026512878&sig=1MW5X4%2BRIU7fSUJkIJC9CVQ48T2rGc%2FnJ1v8174LJv0%3D&se=1829244047";  // SharedAccessSignature sr=...

// ---------- Sensor and timing ----------
#define DHTPIN  21
#define DHTTYPE DHT22
const unsigned long SEND_INTERVAL_MS = 60000;  // 60 seconds (S11)

DHT dht(DHTPIN, DHTTYPE);
WiFiClientSecure tlsClient;
PubSubClient mqtt(tlsClient);

String mqttUser;
String mqttTopic;
unsigned long lastSendMs   = 0;
unsigned long messageCount = 0;

// ---------- Helpers ----------
void connectWiFi() {
  Serial.printf("Connecting to Wi-Fi \"%s\"", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\nWi-Fi connected, IP: %s\n", WiFi.localIP().toString().c_str());
}

void syncTime() {
  configTime(0, 0, "pool.ntp.org", "time.google.com");
  Serial.print("Syncing time with NTP");
  time_t now = time(nullptr);
  while (now < 1700000000) {
    delay(500);
    Serial.print(".");
    now = time(nullptr);
  }
  Serial.printf("\nTime synced, epoch = %lu\n", (unsigned long)now);
}

// Local check only: the same formula as processTelemetry (S11 card)
float calcDewPoint(float t, float rh) {
  if (rh <= 0.0) rh = 0.1;
  double g = log(rh / 100.0) + (17.62 * t) / (243.12 + t);
  double dp = (243.12 * g) / (17.62 - g);
  return (float)(round(dp * 100.0) / 100.0);
}

const char* dewStatus(float dp) {
  if (dp < 2.0)  return "DRY";
  if (dp < 10.0) return "SAFE";
  return "FOXING RISK";
}

// Called only when the MQTT connection is down
void connectMqtt() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to IoT Hub (MQTT)...");
    if (mqtt.connect(DEVICE_ID, mqttUser.c_str(), SAS_TOKEN)) {
      Serial.println(" connected");
    } else {
      Serial.printf(" failed, rc=%d, retry in 5 s\n", mqtt.state());
      delay(5000);
    }
  }
}

void sendTelemetry() {
  float temperature = dht.readTemperature();
  float humidity    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 read failed, check wiring");
    return;
  }

  // Printed only for checking the test vectors; not sent
  float dp = calcDewPoint(temperature, humidity);
  Serial.printf("T=%.1f RH=%.1f dewPoint=%.2f status=%s\n",
                temperature, humidity, dp, dewStatus(dp));

  messageCount++;
  char payload[256];
  snprintf(payload, sizeof(payload),
           "{\"deviceId\":\"%s\",\"scenario\":\"%s\",\"temperature\":%.1f,\"humidity\":%.1f,"
           "\"msgCount\":%lu,\"timestamp\":%lu}",
           DEVICE_ID, SCENARIO, temperature, humidity,
           messageCount, (unsigned long)time(nullptr));

  if (mqtt.publish(mqttTopic.c_str(), payload)) {
    Serial.printf("[SENT] %s\n", payload);
  } else {
    Serial.println("[SEND FAILED] connection dropped, will reconnect");
  }
}

// ---------- Arduino entry points ----------
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\nScenario S11: Rare Books Library -> IoT Hub (MQTT)");

  dht.begin();
  connectWiFi();
  syncTime();

  tlsClient.setInsecure();  // simulation only
  mqttUser  = String(IOTHUB_HOST) + "/" + DEVICE_ID + "/?api-version=2021-04-12";
  // $.ct and $.ce set content type and encoding so Event Grid can read the JSON body
  mqttTopic = String("devices/") + DEVICE_ID +
              "/messages/events/$.ct=application%2Fjson&$.ce=utf-8";

  mqtt.setServer(IOTHUB_HOST, 8883);
  mqtt.setBufferSize(512);
  mqtt.setKeepAlive(120);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMqtt();   // reconnect only when the connection drops
  mqtt.loop();                            // keeps the single connection alive

  if (lastSendMs == 0 || millis() - lastSendMs >= SEND_INTERVAL_MS) {
    lastSendMs = millis();
    sendTelemetry();
  }
}