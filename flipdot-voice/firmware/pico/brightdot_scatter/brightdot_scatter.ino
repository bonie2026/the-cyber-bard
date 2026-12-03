/*
 * BrightDot 翻点面板 - 散开度显示（电脑中转版）
 * Workplace Anxiety 板（Pico + 板载 MAX3485），板卡包: Arduino Mbed OS RP2040
 *   GP1 -> MAX3485 DI   GP2 -> DE+/RE   面板地址 '1'，9600 8N1
 *
 * 通过 USB 串口接收命令（每条一行）：
 *   S0.42        散开度 0.00 ~ 1.00 -> 画散开的小点
 *   THELLO|HI    显示文字（| 分两行）
 *   FA3          把画点字体改成 0xA3
 *   W            字体扫描：每种字体画一条斜线，找出支持上下定位的字体
 *   X            模式扫描：每种段落模式画一条斜线
 *   ME5          把画点用的段落模式改成 0xE5
 *   L7           把文字第二行的位置改成 7
 *   B3           把散点横带放在第 3 行（并画一次测试）
 *   Z            文字测试：每种字体显示 HELLO WORLD，找最窄的字体
 *   Y            文字测试：每种模式显示 HELLO WORLD，看有没有会自动滚动的模式
 *   H            高度测试：把 ' ` - ~ . , _ : 这些字符排成一排，看它们各自在什么高度
 * 电脑端用 scatter_bridge.py 把传感器的 UDP 数据转发过来。
 */

const int PIN_TX = 1;
const int PIN_DE = 2;

const long    BAUD = 9600;
const uint8_t ADDR = '1';

// ---- 屏幕尺寸（点），按你的屏幕调整 ----
const int DISP_W = 20;           // 屏幕宽度（列）
const int DISP_H = 14;           // 屏幕高度（行）
uint8_t       DOT_FONT  = 0xA7;  // 画点用的字体（可用 F 命令修改）
uint8_t       DOT_MODE  = 0xE4;  // 画点用的段落模式（可用 M 命令修改）
const uint8_t TEXT_FONT = 0xA7;  // 文字用的字体
uint8_t       LINE2_Y   = 7;     // 文字第二行位置（可用 L 命令修改）

// 屏幕一次只能显示一"行"（字体高 8 点），所以散点放在一条横带里，
// 横带里用不同高度的字符做出上下错落
uint8_t       BAND_Y    = 3;     // 横带的位置（0 = 最上面，6 = 最下面），可用 B 命令修改
const char    DOT_CHARS[] = "'-.";  // 用来当"点"的字符（上、中、下）

const int MIN_DOTS = 2;          // 散开度 0 时的点数
const int MAX_DOTS = 24;         // 散开度 1 时的点数（太多会超出单条消息长度）

#define TIMERAWL (*(volatile uint32_t *)0x40054028)
#define SIO_SET  (*(volatile uint32_t *)0xd0000014)
#define SIO_CLR  (*(volatile uint32_t *)0xd0000018)

void softWrite(uint8_t b) {
  uint32_t bitUs = 1000000UL / BAUD;
  noInterrupts();
  uint32_t t0 = TIMERAWL;
  SIO_CLR = (1u << PIN_TX);
  for (int i = 0; i < 8; i++) {
    while ((uint32_t)(TIMERAWL - t0) < bitUs * (i + 1)) {}
    if (b & (1 << i)) SIO_SET = (1u << PIN_TX); else SIO_CLR = (1u << PIN_TX);
  }
  while ((uint32_t)(TIMERAWL - t0) < bitUs * 9) {}
  SIO_SET = (1u << PIN_TX);
  while ((uint32_t)(TIMERAWL - t0) < bitUs * 10) {}
  interrupts();
}

void checksum(const uint8_t *d, int n, uint8_t &c0, uint8_t &c1) {
  c0 = 0x9C; c1 = 0x26;
  for (int i = 0; i < n; i++) {
    c0 ^= d[i]; c0 = (c0 >> 1) ^ ((c0 & 0x01) ? 0x95 : 0);
    c1 ^= d[i]; c1 = (c1 << 1) ^ ((c1 & 0x80) ? 0x65 : 0);
  }
}

void sendFrame(uint8_t cmd, const uint8_t *data, int dataLen) {
  uint8_t body[220];
  int n = 0;
  body[n++] = ADDR;
  body[n++] = 0;
  body[n++] = cmd;
  for (int i = 0; i < dataLen && n < 218; i++) body[n++] = data[i];
  body[1] = n;
  uint8_t c0, c1;
  checksum(body, n, c0, c1);

  digitalWrite(PIN_DE, HIGH);
  delayMicroseconds(200);
  softWrite(0x00); softWrite(0x00);
  softWrite(0x02);
  for (int i = 0; i < n; i++) softWrite(body[i]);
  softWrite(c0); softWrite(c1);
  delayMicroseconds(200);
  digitalWrite(PIN_DE, LOW);
}

