// LoRaクリッカー 送信機
// マイコン: ESP32 DevKit
// LoRa: E220-900T22D (3.3V)
//
// 配線:
//   E220 VCC  → 3.3V
//   E220 GND  → GND
//   E220 TX   → GPIO16
//   E220 RX   → GPIO17
//   E220 M0   → GPIO18
//   E220 M1   → GPIO19
//   E220 AUX  → GPIO21
//   次スライドボタン → GPIO4  (もう片方はGND)
//   前スライドボタン → GPIO5  (もう片方はGND)
//   黒画面ボタン    → GPIO15 (もう片方はGND)

HardwareSerial LoRa(2);

const int PIN_M0    = 18;
const int PIN_M1    = 19;
const int PIN_AUX   = 21;

const int PIN_BTN_NEXT  = 4;
const int PIN_BTN_PREV  = 5;
const int PIN_BTN_BLACK = 15;

const byte CMD_NEXT  = 0x01;
const byte CMD_PREV  = 0x02;
const byte CMD_BLACK = 0x03;

const int DEBOUNCE_MS = 200;

void waitReady() {
  while (digitalRead(PIN_AUX) == LOW) delay(1);
  delay(2);
}

void sendCmd(byte cmd) {
  waitReady();
  LoRa.write(cmd);
}

void setup() {
  pinMode(PIN_M0, OUTPUT);  digitalWrite(PIN_M0, LOW);
  pinMode(PIN_M1, OUTPUT);  digitalWrite(PIN_M1, LOW);
  pinMode(PIN_AUX, INPUT);

  pinMode(PIN_BTN_NEXT,  INPUT_PULLUP);
  pinMode(PIN_BTN_PREV,  INPUT_PULLUP);
  pinMode(PIN_BTN_BLACK, INPUT_PULLUP);

  // RX=16, TX=17, 9600bps
  LoRa.begin(9600, SERIAL_8N1, 16, 17);
  waitReady();
}

void loop() {
  if (digitalRead(PIN_BTN_NEXT) == LOW) {
    sendCmd(CMD_NEXT);
    delay(DEBOUNCE_MS);
  }
  if (digitalRead(PIN_BTN_PREV) == LOW) {
    sendCmd(CMD_PREV);
    delay(DEBOUNCE_MS);
  }
  if (digitalRead(PIN_BTN_BLACK) == LOW) {
    sendCmd(CMD_BLACK);
    delay(DEBOUNCE_MS);
  }
}
