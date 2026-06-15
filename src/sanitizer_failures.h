#ifndef SANITIZER_FAILURES_H_
#define SANITIZER_FAILURES_H_

namespace sanitizer_failures {

void TriggerAddressError();
void TriggerUseAfterFree();
void TriggerUndefinedBehavior();
int TriggerThreadRace();
void TriggerRuntimeCrash();

}  // namespace sanitizer_failures

#endif  // SANITIZER_FAILURES_H_
