#!/usr/bin/env bash
# receiver_primary.ino を Arduino Pro Micro 3.3V/8MHz に書き込む
# （事前に configure_lora/configure_lora_promicro/flash.sh を実行してLoRa初期設定を済ませておくこと）
#
# ⚠️ 必ず3.3V/8MHz版のPro Microを使うこと（5V版だとE220が壊れる）
set -e
cd "$(dirname "$0")"

FQBN="SparkFun:avr:promicro:cpu=8MHzatmega32U4"
BOARD_URL="https://raw.githubusercontent.com/sparkfun/Arduino_Boards/master/IDE_Board_Manager/package_sparkfun_index.json"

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

echo "→ SparkFun Pro Microボードコアを確認/インストール中..."
arduino-cli core install SparkFun:avr --additional-urls "$BOARD_URL"
arduino-cli lib install Keyboard

PORT=$(arduino-cli board list | grep -i "usbserial\|usbmodem\|leonardo\|micro" | head -1 | awk '{print $1}')
if [ -z "$PORT" ]; then
  echo "エラー: Pro Microが見つかりません。USB接続を確認してください。"
  echo "接続中のポート一覧:"
  arduino-cli board list
  exit 1
fi

echo "→ ポート ${PORT} に書き込み中..."
arduino-cli compile --fqbn "$FQBN" . --upload -p "$PORT"

echo ""
echo "書き込み完了。このボードはLoRa受信+1台目PCのUSB出力+セカンダリ基板への中継信号出力を兼ねます。"
