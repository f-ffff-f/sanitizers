#include <emscripten/emscripten.h>

#include "sanitizer_failures.h"

extern "C" {

EMSCRIPTEN_KEEPALIVE void trigger_address_error() {
  sanitizer_failures::TriggerAddressError();
}

EMSCRIPTEN_KEEPALIVE void trigger_use_after_free_error() {
  sanitizer_failures::TriggerUseAfterFree();
}

EMSCRIPTEN_KEEPALIVE void trigger_undefined_error() {
  sanitizer_failures::TriggerUndefinedBehavior();
}

EMSCRIPTEN_KEEPALIVE void trigger_split_thread_error() {
  volatile int observed = sanitizer_failures::TriggerThreadRace();
  (void)observed;
}

EMSCRIPTEN_KEEPALIVE void trigger_runtime_crash() {
  sanitizer_failures::TriggerRuntimeCrash();
}

}
