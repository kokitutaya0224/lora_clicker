// E220-900T22D 初期設定スケッチ
// 送信機・受信機それぞれに一回だけ書き込んで実行する
//
// 設定内容:
//   アドレス : 0x0001
//   チャンネル: 0x48 (922.125MHz ※日本の920MHz帯)
//   通信速度 : 9600bps / SF9 / LoRa
//   出力     : 22dBm (最大)
//
// 使い方:
//   1. このスケッチを書き込む
//   2. シリアルモニタ(115200bps)を開く
//   3. "Done" が表示されたら設定完了
//   4. 送信機/受信機それぞれのメインスケッチを書き込む
//
// ESP32用ピン設定 (Pro Microで使う場合は下のコメントを参照)
const int PIN_M0  = 18; // Pro Micro: 4
const int PIN_M1  = 19; // Pro Micro: 5
const int PIN_AUX = 21; // Pro Micro: 6

// ESP32: HardwareSerial LoRa(2); begin(9600, SERIAL_8N1, 16, 17)
// Pro Micro: Serial1 を使用

HardwareSerial LoRa(2); // ESP32用 (Pro Microはこの行を削除してSerial1を使う)

void waitReady() {
  while (digitalRead(PIN_AUX) == LOW) delay(1);
  delay(10);
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(PIN_M0, OUTPUT);
  pinMode(PIN_M1, OUTPUT);
  pinMode(PIN_AUX, INPUT);

  // 設定モード (M0=HIGH, M1=HIGH)
  digitalWrite(PIN_M0, HIGH);
  digitalWrite(PIN_M1, HIGH);
  delay(100);

  LoRa.begin(9600, SERIAL_8N1, 16, 17); // Pro Micro: Serial1.begin(9600);
  waitReady();

  // 設定コマンド送信
  // C0 ADDH ADDL NETID REG0  REG1  REG2  REG3
  // C0 00   01   00   62    00    48    03
  //    └アドレス0x0001  └9600bps/SF9  └CH=0x48(922MHz)  └標準設定
  byte config[] = {0xC0, 0x00, 0x01, 0x00, 0x62, 0x00, 0x48, 0x03};
  LoRa.write(config, sizeof(config));
  delay(200);

  // レスポンス確認
  Serial.print("Response: ");
  bool ok = false;
  while (LoRa.available()) {
    byte b = LoRa.read();
    Serial.printf("%02X ", b);
    if (b == 0xC1) ok = true;
  }
  Serial.println();

  if (ok) {
    Serial.println("Done! 設定完了。メインスケッチを書き込んでください。");
  } else {
    Serial.println("Error: レスポンスなし。配線を確認してください。");
  }

  // 通常モードに戻す
  digitalWrite(PIN_M0, LOW);
  digitalWrite(PIN_M1, LOW);
}

void loop() {}
