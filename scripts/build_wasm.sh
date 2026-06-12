#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build-wasm"
export EM_CACHE="${BUILD_DIR}/emscripten-cache"
SOURCES=("${ROOT_DIR}"/src/*.cpp)

mkdir -p "${BUILD_DIR}"
mkdir -p "${EM_CACHE}"

em++ -std=c++17 \
  -Wall -Wextra -Wpedantic \
  -I"${ROOT_DIR}" \
  "${SOURCES[@]}" \
  -o "${BUILD_DIR}/wasm_app.js" \
  -sMODULARIZE=1 \
  -sEXPORT_NAME=WasmAppModule \
  -sALLOW_MEMORY_GROWTH=1

echo "WASM build complete: ${BUILD_DIR}/wasm_app.js"
