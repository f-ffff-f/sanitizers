#include "include/mutex.h"

class ExampleCounter {
 public:
  void SafeIncrement() {
    MutexLocker lock(&mu_);
    ++value_;
  }

  int SafeRead() const REQUIRES(mu_) {
    return value_;
  }

  int UnsafeRead() const {
    return value_;
  }

  void IncrementWithHeldLock() REQUIRES(mu_) {
    ++value_;
  }

  void UnsafeCallIntoLockedFunction() {
    IncrementWithHeldLock();
  }

 private:
  mutable Mutex mu_;
  int value_ GUARDED_BY(mu_) = 0;
};

void RunAnnotationExample() {
  ExampleCounter counter;
  counter.SafeIncrement();
  counter.UnsafeRead();
  counter.UnsafeCallIntoLockedFunction();
}

