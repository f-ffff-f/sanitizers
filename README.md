# WASM C++ sanitizer build

이 프로젝트는 실제 C++ 코드를 WebAssembly로 빌드하기 전에 sanitizer 빌드로 한 번 검증하는 최소 구성입니다.

- native ThreadSanitizer 빌드
- native AddressSanitizer + UndefinedBehaviorSanitizer 빌드
- Clang thread-safety annotations 경고
- Emscripten WebAssembly 빌드

`sanitizer_probe.*` 같은 별도 감지 모듈은 없습니다. 실제 검출은 `-fsanitize=...` 플래그가 붙은 실행 파일을 돌릴 때 sanitizer 런타임이 담당합니다.

## 구성

- `src/main.cpp`: 실제 애플리케이션 진입점
- `src/failures.cpp`: sanitizer가 잡도록 일부러 만든 실패 경로
- `include/mutex.h`: Clang thread-safety annotations를 쓰기 위한 선택 헤더
- `scripts/verify_sanitizers.sh`: native 기본 빌드, ASan/UBSan 빌드, TSan 빌드 검증
- `scripts/build_wasm.sh`: Emscripten wasm 빌드

## Native sanitizer 검증

```bash
./scripts/verify_sanitizers.sh
```

이 스크립트는 아래 순서로 빌드하고 실행합니다.

1. 기본 native 빌드
2. `-fsanitize=address,undefined` native 빌드
3. `-fsanitize=thread` native 빌드

기본 실행은 성공해야 하고, 실패 경로 실행은 sanitizer가 잡아서 실패해야 정상입니다.

실패 경로를 직접 보고 싶으면 빌드된 실행 파일에 `--asan`, `--ubsan`, `--tsan` 중 하나를 넘기면 됩니다.

## WASM 빌드

Emscripten이 설치되어 있다면, 가장 간단한 방법은 스크립트를 바로 실행하는 것입니다.

```bash
./scripts/build_wasm.sh
```

이렇게 빌드하면 `build-wasm/wasm_app.js` 와 `build-wasm/wasm_app.wasm` 이 생성됩니다.

`cmake`와 Emscripten용 CMake 통합이 모두 설치되어 있다면, CMake 경유 빌드로도 확장할 수 있습니다.

## 참고

- `ThreadSanitizer`는 native 검증용으로 사용합니다.
- wasm 산출물은 별도 빌드 결과물이므로 native TSan 빌드에 의해 오염되지 않습니다.
- wasm에서 sanitizer를 쓰려면 Emscripten에서 지원하는 `ASan`/`UBSan` 빌드를 별도 타깃으로 추가하는 방식이 적합합니다.
- Clang thread-safety annotations는 `mutex.h`를 include해서 프로젝트 코드에 직접 붙일 때 의미가 있습니다.
- wasm 빌드 스크립트는 Emscripten 캐시를 `build-wasm/emscripten-cache` 아래에 저장합니다.
