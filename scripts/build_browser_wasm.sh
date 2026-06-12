#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build-wasm"
export EM_CACHE="${BUILD_DIR}/emscripten-cache"

mkdir -p "${BUILD_DIR}"
mkdir -p "${EM_CACHE}"

em++ -std=c++17 \
  -Wall -Wextra -Wpedantic \
  -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined \
  -pthread \
  "${ROOT_DIR}/src/wasm_browser_errors.cpp" \
  -o "${BUILD_DIR}/browser_errors.js" \
  -sMODULARIZE=1 \
  -sEXPORT_NAME=WasmBrowserErrorsModule \
  -sALLOW_MEMORY_GROWTH=1 \
  -sPTHREAD_POOL_SIZE=2 \
  -sEXPORTED_RUNTIME_METHODS='["ccall"]' \
  -sEXPORTED_FUNCTIONS='["_trigger_address_error","_trigger_undefined_error","_trigger_thread_error"]'

echo "Browser WASM build complete: ${BUILD_DIR}/browser_errors.js"

