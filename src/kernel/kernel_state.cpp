#include "hulk/kernel/kernel.hpp"
#include "critical_section_host.hpp"
#ifdef HULK_PS4
// The OpenOrbis libc headers do not declare these.
extern "C" int usleep(unsigned int);
#elif defined(_WIN32)
#include <chrono>
#include <thread>
#else
#include <unistd.h>
#endif
#include <cstdarg>
#include <cstdio>
#include <time.h>

namespace hulk::kernel {

namespace {
uint64_t defaultUnixTimeNs() {
#ifdef HULK_PS4
    struct timespec t;
    clock_gettime(0 /* realtime; CLOCK_REALTIME is not declared by the PS4 headers */, &t);
    return uint64_t(t.tv_sec) * 1000000000ull + uint64_t(t.tv_nsec);
#elif defined(_WIN32)
    const auto now = std::chrono::system_clock::now().time_since_epoch();
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());
#else
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    return uint64_t(t.tv_sec) * 1000000000ull + uint64_t(t.tv_nsec);
#endif
}
void defaultSleep(uint64_t ns) {
#ifdef HULK_PS4
    usleep(static_cast<unsigned int>(ns / 1000));
#elif defined(_WIN32)
    std::this_thread::sleep_for(std::chrono::nanoseconds(ns));
#else
    usleep(static_cast<unsigned int>(ns / 1000));
#endif
}
}  // namespace

KernelState::KernelState(GuestMemory mem, uint32_t vlo, uint32_t vhi, uint32_t plo, uint32_t phi)
    : mem_(mem), virt_(vlo, vhi, 4096), phys_(plo, phi, 4096) {
    hooks_.unixTimeNs = defaultUnixTimeNs;
    hooks_.sleepNs = defaultSleep;
    hooks_.logSink = [](const std::string& s) { std::fputs(s.c_str(), stderr); };
    installKernelHandlers(registry_);
}

KernelState::~KernelState() { joinAllThreads(); }

void KernelState::log(const char* fmt, ...) {
    char buf[512];
    va_list a;
    va_start(a, fmt);
    std::vsnprintf(buf, sizeof buf - 1, fmt, a);
    va_end(a);
    std::string line = std::string("[kernel] ") + buf + "\n";
    LockGuard<Mutex> lock(logMutex_);
    if (hooks_.logSink) hooks_.logSink(line);
}

uint64_t KernelState::call(Library lib, const char* name, const CallArgs& args) {
    ImportEntry* e = registry_.findByName(lib, name);
    if (!e) return kStatusNotImplemented;
    return registry_.dispatch(*this, lib, e->info.ordinal, args);
}

uint32_t KernelState::addObject(std::shared_ptr<KObject> o) {
    LockGuard<Mutex> lock(objMutex_);
    const uint32_t h = nextHandle_;
    nextHandle_ += 4;
    objects_[h] = std::move(o);
    return h;
}

std::shared_ptr<KObject> KernelState::getObject(uint32_t handle) {
    LockGuard<Mutex> lock(objMutex_);
    auto it = objects_.find(handle);
    return it == objects_.end() ? nullptr : it->second;
}

bool KernelState::closeObject(uint32_t handle) {
    std::shared_ptr<KObject> keep;
    {
        LockGuard<Mutex> lock(objMutex_);
        auto it = objects_.find(handle);
        if (it == objects_.end()) return false;
        keep = it->second;
        objects_.erase(it);
    }
    // A running thread object stays alive until its host thread is joined in joinAllThreads().
    if (keep->type == KObject::Type::Thread) {
        LockGuard<Mutex> lock(objMutex_);
        detached_.push_back(keep);
    }
    return true;
}

CriticalSectionHost* KernelState::criticalSection(uint32_t addr, bool create) {
    LockGuard<Mutex> lock(csMutex_);
    auto it = cs_.find(addr);
    if (it != cs_.end()) return it->second.get();
    if (!create) return nullptr;
    auto p = std::make_unique<CriticalSectionHost>();
    CriticalSectionHost* raw = p.get();
    cs_[addr] = std::move(p);
    return raw;
}

void KernelState::joinAllThreads() {
    std::vector<std::shared_ptr<KObject>> all;
    {
        LockGuard<Mutex> lock(objMutex_);
        for (auto& kv : objects_) all.push_back(kv.second);
        for (auto& d : detached_) all.push_back(d);
        detached_.clear();
    }
    for (auto& o : all) {
        if (o->type != KObject::Type::Thread) continue;
        {
            LockGuard<Mutex> l(o->m);
            o->startGate = true;  // release suspended threads so they can finish
        }
        notifyAll(o->cv);
        if (o->host.joinable()) o->host.join();
    }
}

}  // namespace hulk::kernel
