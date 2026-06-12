#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

clang++ -std=c++17 \
  -Wall -Wextra -Wpedantic -Wthread-safety \
  -I"${ROOT_DIR}" \
  -fsyntax-only \
  "${ROOT_DIR}/src/clang_thread_annotations_example.cpp"

