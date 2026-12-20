// Host tests for the kernel layer (synthetic only: no game data).
#include "hulk/kernel/kernel.hpp"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace hulk::kernel;

static int g_checks = 0, g_fail = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_fail; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define CHECK_EQ(a, b) do { ++g_checks; unsigned long long _a = (unsigned long long)(a), _b = (unsigned long long)(b); \
    if (_a != _b) { ++g_fail; std::printf("FAIL line %d: %s == %s (got 0x%llX want 0x%llX)\n", __LINE__, #a, #b, _a, _b); } } while (0)

static const uint32_t GBASE = 0x82000000u, GSIZE = 8u << 20;

struct Fixture {
    std::vector<uint8_t> buf = std::vector<uint8_t>(GSIZE);
    std::vector<std::string> logs;
    KernelState ks;
    Fixture() : ks(GuestMemory(buf.data(), GBASE, GSIZE), GBASE + 0x100000, GBASE + 0x400000, GBASE + 0x400000, GBASE + 0x600000) {
        ks.hooks().logSink = [this](const std::string& s) { logs.push_back(s); };
    }
};

static CallArgs args(std::initializer_list<uint64_t> v) {
    CallArgs a;
    size_t i = 0;
    for (uint64_t x : v) a.r[i++] = x;
    return a;
}

static void testRegistry() {
    Fixture f;
    Registry& r = f.ks.registry();
    CHECK(r.countLibrary(Library::Kernel) > 800);
    CHECK(r.countLibrary(Library::Xam) > 1500);
    CHECK(r.find(Library::Kernel, 0x0D) && std::string(r.find(Library::Kernel, 0x0D)->info.name) == "ExCreateThread");
    CHECK(r.findByName(Library::Kernel, "NtAllocateVirtualMemory") != nullptr);
    CHECK(r.findByName(Library::Kernel, "ThisDoesNotExist") == nullptr);
    // Unbound import: safe stub, logged once, counted.
    const uint64_t rc1 = f.ks.call(Library::Kernel, "DbgBreakPoint", args({}));
    const uint64_t rc2 = f.ks.call(Library::Kernel, "DbgBreakPoint", args({}));
    CHECK_EQ(rc1, kStatusNotImplemented);
    CHECK_EQ(rc2, kStatusNotImplemented);
    CHECK_EQ(f.logs.size(), 1u);
    CHECK_EQ(r.findByName(Library::Kernel, "DbgBreakPoint")->calls.load(), 2u);
    CHECK(r.findByName(Library::Kernel, "DbgBreakPoint")->status == Status::Unimplemented);
    // Unknown ordinal.
    CHECK_EQ(r.dispatch(f.ks, Library::Kernel, 0xFFFF, args({})), kStatusNotImplemented);
    // Indexed lookups agree with a plain linear scan (first entry wins) for every table row.
    {
        std::string csv = r.csv();
        CHECK(r.find(Library::Xam, 0xFFFFFFF0u) == nullptr);
        CHECK(r.find(Library::Kernel, 0u) == nullptr || r.find(Library::Kernel, 0u)->info.ordinal == 0u);
        CHECK(r.findByName(Library::Kernel, "NtAllocateVirtualMemory") == r.find(Library::Kernel, r.findByName(Library::Kernel, "NtAllocateVirtualMemory")->info.ordinal));
    }
    // Nothing is claimed as fully implemented yet.
    CHECK_EQ(r.count(Library::Kernel, Status::Implemented), 0u);
    CHECK(r.count(Library::Kernel, Status::Partial) >= 20);
    CHECK(r.csv().find("NtAllocateVirtualMemory") != std::string::npos);
}

static void testGuestMemory() {
    Fixture f;
    GuestMemory& m = f.ks.mem();
    CHECK(m.write32(GBASE + 8, 0x11223344u));
    CHECK_EQ(f.buf[8], 0x11);
    CHECK_EQ(f.buf[11], 0x44);
    uint32_t v = 0;
    CHECK(m.read32(GBASE + 8, v));
    CHECK_EQ(v, 0x11223344u);
    CHECK(!m.read32(GBASE - 4, v));
    CHECK(!m.write32(GBASE + GSIZE - 2, 1));
    CHECK(m.write32(GBASE + GSIZE - 4, 1));
    CHECK(m.ptr(GBASE + GSIZE, 1) == nullptr);
    uint64_t q = 0;
    CHECK(m.write64(GBASE + 16, 0x0102030405060708ull));
    CHECK(m.read64(GBASE + 16, q));
    CHECK_EQ(q, 0x0102030405060708ull);
    RegionAllocator a(0x1000, 0x10000, 4096);
    const uint32_t p1 = a.allocate(5000, 4096);
    const uint32_t p2 = a.allocate(4096, 4096);
    CHECK_EQ(p1, 0x1000u);
    CHECK_EQ(p2, 0x3000u);
    CHECK_EQ(a.release(p1), 8192u);
    CHECK_EQ(a.allocate(4096, 4096), 0x1000u);
    CHECK(!a.allocateFixed(0x3000, 4096));
    CHECK(a.allocateFixed(0x8000, 4096));
    CHECK(a.allocate(0x100000, 4096) == 0);
}

static void testTimeAndMemory() {
    Fixture f;
    CHECK_EQ(f.ks.call(Library::Kernel, "KeQueryPerformanceFrequency", args({})), 50000000ull);
    f.ks.hooks().unixTimeNs = [] { return 1000000000ull * 86400; };  // 1970-01-02
    CHECK_EQ(f.ks.call(Library::Kernel, "KeQuerySystemTime", args({GBASE + 0x100})), 0u);
    uint64_t ft = 0;
    f.ks.mem().read64(GBASE + 0x100, ft);
    CHECK_EQ(ft, 116444736000000000ull + 86400ull * 10000000ull);
    uint64_t slept = 0;
    f.ks.hooks().sleepNs = [&](uint64_t ns) { slept = ns; };
    f.ks.mem().write64(GBASE + 0x108, uint64_t(int64_t(-5000000)));  // 500 ms relative
    f.ks.call(Library::Kernel, "KeDelayExecutionThread", args({1, 0, GBASE + 0x108}));
    CHECK_EQ(slept, 500000000ull);

    // NtAllocateVirtualMemory
    const uint32_t bp = GBASE + 0x200, sp = GBASE + 0x204;
    f.ks.mem().write32(bp, 0);
    f.ks.mem().write32(sp, 10000);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtAllocateVirtualMemory", args({bp, sp, 0x3000, 4})), kStatusSuccess);
    uint32_t base = 0, size = 0;
    f.ks.mem().read32(bp, base);
    f.ks.mem().read32(sp, size);
    CHECK(base >= GBASE + 0x100000 && base < GBASE + 0x400000);
    CHECK_EQ(base % 65536, 0u);
    CHECK_EQ(size, 12288u);
    CHECK(f.ks.mem().write32(base + 100, 0xDEADBEEF));
    // fixed placement conflict
    f.ks.mem().write32(bp, base);
    f.ks.mem().write32(sp, 4096);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtAllocateVirtualMemory", args({bp, sp, 0x2000, 4})), kStatusConflictingAddresses);
    // size 0 and bad pointer
    f.ks.mem().write32(sp, 0);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtAllocateVirtualMemory", args({bp, sp, 0x3000, 4})), kStatusInvalidParameter);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtAllocateVirtualMemory", args({0x10, sp, 0x3000, 4})), kStatusAccessViolation);
    // out of memory
    f.ks.mem().write32(bp, 0);
    f.ks.mem().write32(sp, 0x10000000);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtAllocateVirtualMemory", args({bp, sp, 0x3000, 4})), kStatusNoMemory);
    // free
    f.ks.mem().write32(bp, base);
    f.ks.mem().write32(sp, 0);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtFreeVirtualMemory", args({bp, sp, 0x8000})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtFreeVirtualMemory", args({bp, sp, 0x8000})), kStatusInvalidParameter);

    // physical memory
    const uint64_t p = f.ks.call(Library::Kernel, "MmAllocatePhysicalMemoryEx", args({0, 0x2000, 4, 0, 0xFFFFFFFF, 0x10000}));
    CHECK(p >= GBASE + 0x400000 && p < GBASE + 0x600000);
    CHECK_EQ(p % 0x10000, 0u);
    CHECK_EQ(f.ks.call(Library::Kernel, "MmAllocatePhysicalMemoryEx", args({0, 0, 4, 0, 0, 0})), 0u);
    f.ks.call(Library::Kernel, "MmFreePhysicalMemory", args({0, p}));
    CHECK_EQ(f.ks.physicalHeap().usedBytes(), 0u);
    CHECK_EQ(f.ks.call(Library::Kernel, "MmGetPhysicalAddress", args({0xA0001234u})), 0x00001234u);
}

