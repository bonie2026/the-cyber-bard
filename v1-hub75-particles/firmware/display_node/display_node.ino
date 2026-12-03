#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <Adafruit_GFX.h>
#include <math.h>

// ==========================================
// 1. 手机 2.4GHz 热点与 UDP 配置（与传感器端保持一致）
// ==========================================
const char* HOTSPOT_SSID = "YOUR_HOTSPOT_SSID";
const char* HOTSPOT_PASS = "YOUR_HOTSPOT_PASSWORD";
const unsigned int UDP_PORT = 4210;

WiFiUDP udp;
char udpBuf[32];

// ==========================================
// 2. HUB75 64x32 屏幕与引脚配置
// ==========================================
constexpr int WIDTH = 64;
constexpr int HEIGHT = 32;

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
GFXcanvas16 poemCanvas(WIDTH, HEIGHT);

// ==========================================
// 3. 64x32 代码诗库（纯 ASCII 符号与短句，每行 <= 10 字符）
// ==========================================
struct Poem {
  const char* lines[4];
  int lineCount;
};

const Poem POEMS[] = {
  {
    {
      "// echo",
      "if near >",
      "  * pulse",
      nullptr
    },
    3
  },
  {
    {
      "~ dust ~",
      "if near:",
      "  + form",
      "  [poem]"
    },
    4
  },
  {
    {
      "~ * + >",
      "+ > ~ *",
      "* ~ > +",
      "> + * ~"
    },
    4
  },
  {
    {
      "let d = ~",
      "if close:",
      "  d -> * ;",
      nullptr
    },
    3
  }
};

constexpr int POEM_COUNT = sizeof(POEMS) / sizeof(POEMS[0]);
int currentPoemIdx = 0;
bool armedForNextPoem = false;
unsigned long awaySinceMs = 0;

// ==========================================
// 4. 粒子数据结构
// ==========================================
struct PoemParticle {
  float homeX;
  float homeY;
  float driftX;
  float driftY;
  float phase;
  float x;
  float y;
  uint8_t lineIdx;
  uint16_t baseColor;
};

constexpr int MAX_PARTICLES = 700;
PoemParticle particles[MAX_PARTICLES];
int particleCount = 0;

float targetScatter = 0.0f;
float currentScatter = 0.0f;

uint16_t getLineColor(int lineIdx) {
  switch (lineIdx) {
    case 0:  return display->color565(180, 235, 255);
    case 1:  return display->color565(150, 195, 255);
    case 2:  return display->color565(255, 225, 175);
    default: return display->color565(220, 210, 255);
  }
}

uint16_t scaleColor565(uint16_t c, float factor) {
  if (factor <= 0.0f) return 0;
  if (factor > 1.0f) factor = 1.0f;

  uint8_t r = ((c >> 11) & 0x1F) * 255 / 31;
  uint8_t g = ((c >> 5)  & 0x3F) * 255 / 63;
  uint8_t b = ( c        & 0x1F) * 255 / 31;

  r = (uint8_t)(r * factor);
  g = (uint8_t)(g * factor);
  b = (uint8_t)(b * factor);

  return display->color565(r, g, b);
}

