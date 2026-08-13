#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT/build-pico"

if [ -z "${PICO_SDK_PATH:-}" ]; then
  echo "PICO_SDK_PATH no está configurado."
  echo "Ejecuta: source scripts/bootstrap_linux.sh"
  exit 1
fi

cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja -DPICO_BOARD=pico
cmake --build "$BUILD_DIR" --parallel
echo "Compilación finalizada en: $BUILD_DIR"
