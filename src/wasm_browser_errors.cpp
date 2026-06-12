#include <climits>
#include <cstdlib>
#include <thread>

#include <emscripten/emscripten.h>

namespace {

int shared_counter = 0;

void RaceWorker() {
  for (int i = 0; i < 1000000; ++i) {
    ++shared_counter;
  }
}

}  // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE void trigger_address_error() {
  int* values = new int[1];
  values[0] = 7;
  values[1] = 42;
  delete[] values;
}

EMSCRIPTEN_KEEPALIVE void trigger_undefined_error() {
  volatile int min_value = INT_MIN;
  volatile int minus_one = -1;
  volatile int result = min_value / minus_one;
  (void)result;
}

EMSCRIPTEN_KEEPALIVE void trigger_thread_error() {
  shared_counter = 0;
  std::thread left(RaceWorker);
  std::thread right(RaceWorker);
  left.join();
  right.join();
  volatile int observed = shared_counter;
  (void)observed;

  // Emscripten does not provide a practical browser TSan flow here, so this
  // path performs the shared-state race and then traps the wasm module.
  std::abort();
}

}
