# Native Sanitizers + Browser WASM Harness

## Requirements

- Keep ASan, UBSan, and TSan failure paths in one shared C++ module.
- Use browser WASM as the runnable browser target.
- Use native builds for sanitizer validation, especially TSan.
- Provide one build script that runs sanitizer validation, builds browser WASM, then builds and runs native TSan.
- Keep native and WASM build outputs in separate directories.

## Shared Failure Module

Use `src/sanitizer_failures.cpp` as the single implementation module:

```cpp
namespace sanitizer_failures {
void TriggerAddressError();
void TriggerUseAfterFree();
void TriggerUndefinedBehavior();
int TriggerThreadRace();
void TriggerRuntimeCrash();
}
```

Implement:

- `TriggerAddressError`: invalid address access for ASan.
- `TriggerUseAfterFree`: use-after-free access for ASan.
- `TriggerUndefinedBehavior`: undefined behavior for UBSan.
- `TriggerThreadRace`: two worker threads mutating the same shared state without synchronization for TSan.
- `TriggerRuntimeCrash`: nondeterministic heap corruption experiment that may crash later in the browser runtime.

Both native CLI paths and browser WASM exports must call these same functions.

## Build Script

Use `build`.

It must:

1. Build `build-native/native_asan_ubsan` with `-fsanitize=address,undefined`.
2. Run `build-native/native_asan_ubsan --asan` and expect sanitizer failure.
3. Run `build-native/native_asan_ubsan --uaf` and expect sanitizer failure.
4. Run `build-native/native_asan_ubsan --ubsan` and expect sanitizer failure.
5. Build `build-wasm/browser_errors.js` with Emscripten ASan/UBSan and pthreads.
6. Build `build-native/native_tsan` with `-fsanitize=thread`.
7. Run `build-native/native_tsan --tsan` and expect sanitizer failure.
8. Run `build-native/native_tsan --crash` and expect sanitizer failure.

## Browser WASM Source

`src/export_functions.cpp` exports:

```cpp
extern "C" {
EMSCRIPTEN_KEEPALIVE void trigger_address_error();
EMSCRIPTEN_KEEPALIVE void trigger_use_after_free_error();
EMSCRIPTEN_KEEPALIVE void trigger_undefined_error();
EMSCRIPTEN_KEEPALIVE void trigger_split_thread_error();
EMSCRIPTEN_KEEPALIVE void trigger_runtime_crash();
}
```

Each export should be a thin wrapper around the shared `sanitizer_failures` module.

## Browser Server

Because pthread wasm needs `SharedArrayBuffer`, serve the HTML with:

```text
Cross-Origin-Opener-Policy: same-origin
Cross-Origin-Embedder-Policy: require-corp
```

`scripts/serve_browser_wasm.py` provides those headers.