void poll() { sendFrame(0xE1, nullptr, 0); }

// 发出一整屏内容（data 里是若干段 E4 y x font 文字，最后会补 FE）
void showData(uint8_t *data, int n) {
  data[n++] = 0xFE;
  poll();
  delay(100);
  sendFrame(0xE5, data, n);
  delay(100);
  sendFrame(0xE8, nullptr, 0);
}

int addSectionM(uint8_t *data, int n, uint8_t mode, int x, int y, uint8_t font, const char *text) {
  data[n++] = mode;
  data[n++] = 0x20 + y;
  data[n++] = 0x20 + x;
  data[n++] = font;
  for (const char *p = text; *p && n < 200; p++) data[n++] = *p;
  return n;
}

int addSection(uint8_t *data, int n, int x, int y, uint8_t font, const char *text) {
  data[n++] = 0xE4;
  data[n++] = 0x20 + y;
  data[n++] = 0x20 + x;
  data[n++] = font;
  for (const char *p = text; *p && n < 200; p++) data[n++] = *p;
  return n;
}

// 散开度 -> 小点
// 用一套固定的点布局：从中间往外排好顺序，散开度越大显示越多的点。
// 这样每次更新只增减几个点，不会整屏重新乱翻。人离开（散开度接近 0）后换一套新布局。
int  layoutX[MAX_DOTS];
char layoutC[MAX_DOTS];
bool layoutReady = false;

void makeLayout() {
  int cx = DISP_W / 2;
  int nChars = strlen(DOT_CHARS);
  int mid = nChars / 2;
  for (int i = 0; i < MAX_DOTS; i++) {
    float r = (float)(i + 1) / MAX_DOTS;          // 越后面的点离中间越远
    int span = max(1, (int)(cx * r + 0.5f));
    layoutX[i] = constrain(cx + (int)random(-span, span + 1), 0, DISP_W - 1);
    // 靠中间的点用中间高度的字符，外圈的点上下随机
    int range = (r < 0.3f) ? 0 : mid;
    layoutC[i] = DOT_CHARS[constrain(mid + (int)random(-range, range + 1), 0, nChars - 1)];
  }
  layoutReady = true;
}

int lastDots = -1;

void showScatter(float s) {
  if (s < 0) s = 0;
  if (s > 1) s = 1;
  if (!layoutReady || s < 0.05f) makeLayout();   // 没人时换一套新图案
  int dots = MIN_DOTS + (int)(s * (MAX_DOTS - MIN_DOTS) + 0.5f);
  if (dots == lastDots) return;                    // 点数没变就不刷新，避免白翻
  lastDots = dots;

  uint8_t data[210];
  int n = 0;
  for (int i = 0; i < dots; i++) {
    char ch[2] = { layoutC[i], 0 };
    n = addSectionM(data, n, DOT_MODE, layoutX[i], BAND_Y, DOT_FONT, ch);
  }
  Serial.print("散开度 "); Serial.print(s, 2);
  Serial.print(" -> "); Serial.print(dots); Serial.println(" 个点");
  showData(data, n);
}

// 画一条从左上到右下的斜线，检查字体是否支持 y 定位
void showDiagonal(uint8_t font, uint8_t mode) {
  uint8_t data[210];
  int n = 0;
  for (int i = 0; i < DISP_H; i++) {
    int x = i * (DISP_W - 1) / (DISP_H - 1);
    n = addSectionM(data, n, mode, x, i, font, ".");
  }
  showData(data, n);
}

void fontSweep() {
  for (uint8_t f = 0xA0; f <= 0xAF; f++) {
    char label[4];
    snprintf(label, sizeof(label), "%02X", f);
    Serial.print("字体 0x"); Serial.print(label); Serial.println("：先显示编号，再画斜线");
    uint8_t data[40];
    int n = addSection(data, 0, 0, 0, 0xA4, label);
    showData(data, n);
    delay(2500);
    showDiagonal(f, 0xE4);
    delay(4500);
  }
  Serial.println("扫描结束");
}

// 高度测试：一排不同的符号，每个隔 2 列
void heightTest() {
  const char *chars = "'`-~.,_:";
  uint8_t data[120];
  int n = 0;
  for (int i = 0; chars[i]; i++) {
    char ch[2] = { chars[i], 0 };
    n = addSectionM(data, n, DOT_MODE, 1 + i * 2, BAND_Y, DOT_FONT, ch);
  }
  Serial.println("高度测试（从左到右）: '  `  -  ~  .  ,  _  :");
  showData(data, n);
}

void showText(String s);

