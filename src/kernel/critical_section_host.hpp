#pragma once
#include "hulk/kernel/kernel.hpp"
namespace hulk::kernel {
struct CriticalSectionHost {
    std::mutex m;
    std::condition_variable cv;
    uint32_t owner = 0;
    int recursion = 0;
};
}  // namespace hulk::kernel
