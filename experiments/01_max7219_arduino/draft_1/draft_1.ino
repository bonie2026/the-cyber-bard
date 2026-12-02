#include <LedControl.h>

// 引脚定义：DIN=11, CLK=13, CS=10, 数量=4（因为你的是4合1点阵屏）
LedControl lc=LedControl(11, 13, 10, 4);

const int soundSensorPin = A0; // 声音传感器接 A0

void setup() {
  Serial.begin(9600);
  
  // 初始化全部 4 个点阵屏
  int devices = lc.getDeviceCount();
  for(int i=0; i<devices; i++) {
    lc.shutdown(i, false);
    lc.setIntensity(i, 8); // 设置亮度 (0~15)
    lc.clearDisplay(i);    // 清空屏幕
  }
}

void loop() {
  int soundVal = analogRead(soundSensorPin); // 读取声音数值
  Serial.println(soundVal);                  // 可以在串口监视器里看数值

  // 如果声音超过一定阈值（比如安静时突然说话），就在点阵上随机亮起几个像素模拟“机器正在思考”
  if (soundVal > 400) { 
    for(int d=0; d<4; d++) {
      for(int r=0; r<8; r++) {
        for(int c=0; c<8; c++) {
          lc.setRow(d, r, random(255)); // 随机显示像素行
        }
      }
    }
    delay(100);
  } else {
    // 安静时清空或显示一条平静的横线
    for(int d=0; d<4; d++) {
      lc.setRow(d, 3, B00011000); 
    }
  }
  delay(50);
}