// Thin threading layer. With HULK_NO_THREADS (first PS4 builds: the OpenOrbis libc++ may be built
// without std::thread) everything is single-threaded and ExCreateThread reports STATUS_NOT_IMPLEMENTED.
#pragma once
#include <cstdint>

#ifndef HULK_NO_THREADS
#include <condition_variable>
#include <chrono>
#include <mutex>
#include <thread>
namespace hulk::kernel {
using Mutex = std::mutex;
template <class M> using LockGuard = std::lock_guard<M>;
template <class M> using UniqueLock = std::unique_lock<M>;
using CondVar = std::condition_variable;
using Thread = std::thread;
template <class P> void condWait(CondVar& cv, UniqueLock<Mutex>& l, P pred) { cv.wait(l, pred); }
template <class P> bool condWaitFor(CondVar& cv, UniqueLock<Mutex>& l, uint64_t ns, P pred) {
    return cv.wait_for(l, std::chrono::nanoseconds(ns), pred);
}
inline void notifyOne(CondVar& cv) { cv.notify_one(); }
inline void notifyAll(CondVar& cv) { cv.notify_all(); }
constexpr bool kThreadsAvailable = true;
}  // namespace hulk::kernel
#else
namespace hulk::kernel {
struct Mutex { void lock() {} void unlock() {} };
template <class M> struct LockGuard { explicit LockGuard(M& m) : m_(m) { m_.lock(); } ~LockGuard() { m_.unlock(); } M& m_; };
template <class M> struct UniqueLock { explicit UniqueLock(M& m) : m_(m) { m_.lock(); } ~UniqueLock() { m_.unlock(); } M& m_; };
struct CondVar {};
struct Thread {
    Thread() = default;
    template <class F> explicit Thread(F&&) {}
    bool joinable() const { return false; }
    void join() {}
};
// Single thread: a wait whose condition is false can never be satisfied; report "not satisfied".
template <class P> void condWait(CondVar&, UniqueLock<Mutex>&, P) {}
template <class P> bool condWaitFor(CondVar&, UniqueLock<Mutex>&, uint64_t, P pred) { return pred(); }
inline void notifyOne(CondVar&) {}
inline void notifyAll(CondVar&) {}
constexpr bool kThreadsAvailable = false;
}  // namespace hulk::kernel
#endif
