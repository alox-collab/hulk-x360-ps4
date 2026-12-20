// Kernel state shared by all import handlers: guest memory, heaps, handle table, clocks, log.
#pragma once
#include "hulk/kernel/guest_memory.hpp"
#include "hulk/kernel/registry.hpp"
#include "hulk/kernel/sync.hpp"
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace hulk::kernel {

// Waitable kernel object (event, semaphore, thread).
struct KObject {
    enum class Type { Event, Semaphore, Thread } type = Type::Event;
    Mutex m;
    CondVar cv;
    bool signaled = false;
    bool manualReset = false;  // events: notification (manual) vs synchronization (auto)
    int32_t count = 0, maximum = 0;  // semaphores
    uint32_t threadId = 0;
    bool startGate = true;  // threads created suspended wait until resumed
    Thread host;  // thread objects
};

struct CriticalSectionHost;  // defined in kernel_sync.cpp

class KernelState {
public:
    // Host hooks (replaceable so tests are deterministic and the PS4 build can use clock id 4).
    struct Hooks {
        std::function<uint64_t()> unixTimeNs;            // wall clock, ns since 1970
        std::function<void(uint64_t)> sleepNs;           // sleep
        std::function<void(const std::string&)> logSink; // log lines
        // Runs guest code on the CURRENT host thread: call guest function `fn` with two arguments (r3, r4).
        // Set by the embedding runtime (it owns the recompiled code and a PPCContext per thread).
        std::function<uint32_t(uint32_t fn, uint32_t arg0, uint32_t arg1)> runGuestFunction;
    };

    KernelState(GuestMemory mem, uint32_t virtualLo, uint32_t virtualHi, uint32_t physLo, uint32_t physHi);
    ~KernelState();

    GuestMemory& mem() { return mem_; }
    Registry& registry() { return registry_; }
    Hooks& hooks() { return hooks_; }
    RegionAllocator& virtualHeap() { return virt_; }
    RegionAllocator& physicalHeap() { return phys_; }

#if defined(__GNUC__) || defined(__clang__)
    void log(const char* fmt, ...) __attribute__((format(printf, 2, 3)));
#else
    void log(const char* fmt, ...);
#endif
    uint64_t call(Library lib, const char* name, const CallArgs& args);  // convenience for tests

    // Handle table (values look like 0xF8000004, 0xF8000008, ...).
    uint32_t addObject(std::shared_ptr<KObject> o);
    std::shared_ptr<KObject> getObject(uint32_t handle);
    bool closeObject(uint32_t handle);
    uint32_t nextThreadId() { return ++threadCounter_; }

    // Critical sections keyed by guest address.
    CriticalSectionHost* criticalSection(uint32_t guestAddr, bool create);

    // Join all host threads created by guest code (called by the destructor too).
    void joinAllThreads();

private:
    GuestMemory mem_;
    Registry registry_;
    Hooks hooks_;
    RegionAllocator virt_, phys_;
    Mutex objMutex_;
    std::unordered_map<uint32_t, std::shared_ptr<KObject>> objects_;
    std::vector<std::shared_ptr<KObject>> detached_;
    uint32_t nextHandle_ = 0xF8000004;
    std::atomic<uint32_t> threadCounter_{0};
    Mutex csMutex_;
    std::unordered_map<uint32_t, std::unique_ptr<CriticalSectionHost>> cs_;
    Mutex logMutex_;
};

// Binds every handler that exists. Returns how many imports now have a handler.
size_t installKernelHandlers(Registry& r);

}  // namespace hulk::kernel
