#pragma once
#include "hulk/kernel/kernel.hpp"
namespace hulk::kernel {
struct CriticalSectionHost {
    Mutex m;
    CondVar cv;
    uint32_t owner = 0;
    int recursion = 0;
};
}  // namespace hulk::kernel