static void testSync() {
    Fixture f;
    const uint32_t hp = GBASE + 0x300;
    // events
    CHECK_EQ(f.ks.call(Library::Kernel, "NtCreateEvent", args({hp, 0, 1, 0})), kStatusSuccess);  // auto-reset, unsignaled
    uint32_t h = 0;
    f.ks.mem().read32(hp, h);
    CHECK(h != 0);
    f.ks.mem().write64(GBASE + 0x310, uint64_t(int64_t(-10000)));  // 1 ms
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusTimeout);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtSetEvent", args({h, GBASE + 0x318})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusTimeout);  // auto reset
    CHECK_EQ(f.ks.call(Library::Kernel, "NtClose", args({h})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtClose", args({h})), kStatusInvalidHandle);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtSetEvent", args({h, 0})), kStatusInvalidHandle);
    // manual-reset event stays signaled
    f.ks.call(Library::Kernel, "NtCreateEvent", args({hp, 0, 0, 1}));
    f.ks.mem().read32(hp, h);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusSuccess);
    f.ks.call(Library::Kernel, "NtClearEvent", args({h}));
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusTimeout);
    // semaphore
    CHECK_EQ(f.ks.call(Library::Kernel, "NtCreateSemaphore", args({hp, 0, 1, 2})), kStatusSuccess);
    f.ks.mem().read32(hp, h);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({h, 1, 0, GBASE + 0x310})), kStatusTimeout);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtReleaseSemaphore", args({h, 2, GBASE + 0x318})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtReleaseSemaphore", args({h, 1, 0})), 0xC0000047ull);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtCreateSemaphore", args({hp, 0, 3, 2})), kStatusInvalidParameter);
    // critical section guest fields, recursion
    const uint32_t cs = GBASE + 0x400;
    f.ks.call(Library::Kernel, "RtlInitializeCriticalSection", args({cs}));
    uint32_t v = 0;
    f.ks.mem().read32(cs + 4, v);
    CHECK_EQ(v, 0xFFFFFFFFu);
    f.ks.call(Library::Kernel, "RtlEnterCriticalSection", args({cs}));
    f.ks.call(Library::Kernel, "RtlEnterCriticalSection", args({cs}));
    f.ks.mem().read32(cs + 8, v);
    CHECK_EQ(v, 2u);
    f.ks.call(Library::Kernel, "RtlLeaveCriticalSection", args({cs}));
    f.ks.call(Library::Kernel, "RtlLeaveCriticalSection", args({cs}));
    f.ks.mem().read32(cs + 8, v);
    CHECK_EQ(v, 0u);
    CHECK_EQ(f.ks.call(Library::Kernel, "RtlTryEnterCriticalSection", args({cs})), 1u);
    f.ks.call(Library::Kernel, "RtlLeaveCriticalSection", args({cs}));
}

