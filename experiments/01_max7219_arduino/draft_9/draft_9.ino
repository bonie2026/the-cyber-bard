#include <LedControl.h>

// Pin definitions
LedControl lc = LedControl(11, 13, 10, 4); // Dot matrix: DIN=11, CLK=13, CS=10, 4 displays
const int touchPin = 2;                    // Touch sensor connected to digital pin 2
const int buzzerPin = 8;                   // Buzzer connected to digital pin 8

// 8x8 dot matrix font data for common Python symbols/keywords (6 types)
const byte pythonSymbols[6][8] = {
  {B00010000, B00010000, B00011100, B00010100, B00010100, B00011100, B00000000, B00000000}, // 0: def
  {B00111000, B01000000, B01110000, B01000000, B01000000, B01000000, B00000000, B00000000}, // 1: for
  {B00100000, B00000000, B01100000, B00100000, B00100000, B01110000, B00000000, B00000000}, // 2: if
  {B00000000, B00000000, B01111100, B00000000, B01111100, B00000000, B00000000, B00000000}, // 3: =
  {B00000000, B00110000, B00110000, B00000000, B00110000, B00110000, B00000000, B00000000}, // 4: :
  {B00011000, B00100100, B01000010, B01000010, B01000010, B00100100, B00011000, B00000000}  // 5: ()
};

// Variable to track the logical progression of the "machine poetry"
int poeticStep = 0;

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
  int touchState = digitalRead(touchPin); // Read touch status

  // When touched: the screen displays structured Python syntax, and the buzzer ticks
  // *Note: If the sensor outputs LOW when pressed, change HIGH to LOW
  if (touchState == HIGH) {
    
    // Use a logical sequence progression across the 4 displays instead of pure random
    for (int d = 0; d < 4; d++) {
      int symbolIdx = (poeticStep + d) % 6; // Creates a shifting, rule-based syntax flow
      for (int row = 0; row < 8; row++) {
        lc.setRow(d, row, pythonSymbols[symbolIdx][row]);
      }
    }

    // Advance the logical poetic step for the next touch
    poeticStep = (poeticStep + 1) % 6;

    // Buzzer emits a short high-frequency tone simulating a crisp mechanical key
    tone(buzzerPin, 2000, 35); // Frequency 2000Hz, duration 35 ms
    
    delay(250); // Maintain display and debounce interval
  } 
  else {
    // When not touched: turn off buzzer, display standby waiting line on screen
    noTone(buzzerPin);
    for (int d = 0; d < 4; d++) {
      lc.clearDisplay(d);
      lc.setRow(d, 3, B00011000); 
    }
    delay(50);
  }
}
