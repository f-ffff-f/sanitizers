#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build"
SOURCES=("${ROOT_DIR}"/src/*.cpp)

expect_failure() {
  local label="$1"
  shift

  set +e
  "$@" >/dev/null 2>&1
  local status=$?
  set -e

  if [[ ${status} -eq 0 ]]; then
    echo "${label} was expected to fail under sanitizer, but it exited successfully." >&2
    exit 1
  fi
}

mkdir -p "${BUILD_DIR}"

echo "[1/3] Native build"
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Wthread-safety -I"${ROOT_DIR}" \
  "${SOURCES[@]}" \
  -o "${BUILD_DIR}/native_app"

"${BUILD_DIR}/native_app"

echo "[2/3] ASan + UBSan build"
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Wthread-safety \
  -fsanitize=address,undefined -fno-sanitize-recover=undefined \
  -fno-omit-frame-pointer -I"${ROOT_DIR}" \
  "${SOURCES[@]}" \
  -o "${BUILD_DIR}/native_asan_ubsan"

expect_failure "ASan path" "${BUILD_DIR}/native_asan_ubsan" --asan
expect_failure "UBSan path" "${BUILD_DIR}/native_asan_ubsan" --ubsan

echo "[3/3] ThreadSanitizer build"
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Wthread-safety \
  -fsanitize=thread -fno-omit-frame-pointer -I"${ROOT_DIR}" \
  "${SOURCES[@]}" \
  -o "${BUILD_DIR}/native_tsan"

expect_failure "TSan path" "${BUILD_DIR}/native_tsan" --tsan

echo "All native sanitizer builds passed."
