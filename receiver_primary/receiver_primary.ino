// LoRaクリッカー 受信機（プライマリ / LoRa共有・USB×4構成の1枚目）
// マイコン: Arduino Pro Micro 3.3V/8MHz
// LoRa: E220-900T22D (3.3V)
//
// 配線（すべてPro Microのデジタルピン/D端子）:
//   E220 VCC  → 3.3V
//   E220 GND  → GND
//   E220 TX   → D0 (RX1)
//   E220 RX   → D1 (TX1)
//   E220 M0   → D4
//   E220 M1   → D5
//   E220 AUX  → D6
//
// セカンダリ基板への中継出力（同一筐体内でセカンダリ基板のD7/D8/GNDへ直結）:
//   D7  → 各セカンダリ基板のD7（次スライドパルス）
//   D8  → 各セカンダリ基板のD8（前スライドパルス）
//   GND → 各セカンダリ基板のGND（信号の基準電位を揃えるため必須）
//
// このボード自身もPC(1台目)にUSBキーボードとして認識される

#include <Keyboard.h>

const int PIN_M0  = 4;
const int PIN_M1  = 5;
const int PIN_AUX = 6;

const int PIN_NEXT_OUT = 7;
const int PIN_PREV_OUT = 8;

// 送信機側のPAIR_IDと一致させること。別系統のクリッカーからの信号は無視する。
const byte PAIR_ID = 0x01;

const byte CMD_NEXT = 0x01;
const byte CMD_PREV = 0x02;

const int PULSE_MS = 50;

void setup() {
  pinMode(PIN_M0, OUTPUT);  digitalWrite(PIN_M0, LOW);
  pinMode(PIN_M1, OUTPUT);  digitalWrite(PIN_M1, LOW);
  pinMode(PIN_AUX, INPUT);

  pinMode(PIN_NEXT_OUT, OUTPUT); digitalWrite(PIN_NEXT_OUT, LOW);
  pinMode(PIN_PREV_OUT, OUTPUT); digitalWrite(PIN_PREV_OUT, LOW);

  Serial1.begin(9600); // LoRa通信 (D0=RX, D1=TX)
  Keyboard.begin();
}

void pulse(int pin) {
  digitalWrite(pin, HIGH);
  delay(PULSE_MS);
  digitalWrite(pin, LOW);
}

void loop() {
  if (!Serial1.available()) return;
  byte id = Serial1.read();

  unsigned long t0 = millis();
  while (!Serial1.available()) {
    if (millis() - t0 > 50) return; // 2バイト目が来ないパケットは破棄
  }
  byte cmd = Serial1.read();

  if (id != PAIR_ID) return; // 別系統のクリッカーからの信号は無視

  switch (cmd) {
    case CMD_NEXT:
      Keyboard.press(KEY_RIGHT_ARROW);
      delay(50);
      Keyboard.releaseAll();
      pulse(PIN_NEXT_OUT);
      break;
    case CMD_PREV:
      Keyboard.press(KEY_LEFT_ARROW);
      delay(50);
      Keyboard.releaseAll();
      pulse(PIN_PREV_OUT);
      break;
  }
}
