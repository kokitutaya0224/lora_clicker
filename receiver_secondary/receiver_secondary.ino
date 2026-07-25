// LoRaクリッカー 受信機（セカンダリ / プライマリ基板からの中継信号でUSB出力するだけの基板）
// マイコン: Arduino Pro Micro 3.3V/8MHz
// LoRaモジュールは接続しない（受信とPAIR_ID判定はプライマリ基板が担当するため不要）
//
// 配線（すべてPro Microのデジタルピン/D端子）:
//   プライマリ基板 D7  → このボードのD7（次スライドパルス）
//   プライマリ基板 D8  → このボードのD8（前スライドパルス）
//   プライマリ基板 GND → このボードのGND（信号の基準電位を揃えるため必須）
//
// PCのUSBポートに挿すだけでキーボードとして認識される

#include <Keyboard.h>

const int PIN_NEXT_IN = 7;
const int PIN_PREV_IN = 8;

bool lastNext = false;
bool lastPrev = false;

void setup() {
  pinMode(PIN_NEXT_IN, INPUT);
  pinMode(PIN_PREV_IN, INPUT);
  Keyboard.begin();
}

void loop() {
  bool next = digitalRead(PIN_NEXT_IN) == HIGH;
  bool prev = digitalRead(PIN_PREV_IN) == HIGH;

  if (next && !lastNext) {
    Keyboard.press(KEY_RIGHT_ARROW);
    delay(50);
    Keyboard.releaseAll();
  }
  if (prev && !lastPrev) {
    Keyboard.press(KEY_LEFT_ARROW);
    delay(50);
    Keyboard.releaseAll();
  }

  lastNext = next;
  lastPrev = prev;
}
