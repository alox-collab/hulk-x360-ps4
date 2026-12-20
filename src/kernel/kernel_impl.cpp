// First tranche of real kernel behaviour: time, virtual/physical memory, critical sections,
// events, semaphores, threads. Everything here is marked Partial with its known gaps.
#include "hulk/kernel/kernel.hpp"
#include "critical_section_host.hpp"
#include <cstring>

namespace hulk::kernel {

namespace {

constexpr uint32_t MEM_COMMIT = 0x1000, MEM_RESERVE = 0x2000, MEM_DECOMMIT = 0x4000, MEM_RELEASE = 0x8000;

uint32_t currentThreadId(KernelState& ks) {
#ifndef HULK_NO_THREADS
    static thread_local uint32_t id = 0;
#else
    static uint32_t id = 0;
#endif
    if (id == 0) id = ks.nextThreadId();
    return id;
}

// ---- time ----------------------------------------------------------------------------------
uint64_t KeQueryPerformanceFrequency(KernelState&, const CallArgs&) { return 50000000ull; }  // 50 MHz timebase

uint64_t KeQuerySystemTime(KernelState& ks, const CallArgs& a) {
    const uint64_t unix100ns = ks.hooks().unixTimeNs() / 100;
    const uint64_t filetime = unix100ns + 116444736000000000ull;  // 1601 -> 1970 in 100 ns
    ks.mem().write64(a.u32(0), filetime);
    return 0;
}

// timeout pointer -> nanoseconds; returns false for "infinite". Negative = relative, positive = absolute FILETIME.
bool readTimeoutNs(KernelState& ks, uint32_t ptr, uint64_t& ns) {
    if (ptr == 0) return false;
    uint64_t raw = 0;
    if (!ks.mem().read64(ptr, raw)) return false;
    const int64_t v = static_cast<int64_t>(raw);
    if (v < 0) { ns = uint64_t(-v) * 100ull; return true; }
    if (v == 0) { ns = 0; return true; }
    const uint64_t now100 = ks.hooks().unixTimeNs() / 100 + 116444736000000000ull;
    ns = uint64_t(v) > now100 ? (uint64_t(v) - now100) * 100ull : 0;
    return true;
}

uint64_t KeDelayExecutionThread(KernelState& ks, const CallArgs& a) {
    uint64_t ns = 0;
    if (readTimeoutNs(ks, a.u32(2), ns)) ks.hooks().sleepNs(ns);
    return kStatusSuccess;
}

// ---- virtual memory --------------------------------------------------------------------------
uint64_t NtAllocateVirtualMemory(KernelState& ks, const CallArgs& a) {
    const uint32_t basePtr = a.u32(0), sizePtr = a.u32(1), type = a.u32(2);
    uint32_t base = 0, size = 0;
    if (!ks.mem().read32(basePtr, base) || !ks.mem().read32(sizePtr, size)) return kStatusAccessViolation;
    if (size == 0 || !(type & (MEM_COMMIT | MEM_RESERVE))) return kStatusInvalidParameter;
    const uint32_t rounded = (size + 4095u) & ~4095u;
    if (rounded < size) return kStatusInvalidParameter;
    uint32_t result = 0;
    if (base != 0) {
        if (type & MEM_RESERVE) {
            if (!ks.virtualHeap().allocateFixed(base, rounded)) return kStatusConflictingAddresses;
            result = base;
        } else {
            if (!ks.virtualHeap().insideRegion(base & ~4095u, rounded)) return kStatusInvalidParameter;
            result = base & ~4095u;  // commit inside an existing reservation: already backed
            ks.mem().write32(basePtr, result);
            ks.mem().write32(sizePtr, rounded);
            return kStatusSuccess;
        }
    } else {
        result = ks.virtualHeap().allocate(rounded, 65536);
        if (!result) return kStatusNoMemory;
    }
    if (!ks.mem().zero(result, rounded)) { ks.virtualHeap().release(result); return kStatusNoMemory; }
    ks.mem().write32(basePtr, result);
    ks.mem().write32(sizePtr, rounded);
    return kStatusSuccess;
}

uint64_t NtFreeVirtualMemory(KernelState& ks, const CallArgs& a) {
    const uint32_t basePtr = a.u32(0), sizePtr = a.u32(1), type = a.u32(2);
    uint32_t base = 0, size = 0;
    if (!ks.mem().read32(basePtr, base) || !ks.mem().read32(sizePtr, size)) return kStatusAccessViolation;
    if (type & MEM_RELEASE) {
        const uint32_t released = ks.virtualHeap().release(base);
        if (!released) return kStatusInvalidParameter;
        ks.mem().write32(sizePtr, released);
        return kStatusSuccess;
    }
    if (type & MEM_DECOMMIT) {
        return ks.virtualHeap().insideRegion(base, size ? size : 1) ? kStatusSuccess : kStatusInvalidParameter;
    }
    return kStatusInvalidParameter;
}

// ---- physical memory -------------------------------------------------------------------------
uint64_t MmAllocatePhysicalMemoryEx(KernelState& ks, const CallArgs& a) {
    const uint32_t size = a.u32(1);
    uint32_t align = a.u32(5);
    if (align == 0) align = 4096;
    if (size == 0 || (align & (align - 1))) return 0;
    const uint32_t rounded = (size + 4095u) & ~4095u;
    const uint32_t addr = ks.physicalHeap().allocate(rounded, align);
    if (!addr) return 0;
    if (!ks.mem().zero(addr, rounded)) { ks.physicalHeap().release(addr); return 0; }
    return addr;
}
uint64_t MmFreePhysicalMemory(KernelState& ks, const CallArgs& a) {
    ks.physicalHeap().release(a.u32(1));
    return 0;
}
uint64_t MmGetPhysicalAddress(KernelState&, const CallArgs& a) { return a.u32(0) & 0x1FFFFFFFu; }

// ---- critical sections (guest RTL_CRITICAL_SECTION: +4 lock_count, +8 recursion, +12 owner) -----
uint64_t RtlInitializeCriticalSection(KernelState& ks, const CallArgs& a) {
    const uint32_t p = a.u32(0);
    if (!ks.mem().zero(p, 28)) return 0;
    ks.mem().write32(p + 4, 0xFFFFFFFFu);  // lock_count = -1
    CriticalSectionHost* cs = ks.criticalSection(p, true);
    LockGuard<Mutex> l(cs->m);
    cs->owner = 0;
    cs->recursion = 0;
    return 0;
}

uint64_t RtlEnterCriticalSection(KernelState& ks, const CallArgs& a) {
    const uint32_t p = a.u32(0);
    const uint32_t tid = currentThreadId(ks);
    CriticalSectionHost* cs = ks.criticalSection(p, true);
    UniqueLock<Mutex> l(cs->m);
    condWait(cs->cv, l, [&] { return cs->owner == 0 || cs->owner == tid; });
    cs->owner = tid;
    ++cs->recursion;
    ks.mem().write32(p + 4, uint32_t(cs->recursion - 1));
    ks.mem().write32(p + 8, uint32_t(cs->recursion));
    ks.mem().write32(p + 12, tid);
    return 0;
}

uint64_t RtlTryEnterCriticalSection(KernelState& ks, const CallArgs& a) {
    const uint32_t p = a.u32(0);
    const uint32_t tid = currentThreadId(ks);
    CriticalSectionHost* cs = ks.criticalSection(p, true);
    LockGuard<Mutex> l(cs->m);
    if (cs->owner != 0 && cs->owner != tid) return 0;
    cs->owner = tid;
    ++cs->recursion;
    ks.mem().write32(p + 4, uint32_t(cs->recursion - 1));
    ks.mem().write32(p + 8, uint32_t(cs->recursion));
    ks.mem().write32(p + 12, tid);
    return 1;
}

uint64_t RtlLeaveCriticalSection(KernelState& ks, const CallArgs& a) {
    const uint32_t p = a.u32(0);
    const uint32_t tid = currentThreadId(ks);
    CriticalSectionHost* cs = ks.criticalSection(p, false);
    if (!cs) return 0;
    {
        LockGuard<Mutex> l(cs->m);
        if (cs->owner != tid || cs->recursion == 0) {
            ks.log("RtlLeaveCriticalSection: section 0x%08X not owned by this thread", p);
            return 0;
        }
        --cs->recursion;
        if (cs->recursion == 0) cs->owner = 0;
        ks.mem().write32(p + 4, uint32_t(cs->recursion - 1));
        ks.mem().write32(p + 8, uint32_t(cs->recursion));
        ks.mem().write32(p + 12, cs->owner);
    }
    notifyOne(cs->cv);
    return 0;
}

// ---- events, semaphores, waits ---------------------------------------------------------------
uint64_t NtCreateEvent(KernelState& ks, const CallArgs& a) {
    auto o = std::make_shared<KObject>();
    o->type = KObject::Type::Event;
    o->manualReset = (a.u32(2) == 0);  // 0 = NotificationEvent (manual), 1 = SynchronizationEvent (auto)
    o->signaled = a.u32(3) != 0;
    const uint32_t h = ks.addObject(o);
    return ks.mem().write32(a.u32(0), h) ? kStatusSuccess : kStatusAccessViolation;
}

uint64_t setEventState(KernelState& ks, const CallArgs& a, bool state, uint32_t prevPtr) {
    auto o = ks.getObject(a.u32(0));
    if (!o || o->type != KObject::Type::Event) return kStatusInvalidHandle;
    bool prev;
    {
        LockGuard<Mutex> l(o->m);
        prev = o->signaled;
        o->signaled = state;
    }
    if (state) notifyAll(o->cv);
    if (prevPtr) ks.mem().write32(prevPtr, prev ? 1 : 0);
    return kStatusSuccess;
}
uint64_t NtSetEvent(KernelState& ks, const CallArgs& a) { return setEventState(ks, a, true, a.u32(1)); }
uint64_t NtClearEvent(KernelState& ks, const CallArgs& a) { return setEventState(ks, a, false, 0); }

uint64_t NtCreateSemaphore(KernelState& ks, const CallArgs& a) {
    const int32_t initial = int32_t(a.u32(2)), maximum = int32_t(a.u32(3));
    if (maximum <= 0 || initial < 0 || initial > maximum) return kStatusInvalidParameter;
    auto o = std::make_shared<KObject>();
    o->type = KObject::Type::Semaphore;
    o->count = initial;
    o->maximum = maximum;
    o->signaled = initial > 0;
    const uint32_t h = ks.addObject(o);
    return ks.mem().write32(a.u32(0), h) ? kStatusSuccess : kStatusAccessViolation;
}

uint64_t NtReleaseSemaphore(KernelState& ks, const CallArgs& a) {
    auto o = ks.getObject(a.u32(0));
    if (!o || o->type != KObject::Type::Semaphore) return kStatusInvalidHandle;
    const int32_t add = int32_t(a.u32(1));
    int32_t prev;
    {
        LockGuard<Mutex> l(o->m);
        prev = o->count;
        if (add <= 0 || prev + add > o->maximum) return 0xC0000047;  // STATUS_SEMAPHORE_LIMIT_EXCEEDED
        o->count += add;
        o->signaled = true;
    }
    notifyAll(o->cv);
    if (a.u32(2)) ks.mem().write32(a.u32(2), uint32_t(prev));
    return kStatusSuccess;
}

uint64_t NtWaitForSingleObjectEx(KernelState& ks, const CallArgs& a) {
    auto o = ks.getObject(a.u32(0));
    if (!o) return kStatusInvalidHandle;
    uint64_t ns = 0;
    const bool finite = readTimeoutNs(ks, a.u32(3), ns);
    UniqueLock<Mutex> l(o->m);
    auto ready = [&] { return o->signaled; };
    if (finite) {
        if (!condWaitFor(o->cv, l, ns, ready)) return kStatusTimeout;
    } else {
        condWait(o->cv, l, ready);
        if (!ready()) {
            ks.log("NtWaitForSingleObjectEx: infinite wait can never be satisfied without threads");
            return kStatusTimeout;
        }
    }
    if (o->type == KObject::Type::Event && !o->manualReset) o->signaled = false;
    if (o->type == KObject::Type::Semaphore) {
        --o->count;
        o->signaled = o->count > 0;
    }
    return kStatusSuccess;
}

uint64_t NtClose(KernelState& ks, const CallArgs& a) { return ks.closeObject(a.u32(0)) ? kStatusSuccess : kStatusInvalidHandle; }

// ---- threads ---------------------------------------------------------------------------------
// ExCreateThread(handle*, stack_size, thread_id*, xapi_thread_startup, start_address, start_context, flags)
uint64_t ExCreateThread(KernelState& ks, const CallArgs& a) {
    if (!kThreadsAvailable || !ks.hooks().runGuestFunction) return kStatusNotImplemented;  // no threads in this build, or no way to run guest code
    const uint32_t handlePtr = a.u32(0), threadIdPtr = a.u32(2), startup = a.u32(3), start = a.u32(4), ctx = a.u32(5),
                   flags = a.u32(6);
    if (start == 0) return kStatusInvalidParameter;
    auto o = std::make_shared<KObject>();
    o->type = KObject::Type::Thread;
    o->threadId = ks.nextThreadId();
    o->startGate = (flags & 1) == 0;  // bit 0 = create suspended
    KernelState* kp = &ks;
    KObject* raw = o.get();
    o->host = Thread([kp, raw, startup, start, ctx] {
        {
            UniqueLock<Mutex> l(raw->m);
            condWait(raw->cv, l, [&] { return raw->startGate; });
        }
        if (startup) kp->hooks().runGuestFunction(startup, start, ctx);
        else kp->hooks().runGuestFunction(start, ctx, 0);
        {
            LockGuard<Mutex> l(raw->m);
            raw->signaled = true;  // thread objects become signaled at exit
        }
        notifyAll(raw->cv);
    });
    const uint32_t h = ks.addObject(o);
    if (!ks.mem().write32(handlePtr, h)) return kStatusAccessViolation;
    if (threadIdPtr) ks.mem().write32(threadIdPtr, o->threadId);
    return kStatusSuccess;
}

uint64_t NtResumeThread(KernelState& ks, const CallArgs& a) {
    auto o = ks.getObject(a.u32(0));
    if (!o || o->type != KObject::Type::Thread) return kStatusInvalidHandle;
    bool wasSuspended;
    {
        LockGuard<Mutex> l(o->m);
        wasSuspended = !o->startGate;
        o->startGate = true;
    }
    notifyAll(o->cv);
    if (a.u32(1)) ks.mem().write32(a.u32(1), wasSuspended ? 1 : 0);
    return kStatusSuccess;
}

}  // namespace

size_t installKernelHandlers(Registry& r) {
    using S = Status;
    const Library K = Library::Kernel;
    r.bind(K, "KeQueryPerformanceFrequency", S::Partial, "uint64 KeQueryPerformanceFrequency()", "fixed 50 MHz", KeQueryPerformanceFrequency);
    r.bind(K, "KeQuerySystemTime", S::Partial, "void KeQuerySystemTime(uint64* out)", "uses host wall clock", KeQuerySystemTime);
    r.bind(K, "KeDelayExecutionThread", S::Partial, "NTSTATUS KeDelayExecutionThread(mode, alertable, int64* interval)", "alertable wakeups not supported", KeDelayExecutionThread);
    r.bind(K, "NtAllocateVirtualMemory", S::Partial, "NTSTATUS NtAllocateVirtualMemory(void** base, size_t* size, uint32 type, uint32 protect)", "protection and large-page flags ignored; commit is not separate from reserve", NtAllocateVirtualMemory);
    r.bind(K, "NtFreeVirtualMemory", S::Partial, "NTSTATUS NtFreeVirtualMemory(void** base, size_t* size, uint32 type)", "decommit only validates the range", NtFreeVirtualMemory);
    r.bind(K, "MmAllocatePhysicalMemoryEx", S::Partial, "void* MmAllocatePhysicalMemoryEx(type, size, protect, min, max, align)", "min/max address and cache flags ignored", MmAllocatePhysicalMemoryEx);
    r.bind(K, "MmFreePhysicalMemory", S::Partial, "void MmFreePhysicalMemory(type, void* base)", nullptr, MmFreePhysicalMemory);
    r.bind(K, "MmGetPhysicalAddress", S::Partial, "uint32 MmGetPhysicalAddress(void* addr)", "simple mask, no real page tables", MmGetPhysicalAddress);
    r.bind(K, "RtlInitializeCriticalSection", S::Partial, "void RtlInitializeCriticalSection(CRITICAL_SECTION*)", "owner field holds a small thread id, not a kernel pointer", RtlInitializeCriticalSection);
    r.bind(K, "RtlInitializeCriticalSectionAndSpinCount", S::Partial, "void RtlInitializeCriticalSectionAndSpinCount(CRITICAL_SECTION*, spin)", "spin count ignored", RtlInitializeCriticalSection);
    r.bind(K, "RtlEnterCriticalSection", S::Partial, "void RtlEnterCriticalSection(CRITICAL_SECTION*)", "guest code that touches the structure directly may see different values", RtlEnterCriticalSection);
    r.bind(K, "RtlTryEnterCriticalSection", S::Partial, "uint32 RtlTryEnterCriticalSection(CRITICAL_SECTION*)", nullptr, RtlTryEnterCriticalSection);
    r.bind(K, "RtlLeaveCriticalSection", S::Partial, "void RtlLeaveCriticalSection(CRITICAL_SECTION*)", nullptr, RtlLeaveCriticalSection);
    r.bind(K, "NtCreateEvent", S::Partial, "NTSTATUS NtCreateEvent(HANDLE*, OBJECT_ATTRIBUTES*, type, initial)", "names/attributes ignored", NtCreateEvent);
    r.bind(K, "NtSetEvent", S::Partial, "NTSTATUS NtSetEvent(HANDLE, int32* prev)", nullptr, NtSetEvent);
    r.bind(K, "NtClearEvent", S::Partial, "NTSTATUS NtClearEvent(HANDLE)", nullptr, NtClearEvent);
    r.bind(K, "NtCreateSemaphore", S::Partial, "NTSTATUS NtCreateSemaphore(HANDLE*, OBJECT_ATTRIBUTES*, initial, maximum)", nullptr, NtCreateSemaphore);
    r.bind(K, "NtReleaseSemaphore", S::Partial, "NTSTATUS NtReleaseSemaphore(HANDLE, count, int32* prev)", nullptr, NtReleaseSemaphore);
    r.bind(K, "NtWaitForSingleObjectEx", S::Partial, "NTSTATUS NtWaitForSingleObjectEx(HANDLE, mode, alertable, int64* timeout)", "alertable APCs not supported", NtWaitForSingleObjectEx);
    r.bind(K, "NtClose", S::Partial, "NTSTATUS NtClose(HANDLE)", "only objects from this layer; file handles come with the file tranche", NtClose);
    r.bind(K, "ExCreateThread", S::Partial, "NTSTATUS ExCreateThread(HANDLE*, stack, uint32* id, startup, start, ctx, flags)", "stack size, priority and affinity ignored", ExCreateThread);
    r.bind(K, "NtResumeThread", S::Partial, "NTSTATUS NtResumeThread(HANDLE, uint32* prevSuspendCount)", "only the create-suspended gate", NtResumeThread);
    size_t n = 0;
    for (Library l : {Library::Kernel, Library::Xam})
        for (Status s : {Status::Stub, Status::Partial, Status::Implemented}) n += r.count(l, s);
    return n;
}

}  // namespace hulk::kernel
