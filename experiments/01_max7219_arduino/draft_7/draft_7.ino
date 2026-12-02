#include <LedControl.h>

// 引脚定义
LedControl lc = LedControl(11, 13, 10, 4); // 点阵屏：DIN=11, CLK=13, CS=10, 4个屏幕
const int touchPin = 2;                    // 触摸传感器接数字引脚 2
const int buzzerPin = 8;                   // 蜂鸣器接数字引脚 8

// Python 常用符号/关键字的 8x8 点阵字型数据（6 种）
const byte pythonSymbols[6][8] = {
  {B00010000, B00010000, B00011100, B00010100, B00010100, B00011100, B00000000, B00000000}, // def
  {B00111000, B01000000, B01110000, B01000000, B01000000, B01000000, B00000000, B00000000}, // for
  {B00100000, B00000000, B01100000, B00100000, B00100000, B01110000, B00000000, B00000000}, // if
  {B00000000, B00000000, B01111100, B00000000, B01111100, B00000000, B00000000, B00000000}, // =
  {B00000000, B00110000, B00110000, B00000000, B00110000, B00110000, B00000000, B00000000}, // :
  {B00011000, B00100100, B01000010, B01000010, B01000010, B00100100, B00011000, B00000000}  // ()
};

void setup() {
  Serial.begin(9600);
  pinMode(touchPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  
  int devices = lc.getDeviceCount();
  for (int i = 0; i < devices; i++) {
    lc.shutdown(i, false);
    lc.setIntensity(i, 8); 
    lc.clearDisplay(i);    
  }
}

void loop() {
  int touchState = digitalRead(touchPin); // 读取触摸状态

  // 当手指按下时：屏幕瞬间呈现 Python 符号，蜂鸣器同时发出类似打字机的滴答声
  // *注：如果传感器是按下为 LOW，请把 HIGH 改成 LOW
  if (touchState == HIGH) {
    
    // 随机在 4 个屏幕上组合出不同的 Python 语法片段
    for (int d = 0; d < 4; d++) {
      int randomIdx = random(0, 6); 
      for (int row = 0; row < 8; row++) {
        lc.setRow(d, row, pythonSymbols[randomIdx][row]);
      }
    }

    // 蜂鸣器发出短促的高频音，模拟机械按键或电路运作的清脆声音
    tone(buzzerPin, 2000, 35); // 频率 2000Hz，持续 35 毫秒
    
    delay(200); // 维持显示和防连击间隔
  } 
  else {
    // 没有触摸时：关闭蜂鸣器，屏幕显示待机等待线
    noTone(buzzerPin);
    for (int d = 0; d < 4; d++) {
      lc.clearDisplay(d);
      lc.setRow(d, 3, B00011000); 
    }
    delay(50);
  }
}