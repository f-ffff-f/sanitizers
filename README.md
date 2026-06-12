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
- `src/clang_thread_annotations_example.cpp`: Clang thread-safety annotation 경고 예제
- `include/mutex.h`: Clang thread-safety annotations를 쓰기 위한 선택 헤더
- `scripts/verify_sanitizers.sh`: native 기본 빌드, ASan/UBSan 빌드, TSan 빌드 검증
- `scripts/build_wasm.sh`: Emscripten wasm 빌드
- `scripts/check_clang_annotations.sh`: annotation 경고 확인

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

## 브라우저 WASM 실패 테스트

브라우저에서 버튼으로 실패 경로를 실행하려면 아래 스크립트로 별도 wasm을 빌드합니다.

```bash
./scripts/build_browser_wasm.sh
```

이 빌드는 `build-wasm/browser_errors.js` 와 `build-wasm/browser_errors.wasm` 을 만들고, `browser.html` 에서 세 버튼으로 실행합니다.

- `Address error`: 잘못된 주소 접근으로 ASan이 잡는 경로
- `Undefined behavior`: 정의되지 않은 동작으로 UBSan이 잡는 경로
- `Thread shared-state error`: 두 스레드가 공유 상태에 동시에 접근한 뒤 wasm 모듈을 강제로 중단하는 경로

`Thread shared-state error`는 pthread를 사용하므로 브라우저에서 `SharedArrayBuffer`가 가능해야 합니다. `file://`로 직접 열지 말고, `Cross-Origin-Opener-Policy: same-origin` 과 `Cross-Origin-Embedder-Policy: require-corp` 헤더를 주는 로컬 서버로 열어야 합니다.

이 저장소에는 해당 헤더를 붙이는 간단한 서버도 있습니다.

```bash
python3 scripts/serve_browser_wasm.py
```

그 다음 `http://127.0.0.1:8000/browser.html` 을 엽니다.

## Clang annotation 예제

Clang thread-safety annotation 경고만 따로 보고 싶다면 아래 스크립트를 실행합니다.

```bash
./scripts/check_clang_annotations.sh
```

이 스크립트는 `src/clang_thread_annotations_example.cpp` 를 `-fsyntax-only` 와 `-Wthread-safety` 로 검사합니다. 예제 안에는 일부러 잘못된 락 접근이 들어 있어서, `GUARDED_BY` 데이터의 무잠금 접근과 `REQUIRES(mu_)` 함수의 잘못된 호출에 대한 경고가 나와야 정상입니다.

## 참고

- `ThreadSanitizer`는 native 검증용으로 사용합니다.
- wasm 산출물은 별도 빌드 결과물이므로 native TSan 빌드에 의해 오염되지 않습니다.
- wasm에서 sanitizer를 쓰려면 Emscripten에서 지원하는 `ASan`/`UBSan` 빌드를 별도 타깃으로 추가하는 방식이 적합합니다.
- Clang thread-safety annotations는 `mutex.h`를 include해서 프로젝트 코드에 직접 붙일 때 의미가 있습니다.
- wasm 빌드 스크립트는 Emscripten 캐시를 `build-wasm/emscripten-cache` 아래에 저장합니다.
