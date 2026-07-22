# LoRaワイヤレスプレゼンクリッカー

500m対応のプレゼン用ワイヤレスクリッカー。  
LoRa（922MHz）で送受信し、受信機はPCにUSBキーボードとして認識される。

---

## 必要部品

### 送信機（手持ちクリッカー本体）

| 部品 | 型番・仕様 | 概算価格 |
|------|-----------|---------|
| マイコン | ESP32 DevKitC | 600〜1,000円 |
| LoRaモジュール | EBYTE E220-900T22D（技適取得済み） | 800〜1,500円 |
| タクトスイッチ | 6mm角 ×2個 | 50円 |
| LiPoバッテリー | 3.7V 500mAh程度 | 500〜800円 |
| 充電モジュール | TP4056（MicroUSB付き） | 100〜200円 |
| ケース | 3Dプリントまたは小型プラケース | 任意 |

### 受信機（PCに挿すUSBドングル）

| 部品 | 型番・仕様 | 概算価格 |
|------|-----------|---------|
| マイコン | Arduino Pro Micro **3.3V版** | 400〜800円 |
| LoRaモジュール | EBYTE E220-900T22D（同上） | 800〜1,500円 |
| 小型ケース | 任意 | 任意 |

**合計目安: 3,500〜6,000円**

> ⚠️ Arduino Pro Micro は必ず **3.3V/8MHz版** を選ぶこと（5V版だとE220が壊れる）

---

## 配線図

### 送信機（ESP32 + E220）

```
ESP32              E220-900T22D
-----              ------------
3.3V      →        VCC
GND       →        GND
GPIO16    ←        TX
GPIO17    →        RX
GPIO18    →        M0
GPIO19    →        M1
GPIO21    ←        AUX

GPIO4  ─[次スライドボタン]─ GND
GPIO5  ─[前スライドボタン]─ GND
```

### 受信機（Arduino Pro Micro 3.3V + E220）

```
Pro Micro          E220-900T22D
---------          ------------
3.3V      →        VCC
GND       →        GND
Pin 0     ←        TX  (RX1)
Pin 1     →        RX  (TX1)
Pin 4     →        M0
Pin 5     →        M1
Pin 6     ←        AUX
```

---

## セットアップ手順（簡単インストール）

各フォルダの `flash.sh` が、arduino-cliの導入・必要ボードコアの
インストール・コンパイル・書き込みまで自動で行う（初回はarduino-cliの
Homebrewインストールを聞かれる）。手動でのArduino IDE操作やコード編集は不要。

### Step 1: LoRaモジュールの初期設定（両方に実施・最初の1回だけ）

```bash
# ESP32（送信機）をUSB接続してから:
cd configure_lora/configure_lora_esp32 && ./flash.sh
# シリアルモニタが開くので "Done" と表示されるのを確認したらCtrl+Cで終了

# 受信機のArduino Pro Micro(3.3V版)をUSB接続してから:
cd configure_lora/configure_lora_promicro && ./flash.sh
# 同様に "Done" を確認
```

### Step 2: メインスケッチの書き込み

```bash
cd transmitter && ./flash.sh   # ESP32に書き込み
cd receiver && ./flash.sh      # Pro Microに書き込み
```

### Step 3: 動作確認

1. 受信機をPCのUSBポートに挿す
2. 送信機の電源を入れる（LiPoをTP4056に接続）
3. Keynote / PowerPoint / Google Slides を開く
4. ボタンを押してスライドが動くことを確認

---

## ボタン機能

| ボタン | キー入力 | 対応ソフト |
|--------|---------|-----------|
| 次スライド（GPIO4） | → | Keynote / PowerPoint / Google Slides |
| 前スライド（GPIO5） | ← | 同上 |

---

## トラブルシューティング

**ボタンを押しても反応しない**
- 受信機のLEDが点灯しているか確認（USB接続OK？）
- 両モジュールのチャンネル設定が一致しているか確認（configure_loraを再実行）
- AUXピンの配線を確認

**スライドが2枚飛ぶ**
- DEBOUNCE_MS の値を大きくする（transmitter.ino の200を300に）

**届く距離が短い**
- 障害物（コンクリート壁など）があると減衰する
- アンテナを垂直に立てる
- 見通し距離で500m、障害物ありで50〜100m程度

---

## ライセンス

自由に改変・使用可。
