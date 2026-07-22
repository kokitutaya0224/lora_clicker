// LoRaクリッカー 受信機
// マイコン: Arduino Pro Micro 3.3V/8MHz
// LoRa: E220-900T22D (3.3V)
//
// 配線:
//   E220 VCC  → 3.3V
//   E220 GND  → GND
//   E220 TX   → Pin 0 (RX1)
//   E220 RX   → Pin 1 (TX1)
//   E220 M0   → Pin 4
//   E220 M1   → Pin 5
//   E220 AUX  → Pin 6
//
// PCのUSBポートに挿すだけでキーボードとして認識される

#include <Keyboard.h>

const int PIN_M0  = 4;
const int PIN_M1  = 5;
const int PIN_AUX = 6;

const byte CMD_NEXT  = 0x01;
const byte CMD_PREV  = 0x02;
const byte CMD_BLACK = 0x03;

void setup() {
  pinMode(PIN_M0, OUTPUT);  digitalWrite(PIN_M0, LOW);
  pinMode(PIN_M1, OUTPUT);  digitalWrite(PIN_M1, LOW);
  pinMode(PIN_AUX, INPUT);

  Serial1.begin(9600); // LoRa通信 (Pin 0=RX, 1=TX)
  Keyboard.begin();
}

void loop() {
  if (!Serial1.available()) return;

  byte cmd = Serial1.read();
  switch (cmd) {
    case CMD_NEXT:
      Keyboard.press(KEY_RIGHT_ARROW);
      delay(50);
      Keyboard.releaseAll();
      break;
    case CMD_PREV:
      Keyboard.press(KEY_LEFT_ARROW);
      delay(50);
      Keyboard.releaseAll();
      break;
    case CMD_BLACK:
      Keyboard.press('b');
      delay(50);
      Keyboard.releaseAll();
      break;
  }
}
