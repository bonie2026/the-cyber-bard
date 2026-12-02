#include <LedControl.h>

// 引脚定义：DIN=11, CLK=13, CS=10, 数量=4（4合1点阵屏）
LedControl lc = LedControl(11, 13, 10, 4);

const int touchPin = 2;        // 触摸传感器接数字引脚 2

// 定义几个代表“机器语言/诗歌”的英文字母或单词的字型（8x8 点阵数据）
// 这里以字母 'P', 'O', 'E', 'T', 'C', 'O', 'D', 'E' 为例
const byte letters[8][8] = {
  {B01111100, B01000100, B01000100, B01111100, B01000000, B01000000, B01000000, B01000000}, // P
  {B00111100, B01000010, B01000010, B01000010, B01000010, B01000010, B01000010, B00111100}, // O
  {B01111110, B01000000, B01000000, B01111100, B01000000, B01000000, B01000000, B01111110}, // E
  {B01111110, B00010000, B00010000, B00010000, B00010000, B00010000, B00010000, B00010000}, // T
  {B00111100, B01000010, B01000000, B01000000, B01000000, B01000000, B01000010, B00111100}, // C
  {B00111100, B01000010, B01000010, B01000010, B01000010, B01000010, B01000010, B00111100}, // O (重复)
  {B01000010, B01100110, B01010101, B01001001, B01000001, B01000001, B01000001, B01000001}, // D
  {B01111110, B01000000, B01000000, B01111100, B01000000, B01000000, B01000000, B01111110}  // E (重复)
};

void setup() {
  Serial.begin(9600);
  pinMode(touchPin, INPUT);
  
  int devices = lc.getDeviceCount();
  for (int i = 0; i < devices; i++) {
    lc.shutdown(i, false);
    lc.setIntensity(i, 8); 
    lc.clearDisplay(i);    
  }
}

void loop() {
  int touchState = digitalRead(touchPin); // 读取触摸状态

  // 当手指按下时（无延迟，瞬间响应）
  // *注：如果你的传感器是按下为LOW，请把 HIGH 改成 LOW
  if (touchState == HIGH) {
    
    // 随机挑选几个字母显示在 4 个屏幕上（形成一句随机的“机器英文诗”）
    for (int d = 0; d < 4; d++) {
      int randomIdx = random(0, 8); // 从 0~7 个字母中随机挑一个
      
      // 将对应的字型画到第 d 个点阵屏上
      for (int row = 0; row < 8; row++) {
        lc.setRow(d, row, letters[randomIdx][row]);
      }
    }
    
    // 按下期间保持显示，稍微给一点点防连击的小间隔即可，视觉上是“秒显”
    delay(200); 
  } 
  else {
    // 没有触摸时：显示一条清爽的待机状态线
    for (int d = 0; d < 4; d++) {
      lc.clearDisplay(d);
      lc.setRow(d, 3, B00011000); 
    }
    delay(50);
  }
}