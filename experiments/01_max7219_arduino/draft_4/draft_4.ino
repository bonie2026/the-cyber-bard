#include <LedControl.h>

// 引脚定义：DIN=11, CLK=13, CS=10, 数量=4（4合1点阵屏）
LedControl lc = LedControl(11, 13, 10, 4);

const int touchPin = 2;        // 触摸传感器接数字引脚 2
bool isComposing = false;      // 是否正在“写诗”

void setup() {
  Serial.begin(9600);
  pinMode(touchPin, INPUT);    // 将触摸引脚设置为输入模式
  
  // 初始化全部 4 个点阵屏
  int devices = lc.getDeviceCount();
  for (int i = 0; i < devices; i++) {
    lc.shutdown(i, false);
    lc.setIntensity(i, 8); // 设置亮度 (0~15)
    lc.clearDisplay(i);    // 清空屏幕
  }
}

void loop() {
  int touchState = digitalRead(touchPin); // 读取触摸状态 (HIGH 或 LOW)

  // 当检测到手指触摸（HIGH 表示触发，如果你的传感器是按下为 LOW，可以把 HIGH 改成 LOW）
  if (touchState == HIGH && !isComposing) {
    isComposing = true;
    
    // 用当前时间作为随机种子，确保每一次触摸生成的“机器诗”都不一样
    randomSeed(millis());

    // 阶段一：触摸后的“唤醒/痛苦思考”（点阵上呈现短暂的信号噪点）
    for (int t = 0; t < 4; t++) {
      for (int d = 0; d < 4; d++) {
        lc.setRow(d, random(8), random(255));
      }
      delay(120);
    }

    // 阶段二：像老式打印机一样，逐行吐出“机器语言诗歌”
    for (int line = 0; line < 4; line++) {
      lc.clearDisplay(0);
      lc.clearDisplay(1);
      lc.clearDisplay(2);
      lc.clearDisplay(3);

      // 生成规整的机器码纹理
      for (int d = 0; d < 4; d++) {
        lc.setRow(d, 2, B10101010); 
        lc.setRow(d, 5, random(10, 250));
      }
      delay(500); // 慢速打字机的停顿感
    }

    // 阶段三：输出完毕，短暂停留后归于平静
    delay(1000);
    isComposing = false;
  } 
  else if (!isComposing) {
    // 待机状态：屏幕中央显示一条平静的等待线，象征呼吸
    for (int d = 0; d < 4; d++) {
      lc.clearDisplay(d);
      lc.setRow(d, 3, B00011000); 
    }
    delay(150);
  }
}