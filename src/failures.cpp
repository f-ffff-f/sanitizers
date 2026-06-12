#include <climits>
#include <thread>

namespace failures {

void TriggerAsan() {
  int* values = new int[1];
  values[0] = 7;
  values[1] = 42;
  delete[] values;
}

void TriggerUbsan() {
  volatile int min_value = INT_MIN;
  volatile int minus_one = -1;
  volatile int result = min_value / minus_one;
  (void)result;
}

namespace {

class UnprotectedCounter {
 public:
  void Increment() {
    ++value_;
  }

  int value() const {
    return value_;
  }

 private:
  int value_ = 0;
};

}  // namespace

void TriggerTsan() {
  UnprotectedCounter counter;
  std::thread left([&counter]() {
    for (int i = 0; i < 100000; ++i) {
      counter.Increment();
    }
  });
  std::thread right([&counter]() {
    for (int i = 0; i < 100000; ++i) {
      counter.Increment();
    }
  });
  left.join();
  right.join();
  (void)counter.value();
}

}  // namespace failures