void buildPoemParticles(int poemIdx) {
  const Poem &poem = POEMS[poemIdx];
  poemCanvas.fillScreen(0);
  poemCanvas.setTextWrap(false);
  poemCanvas.setTextSize(1);

  constexpr int LINE_H = 8;
  int totalTextH = poem.lineCount * LINE_H - 1;
  int startY = (HEIGHT - totalTextH) / 2;
  if (startY < 0) startY = 0;

  particleCount = 0;

  for (int l = 0; l < poem.lineCount; l++) {
    const char* txt = poem.lines[l];
    if (!txt) continue;

    int len = strlen(txt);
    int approxW = len * 6;
    int startX = (WIDTH - approxW) / 2;
    if (startX < 1) startX = 1;

    int yTop = startY + l * LINE_H;
    poemCanvas.fillScreen(0);
    poemCanvas.setCursor(startX, yTop);
    poemCanvas.setTextColor(0xFFFF);
    poemCanvas.print(txt);

    uint16_t *buf = poemCanvas.getBuffer();
    uint16_t lineCol = getLineColor(l);

    for (int py = yTop; py < yTop + LINE_H && py < HEIGHT; py++) {
      for (int px = 0; px < WIDTH; px++) {
        if (buf[py * WIDTH + px] != 0 && particleCount < MAX_PARTICLES) {
          float angle = random(0, 6283) / 1000.0f;
          float speed = random(4, 15) / 100.0f;
          particles[particleCount++] = {
            (float)px,
            (float)py,
            cosf(angle) * speed,
            sinf(angle) * speed,
            random(0, 6283) / 1000.0f,
            (float)random(0, WIDTH),
            (float)random(0, HEIGHT),
            (uint8_t)l,
            lineCol
          };
        }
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

float smoothStepRange(float x, float a, float b) {
  if (b <= a) return (x >= b) ? 1.0f : 0.0f;
  float t = (x - a) / (b - a);
  if (t < 0.0f) t = 0.0f;
  if (t > 1.0f) t = 1.0f;
  return t * t * (3.0f - 2.0f * t);
}

void updatePoemCycle(float scatterVal, unsigned long nowMs) {
  if (scatterVal > 0.25f) {
    armedForNextPoem = true;
    awaySinceMs = 0;
  } else {
    if (armedForNextPoem) {
      if (awaySinceMs == 0) {
        awaySinceMs = nowMs;
      } else if (nowMs - awaySinceMs >= 1500UL) {
        currentPoemIdx = (currentPoemIdx + 1) % POEM_COUNT;
        buildPoemParticles(currentPoemIdx);
        armedForNextPoem = false;
        awaySinceMs = 0;
      }
    }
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

  buildPoemParticles(currentPoemIdx);
  connectHotspot();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    pollUdpScatter();
  }

  unsigned long nowMs = millis();
  static unsigned long lastFrame = 0;
  if (nowMs - lastFrame < 25) return;
  lastFrame = nowMs;

  float lerpSpeed = (targetScatter > currentScatter) ? 0.22f : 0.10f;
  currentScatter += (targetScatter - currentScatter) * lerpSpeed;

  updatePoemCycle(currentScatter, nowMs);

  float gather = smoothStepRange(currentScatter, 0.12f, 0.65f);
  int totalLines = POEMS[currentPoemIdx].lineCount;
  float revealProgress = smoothStepRange(currentScatter, 0.55f, 0.98f) * totalLines;

  float tSec = nowMs * 0.001f;
  display->fillScreen(0);

  for (int i = 0; i < particleCount; i++) {
    PoemParticle &p = particles[i];

    p.x += p.driftX * (1.0f - 0.85f * gather) + sinf(tSec * 1.4f + p.phase) * 0.06f * (1.0f - gather);
    p.y += p.driftY * (1.0f - 0.85f * gather) + cosf(tSec * 1.2f + p.phase) * 0.06f * (1.0f - gather);

    if (p.x < 0) p.x += WIDTH;
    if (p.x >= WIDTH) p.x -= WIDTH;
    if (p.y < 0) p.y += HEIGHT;
    if (p.y >= HEIGHT) p.y -= HEIGHT;

    float drawX = p.x + (p.homeX - p.x) * gather;
    float drawY = p.y + (p.homeY - p.y) * gather;

    float lineFactor = revealProgress - (float)p.lineIdx;
    if (lineFactor < 0.0f) lineFactor = 0.0f;
    if (lineFactor > 1.0f) lineFactor = 1.0f;

    float breath = 0.75f + 0.25f * sinf(tSec * 2.2f + p.phase);
    float ambientDim = 0.24f * breath;
    float brightLevel = ambientDim + (1.0f - ambientDim) * gather * (0.35f + 0.65f * lineFactor);

    int ix = (int)roundf(drawX);
    int iy = (int)roundf(drawY);
    if (ix >= 0 && ix < WIDTH && iy >= 0 && iy < HEIGHT) {
      uint16_t col = scaleColor565(p.baseColor, brightLevel);
      if (col != 0) {
        display->drawPixel(ix, iy, col);
      }
    }
  }
}