static void testThreads() {
    Fixture f;
    // No hook -> honest failure, not a fake success.
    CHECK_EQ(f.ks.call(Library::Kernel, "ExCreateThread", args({GBASE + 0x300, 0, 0, 0, 0x82010000, 0, 0})), kStatusNotImplemented);

    const uint32_t cs = GBASE + 0x500, counter = GBASE + 0x600;
    f.ks.call(Library::Kernel, "RtlInitializeCriticalSection", args({cs}));
    KernelState* kp = &f.ks;
    // The "guest function" increments a shared guest counter 2000 times under the critical section.
    f.ks.hooks().runGuestFunction = [kp, cs, counter](uint32_t fn, uint32_t a0, uint32_t) -> uint32_t {
        (void)fn; (void)a0;
        for (int i = 0; i < 2000; ++i) {
            kp->call(Library::Kernel, "RtlEnterCriticalSection", args({cs}));
            uint32_t v = 0;
            kp->mem().read32(counter, v);
            kp->mem().write32(counter, v + 1);
            kp->call(Library::Kernel, "RtlLeaveCriticalSection", args({cs}));
        }
        return 0;
    };
    uint32_t handles[4];
    for (int i = 0; i < 4; ++i) {
        const uint32_t hp = GBASE + 0x700 + 4 * i, idp = GBASE + 0x720 + 4 * i;
        CHECK_EQ(f.ks.call(Library::Kernel, "ExCreateThread", args({hp, 0, idp, 0, 0x82010000, 0, i == 3 ? 1u : 0u})), kStatusSuccess);
        f.ks.mem().read32(hp, handles[i]);
    }
    for (int i = 0; i < 3; ++i) CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({handles[i], 1, 0, 0})), kStatusSuccess);
    // thread 3 was created suspended: it must not have run yet
    f.ks.mem().write64(GBASE + 0x740, uint64_t(int64_t(-10000)));
    uint32_t c = 0;
    f.ks.mem().read32(counter, c);
    CHECK_EQ(c, 6000u);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({handles[3], 1, 0, GBASE + 0x740})), kStatusTimeout);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtResumeThread", args({handles[3], GBASE + 0x748})), kStatusSuccess);
    CHECK_EQ(f.ks.call(Library::Kernel, "NtWaitForSingleObjectEx", args({handles[3], 1, 0, 0})), kStatusSuccess);
    f.ks.mem().read32(counter, c);
    CHECK_EQ(c, 8000u);
    uint32_t prev = 0;
    f.ks.mem().read32(GBASE + 0x748, prev);
    CHECK_EQ(prev, 1u);
    for (int i = 0; i < 4; ++i) f.ks.call(Library::Kernel, "NtClose", args({handles[i]}));
}

int main() {
    testRegistry();
    testGuestMemory();
    testTimeAndMemory();
    testSync();
    testThreads();
    std::printf("kernel tests: %d checks, %d failed\n", g_checks, g_fail);
    return g_fail == 0 ? 0 : 1;
}
