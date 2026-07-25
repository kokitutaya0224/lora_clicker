#!/usr/bin/env bash
# receiver_secondary.ino を Arduino Pro Micro 3.3V/8MHz に書き込む
# （このボードはLoRaモジュール不要。configure_loraの実行も不要）
#
# ⚠️ 必ず3.3V/8MHz版のPro Microを使うこと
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
echo "書き込み完了。プライマリ基板とD7/D8/GNDを配線してから対象PCに挿してください。"
