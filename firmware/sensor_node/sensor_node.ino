#include <WiFi.h>
#include <WiFiUdp.h>

// 1. 填入你的手机 2.4GHz 热点信息
const char* HOTSPOT_SSID = "YOUR_HOTSPOT_SSID";
const char* HOTSPOT_PASS = "YOUR_HOTSPOT_PASSWORD";

// UDP 设置
const unsigned int UDP_PORT = 4210;
WiFiUDP udp;

// 2. 超声波引脚（沿用你刚调通的引脚，如 12 和 13，或 26 和 25）
const int TRIG_PIN = 25;
const int ECHO_PIN = 26;

// 互动距离区间（厘米）
const float NEAR_CM = 15.0f;
const float FAR_CM  = 90.0f;

float filteredScatter = 0.0f;
unsigned long lastUdpSend = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1.0f;
  return (duration * 0.0343f) * 0.5f;
}

void connectHotspot() {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(HOTSPOT_SSID, HOTSPOT_PASS);

  Serial.print("传感器端正在连接热点: ");
  Serial.println(HOTSPOT_SSID);

  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("传感器端已连上，IP: ");
    Serial.println(WiFi.localIP());
    udp.begin(UDP_PORT);
  } else {
    Serial.println("传感器端热点连接超时，稍后重试...");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  connectHotspot();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long lastRetry = 0;
    if (millis() - lastRetry > 5000) {
      lastRetry = millis();
      connectHotspot();
    }
  }

  float dist = readDistanceCm();
  float target = 0.0f;

  if (dist > 0.0f && dist < FAR_CM) {
    if (dist <= NEAR_CM) {
      target = 1.0f;
    } else {
      target = (FAR_CM - dist) / (FAR_CM - NEAR_CM);
    }
  }

  filteredScatter += (target - filteredScatter) * 0.25f;

  // 每 50ms 发送一次 UDP 散开度
  if (WiFi.status() == WL_CONNECTED && millis() - lastUdpSend >= 50) {
    lastUdpSend = millis();
    char payload[16];
    snprintf(payload, sizeof(payload), "%.2f", filteredScatter);

    udp.beginPacket(IPAddress(255, 255, 255, 255), UDP_PORT);
    udp.write((const uint8_t*)payload, strlen(payload));
    udp.endPacket();
  }

  Serial.print("Dist: ");
  Serial.print(dist, 1);
  Serial.print(" | Scatter: ");
  Serial.println(filteredScatter, 2);

  delay(40);
}