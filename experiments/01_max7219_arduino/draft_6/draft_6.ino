#include <LedControl.h>

// 引脚定义：DIN=11, CLK=13, CS=10, 数量=4（4合1点阵屏）
LedControl lc = LedControl(11, 13, 10, 4);

const int touchPin = 2;        // 触摸传感器接数字引脚 2

// 定义 Python 常用符号/关键字的 8x8 点阵字型数据（共 6 种）
// 分别代表：1. "def" 核心、2. "for" 循环、3. "if" 条件、4. 赋值符号 "="、5. 冒号 ":"、6. 括号 "()"
const byte pythonSymbols[6][8] = {
  // 1. 类似字母 'd' 或关键字特征
  {B00010000, B00010000, B00011100, B00010100, B00010100, B00011100, B00000000, B00000000}, 
  // 2. 类似字母 'f'
  {B00111000, B01000000, B01110000, B01000000, B01000000, B01000000, B00000000, B00000000}, 
  // 3. 类似字母 'i'
  {B00100000, B00000000, B01100000, B00100000, B00100000, B01110000, B00000000, B00000000}, 
  // 4. 等号 "="
  {B00000000, B00000000, B01111100, B00000000, B01111100, B00000000, B00000000, B00000000}, 
  // 5. 冒号 ":"
  {B00000000, B00110000, B00110000, B00000000, B00110000, B00110000, B00000000, B00000000}, 
  // 6. 括号 "()"
  {B00011000, B00100100, B01000010, B01000010, B01000010, B00100100, B00011000, B00000000}  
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
  // *注：如果你的传感器是按下为 LOW，请把 HIGH 改成 LOW
  if (touchState == HIGH) {
    
    // 随机在 4 个屏幕上组合出不同的 Python 语法片段
    for (int d = 0; d < 4; d++) {
      int randomIdx = random(0, 6); // 从 6 种 Python 符号中随机挑一个
      
      // 将对应的字型画到第 d 个点阵屏上
      for (int row = 0; row < 8; row++) {
        lc.setRow(d, row, pythonSymbols[randomIdx][row]);
      }
    }
    
    // 防连击的小间隔，确保手指按下时立刻呈现且稳定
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