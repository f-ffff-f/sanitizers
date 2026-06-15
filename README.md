# WASM C++ sanitizer build

이 프로젝트는 하나의 공통 실패 모듈을 browser WASM과 native sanitizer 검증에서 함께 사용합니다.

## 구성

- `src/sanitizer_failures.cpp`: ASan, UBSan, TSan 실패 경로를 모두 담은 공통 모듈
- `src/sanitizer_failures.h`: 공통 실패 모듈의 선언
- `src/export_functions.cpp`: 브라우저에서 호출할 Emscripten export
- `src/main.cpp`: native sanitizer 검증용 CLI 진입점
- `build`: ASan/UBSan 검증, browser WASM 빌드, native TSan 검증을 한 번에 실행
- `browser.html`: browser WASM 실패 경로를 버튼으로 호출하는 HTML harness
- `scripts/serve_browser_wasm.py`: pthread wasm 실행에 필요한 COOP/COEP 헤더를 붙이는 로컬 서버

## Build

```bash
./build
```

이 스크립트는 아래 순서로 실행됩니다.

1. `build-native/native_asan_ubsan`을 빌드하고 `--asan`, `--uaf`, `--ubsan` 경로가 sanitizer에 잡히는지 확인합니다.
2. `build-wasm/browser_errors.js`와 `build-wasm/browser_errors.wasm`을 ASan/UBSan이 켜진 browser WASM으로 빌드합니다.
3. `build-native/native_tsan`을 빌드하고 `--tsan`, `--crash` 경로가 ThreadSanitizer에 잡히는지 확인합니다.

ASan, UBSan, TSan 경로는 모두 `sanitizer_failures` 공통 모듈에서 시작하므로 native 검증과 browser WASM export가 같은 코드를 사용합니다.

`Random runtime crash` 버튼은 브라우저에서는 비결정적 런타임 오염 실험으로 쓰이고, native 검증에서는 `--crash` 경로로 ThreadSanitizer 리포트까지 확인합니다.

## Browser

pthread를 쓰는 wasm은 `SharedArrayBuffer`가 필요합니다. `file://`로 직접 열지 말고 아래 서버를 사용합니다.

```bash
python3 scripts/serve_browser_wasm.py
```

그 다음 `http://127.0.0.1:8000/browser.html`을 엽니다.

## Notes

- `ThreadSanitizer`는 native 검증에서 실행합니다.
- browser WASM 빌드는 Emscripten이 지원하는 ASan/UBSan을 사용합니다.
- build output은 native와 wasm을 분리해서 `build-native/`, `build-wasm/` 아래에 생성합니다.
