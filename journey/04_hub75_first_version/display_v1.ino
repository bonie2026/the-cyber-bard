#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <Adafruit_GFX.h>
#include <math.h>

// 填入同一个手机 2.4GHz 热点信息
const char* HOTSPOT_SSID = "YOUR_HOTSPOT_SSID";
const char* HOTSPOT_PASS = "YOUR_HOTSPOT_PASSWORD";
const unsigned int UDP_PORT = 4210;

WiFiUDP udp;
char udpBuf[32];

constexpr int WIDTH = 64;
constexpr int HEIGHT = 32;
const char* MSG = "HELLO";

HUB75_I2S_CFG::i2s_pins pins = {
  18,  // R1
  13,  // G1
  19,  // B1
  21,  // R2
  23,  // G2
  27,  // B2
  26,  // A
  14,  // B
  25,  // C
  4,   // D
  -1,  // E
  2,   // LAT
  32,  // OE
  33   // CLK
};

MatrixPanel_I2S_DMA *display = nullptr;
GFXcanvas16 textCanvas(WIDTH, HEIGHT);

struct Particle {
  float homeX, homeY;
  float dispX, dispY;
  float x, y;
  uint16_t color;
};

constexpr int MAX_PARTICLES = 600;
Particle particles[MAX_PARTICLES];
int particleCount = 0;

float targetScatter = 0.0f;
float currentScatter = 0.0f;

void initTextParticles() {
  textCanvas.fillScreen(0);
  textCanvas.setTextWrap(false);
  textCanvas.setTextSize(1);
  textCanvas.setTextColor(display->color565(255, 255, 255));
  textCanvas.setCursor(17, 12);
  textCanvas.print(MSG);

  particleCount = 0;
  uint16_t *buf = textCanvas.getBuffer();
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      uint16_t c = buf[y * WIDTH + x];
      if (c != 0 && particleCount < MAX_PARTICLES) {
        float angle = random(0, 6283) / 1000.0f;
        float radius = random(6, 24) / 1.0f;
        particles[particleCount++] = {
          (float)x,
          (float)y,
          cosf(angle) * radius,
          sinf(angle) * radius * 0.7f,
          (float)x,
          (float)y,
          c
        };
      }
    }
  }
}

void connectHotspot() {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(HOTSPOT_SSID, HOTSPOT_PASS);

  Serial.print("屏幕端正在连接热点: ");
  Serial.println(HOTSPOT_SSID);

  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("屏幕端已连上，IP: ");
    Serial.println(WiFi.localIP());
    udp.begin(UDP_PORT);
  } else {
    Serial.println("屏幕端热点连接超时");
  }
}

void pollUdpScatter() {
  int packetSize = udp.parsePacket();
  while (packetSize > 0) {
    int len = udp.read(udpBuf, sizeof(udpBuf) - 1);
    if (len > 0) {
      udpBuf[len] = '\0';
      String msg = String(udpBuf);
      msg.trim();
      float val = msg.toFloat();
      if (val < 0.0f) val = 0.0f;
      if (val > 1.0f) val = 1.0f;
      targetScatter = val;
    }
    packetSize = udp.parsePacket();
  }
}

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(0));

  HUB75_I2S_CFG config(WIDTH, HEIGHT, 1, pins);
  display = new MatrixPanel_I2S_DMA(config);
  display->begin();
  display->setBrightness8(45);
  display->fillScreen(0);

  initTextParticles();
  connectHotspot();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    pollUdpScatter();
  }

  static unsigned long lastFrame = 0;
  if (millis() - lastFrame < 20) return;
  lastFrame = millis();

  float lerpSpeed = (targetScatter > currentScatter) ? 0.25f : 0.12f;
  currentScatter += (targetScatter - currentScatter) * lerpSpeed;

  display->fillScreen(0);
  for (int i = 0; i < particleCount; i++) {
    Particle &p = particles[i];
    float goalX = p.homeX + p.dispX * currentScatter;
    float goalY = p.homeY + p.dispY * currentScatter;

    p.x += (goalX - p.x) * 0.35f;
    p.y += (goalY - p.y) * 0.35f;

    int ix = (int)roundf(p.x);
    int iy = (int)roundf(p.y);
    if (ix >= 0 && ix < WIDTH && iy >= 0 && iy < HEIGHT) {
      display->drawPixel(ix, iy, p.color);
    }
  }
}
