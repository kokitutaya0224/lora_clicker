#!/usr/bin/env bash
# LoRa初期設定スケッチをESP32（送信機）に書き込んで実行する
# 書き込み後、シリアルモニタに"Done"と出れば設定完了
set -e
cd "$(dirname "$0")"

FQBN="esp32:esp32:esp32"
BOARD_URL="https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json"

if ! command -v arduino-cli >/dev/null 2>&1; then
  echo "arduino-cli が見つかりません。"
  read -rp "Homebrewでインストールしますか？ [Y/n]: " ans
  if [ -z "$ans" ] || [ "$ans" = "Y" ] || [ "$ans" = "y" ]; then
    brew install arduino-cli
  else
    echo "https://arduino.github.io/arduino-cli/latest/installation/ を参照して手動インストールしてください"
    exit 1
  fi
fi

echo "→ ESP32ボードコアを確認/インストール中..."
arduino-cli core install esp32:esp32 --additional-urls "$BOARD_URL"

PORT=$(arduino-cli board list | grep -i "esp32\|usbserial\|usbmodem\|SLAB" | head -1 | awk '{print $1}')
if [ -z "$PORT" ]; then
  echo "エラー: ESP32が見つかりません。USB接続を確認してください。"
  echo "接続中のポート一覧:"
  arduino-cli board list
  exit 1
fi

echo "→ ポート ${PORT} に書き込み中..."
arduino-cli compile --fqbn "$FQBN" . --upload -p "$PORT"

echo ""
echo "→ シリアルモニタを開きます（Ctrl+Cで終了）。'Done'と表示されれば設定完了。"
arduino-cli monitor -p "$PORT" -c baudrate=115200
