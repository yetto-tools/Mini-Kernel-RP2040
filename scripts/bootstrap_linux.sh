#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SDK_DIR="${PICO_SDK_PATH:-$ROOT/.deps/pico-sdk}"

command -v git >/dev/null || { echo "Falta git"; exit 1; }
command -v cmake >/dev/null || { echo "Falta cmake"; exit 1; }
command -v arm-none-eabi-gcc >/dev/null || {
  echo "Falta arm-none-eabi-gcc";
  exit 1;
}

if [ ! -d "$SDK_DIR" ]; then
  mkdir -p "$(dirname "$SDK_DIR")"
  git clone --depth 1 https://github.com/raspberrypi/pico-sdk.git "$SDK_DIR"
  git -C "$SDK_DIR" submodule update --init --recursive
fi

export PICO_SDK_PATH="$SDK_DIR"
echo "PICO_SDK_PATH=$PICO_SDK_PATH"
echo "Entorno preparado."
