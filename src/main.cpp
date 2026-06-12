#include <iostream>
#include <string_view>

namespace failures {
void TriggerAsan();
void TriggerUbsan();
void TriggerTsan();
}

int main(int argc, char** argv) {
  if (argc > 1) {
    const std::string_view arg = argv[1];
    if (arg == "--asan") {
      failures::TriggerAsan();
      return 0;
    }
    if (arg == "--ubsan") {
      failures::TriggerUbsan();
      return 0;
    }
    if (arg == "--tsan") {
      failures::TriggerTsan();
      return 0;
    }
  }

  std::cout << "wasm sanitizer target\n";
  return 0;
}
