#include "sanitizer_failures.h"

#include <climits>
#include <cstdint>
#include <thread>

namespace sanitizer_failures
{
  namespace
  {
    struct SharedState
    {
      std::uint64_t stamp;
      int payload[64];
    };

    int shared_counter = 0;
    SharedState *shared_state = nullptr;

    void RaceWorkerLeft()
    {
      for (int i = 0; i < 1000000; ++i)
      {
        ++shared_counter;
      }
    }

    void RaceWorkerRight()
    {
      for (int i = 0; i < 1000000; ++i)
      {
        --shared_counter;
      }
    }

    void StateReallocator()
    {
      for (std::uint64_t i = 0; i < 200000; ++i)
      {
        SharedState *current = shared_state;

        if ((i % 3) == 0)
        {
          delete current;
          shared_state = new SharedState{};
          shared_state->stamp = i;
        }
        else if (current != nullptr)
        {
          current->stamp = i;
        }
      }
    }

    void StateWriter()
    {
      for (int i = 0; i < 200000; ++i)
      {
        SharedState *current = shared_state;
        if (current == nullptr)
        {
          continue;
        }

        current->payload[i % 64] ^= i;
        current->stamp += static_cast<std::uint64_t>(i);
      }
    }

    void StateReader()
    {
      volatile std::uint64_t observed = 0;
      for (int i = 0; i < 200000; ++i)
      {
        SharedState *current = shared_state;
        if (current == nullptr)
        {
          continue;
        }

        observed ^= current->stamp;
        observed ^= static_cast<std::uint64_t>(current->payload[(i * 7) % 64]);
      }
      (void)observed;
    }

  } // namespace

  void TriggerAddressError()
  {
    int *values = new int[1];
    values[0] = 7;
    values[1] = 42;
    delete[] values;
  }

  void TriggerUseAfterFree()
  {
    int *value = new int(7);
    delete value;
    *value = 42;
  }

  void TriggerUndefinedBehavior()
  {
    volatile int min_value = INT_MIN;
    volatile int minus_one = -1;
    volatile int result = min_value / minus_one;
    (void)result;
  }

  int TriggerThreadRace()
  {
    shared_counter = 0;

    std::thread left(RaceWorkerLeft);
    std::thread right(RaceWorkerRight);

    left.join();
    right.join();

    return shared_counter;
  }

  void TriggerRuntimeCrash()
  {
    shared_state = new SharedState{};

    std::thread reallocator(StateReallocator);
    std::thread writer(StateWriter);
    std::thread reader(StateReader);

    reallocator.join();
    writer.join();
    reader.join();

    delete shared_state;
    shared_state = nullptr;
  }

} // namespace sanitizer_failures