// 用指定的字体和模式显示一段文字
void showRaw(uint8_t mode, uint8_t font, const char *text) {
  uint8_t data[80];
  int n = addSectionM(data, 0, mode, 0, 0, font, text);
  showData(data, n);
}

void textFontSweep() {
  for (uint8_t f = 0xA0; f <= 0xAF; f++) {
    char label[4];
    snprintf(label, sizeof(label), "%02X", f);
    Serial.print("字体 0x"); Serial.println(label);
    showRaw(0xE4, 0xA4, label);
    delay(2000);
    showRaw(0xE4, f, "HELLO WORLD");
    delay(5000);
  }
  Serial.println("字体文字测试结束");
}

void textModeSweep() {
  const uint8_t modes[] = {0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF};
  for (uint8_t m : modes) {
    char label[4];
    snprintf(label, sizeof(label), "%02X", m);
    Serial.print("模式 0x"); Serial.println(label);
    showRaw(0xE4, 0xA4, label);
    delay(2000);
    showRaw(m, TEXT_FONT, "HELLO WORLD");
    delay(8000);                                   // 多等一会儿，看会不会自己滚动
  }
  Serial.println("模式文字测试结束");
}

void modeSweep() {
  Serial.println("先显示两行文字 AB|CD");
  showText("AB|CD");
  delay(4000);
  const uint8_t modes[] = {0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF};
  for (uint8_t m : modes) {
    char label[4];
    snprintf(label, sizeof(label), "%02X", m);
    Serial.print("模式 0x"); Serial.print(label); Serial.println("：先显示编号，再画斜线");
    uint8_t data[40];
    int n = addSection(data, 0, 0, 0, 0xA4, label);
    showData(data, n);
    delay(2500);
    showDiagonal(DOT_FONT, m);
    delay(4500);
  }
  Serial.println("扫描结束");
}

void showText(String s) {
  int bar = s.indexOf('|');
  String l1 = (bar >= 0) ? s.substring(0, bar) : s;
  String l2 = (bar >= 0) ? s.substring(bar + 1) : "";
  uint8_t data[210];
  int n = addSection(data, 0, 0, 0, TEXT_FONT, l1.c_str());
  if (l2.length()) n = addSection(data, n, 0, LINE2_Y, TEXT_FONT, l2.c_str());
  Serial.println("文字: " + s);
  showData(data, n);
}

unsigned long lastPoll = 0;

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);
  pinMode(PIN_TX, OUTPUT);
  pinMode(PIN_DE, OUTPUT);
  digitalWrite(PIN_DE, LOW);
  SIO_SET = (1u << PIN_TX);
  randomSeed(analogRead(A0) ^ micros());

  delay(1500);
  showText("READY");
}

void loop() {
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');
    s.trim();
    if (s.length() > 1 && (s[0] == 'S' || s[0] == 's')) {
      showScatter(s.substring(1).toFloat());
    } else if (s.length() > 1 && (s[0] == 'T' || s[0] == 't')) {
      showText(s.substring(1));
    } else if (s.length() > 1 && (s[0] == 'F' || s[0] == 'f')) {
      DOT_FONT = (uint8_t)strtol(s.substring(1).c_str(), nullptr, 16);
      Serial.print("画点字体改为 0x"); Serial.println(DOT_FONT, HEX);
      showDiagonal(DOT_FONT, DOT_MODE);
    } else if (s.length() > 1 && (s[0] == 'M' || s[0] == 'm')) {
      DOT_MODE = (uint8_t)strtol(s.substring(1).c_str(), nullptr, 16);
      Serial.print("段落模式改为 0x"); Serial.println(DOT_MODE, HEX);
      showDiagonal(DOT_FONT, DOT_MODE);
    } else if (s.length() > 1 && (s[0] == 'L' || s[0] == 'l')) {
      LINE2_Y = (uint8_t)s.substring(1).toInt();
      Serial.print("第二行位置改为 "); Serial.println(LINE2_Y);
      showText("AB|CD");
    } else if (s.length() > 1 && (s[0] == 'B' || s[0] == 'b')) {
      BAND_Y = (uint8_t)s.substring(1).toInt();
      Serial.print("横带位置改为 "); Serial.println(BAND_Y);
      heightTest();
    } else if (s == "Z" || s == "z") {
      textFontSweep();
    } else if (s == "Y" || s == "y") {
      textModeSweep();
    } else if (s == "H" || s == "h") {
      heightTest();
    } else if (s == "X" || s == "x") {
      modeSweep();
    } else if (s == "W" || s == "w") {
      fontSweep();
    } else if (s.length()) {
      Serial.println("未知命令，用 S0.5 或 THELLO");
    }
    lastPoll = millis();
  }
  if (millis() - lastPoll > 20000) {               // 每 20 秒保活
    poll();
    lastPoll = millis();
  }
}
