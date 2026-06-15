#include <iostream>
#include <string_view>

#include "sanitizer_failures.h"

int main(int argc, char **argv)
{
  if (argc > 1)
  {
    const std::string_view arg = argv[1];
    if (arg == "--asan")
    {
      sanitizer_failures::TriggerAddressError();
      return 0;
    }
    if (arg == "--uaf")
    {
      sanitizer_failures::TriggerUseAfterFree();
      return 0;
    }
    if (arg == "--ubsan")
    {
      sanitizer_failures::TriggerUndefinedBehavior();
      return 0;
    }
    if (arg == "--tsan")
    {
      (void)sanitizer_failures::TriggerThreadRace();
      return 0;
    }
    if (arg == "--crash")
    {
      sanitizer_failures::TriggerRuntimeCrash();
      return 0;
    }
  }

  std::cout << "wasm sanitizer target\n";
  return 0;
}
