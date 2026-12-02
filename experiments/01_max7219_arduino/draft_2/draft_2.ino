#include <LedControl.h>

// 引脚定义：DIN=11, CLK=13, CS=10, 数量=4（4合1点阵屏）
LedControl lc = LedControl(11, 13, 10, 4);

const int soundSensorPin = A0; // 声音传感器接 A0
bool isComposing = false;      // 是否正在“写诗”

void setup() {
  Serial.begin(9600);
  
  // 初始化全部 4 个点阵屏
  int devices = lc.getDeviceCount();
  for (int i = 0; i < devices; i++) {
    lc.shutdown(i, false);
    lc.setIntensity(i, 8); // 设置亮度 (0~15)
    lc.clearDisplay(i);    // 清空屏幕
  }
}

void loop() {
  int soundVal = analogRead(soundSensorPin); // 读取声音数值
  Serial.println(soundVal);

  // 当检测到声音超过阈值（有人说话或靠近）且当前没有在生成诗句时
  if (soundVal > 150 && !isComposing) {
    isComposing = true;
    
    // 1. 用当前的声音数值作为随机种子，确保每次听到的声音生成的“机器诗”都不一样
    randomSeed(soundVal * millis());

    // 2. 模拟机器“痛苦思考”的乱码闪烁
    for (int t = 0; t < 5; t++) {
      for (int d = 0; d < 4; d++) {
        for (int r = 0; r < 8; r++) {
          lc.setRow(d, r, random(255));
        }
      }
      delay(80);
    }

    // 3. 开始输出“机器语言诗歌”（在点阵上滚动显示抽象的十六进制代码图案）
    for (int line = 0; line < 6; line++) { // 生成6行“诗句”
      lc.clearDisplay(0);
      lc.clearDisplay(1);
      lc.clearDisplay(2);
      lc.clearDisplay(3);

      // 在不同的屏幕上随机点亮成类似代码的矩阵行
      for (int d = 0; d < 4; d++) {
        lc.setRow(d, 1, random(10, 250));
        lc.setRow(d, 3, random(50, 200));
        lc.setRow(d, 5, random(100, 255));
      }
      delay(400); // 模拟打字机逐行输出的节奏
    }

    // 4. 诗句输出完毕，恢复平静待机状态
    isComposing = false;
  } 
  else if (!isComposing) {
    // 待机状态：屏幕上显示一条微弱的、象征呼吸的等待线
    for (int d = 0; d < 4; d++) {
      lc.clearDisplay(d);
      lc.setRow(d, 3, B00011000); // 中间亮两个点
    }
    delay(100);
  }
}