/*
 * hulk_probe: a tiny, portable diagnostic program. NOT the game, NOT a port.
 * Purpose (milestone M1): find out, on real hardware, what a first PS4 build can rely on:
 * CPU features (Jaguar has no AVX2/BMI), thread creation, large anonymous memory mappings,
 * a mapping hint at the Xbox 360 image base, memory bandwidth, and whether a log file can be written.
 * It uses only C11 + POSIX (stdio, pthread, mmap, clock_gettime) so the SAME source can be
 *   (a) compiled and run on a Linux/MSYS2 host (tested in the sandbox on Linux only), and
 *   (b) later compiled with the OpenOrbis toolchain for the console (NOT yet done, NOT tested).
 * No game data, no Xbox code, no Sony SDK headers are used.
 * Usage: hulk_probe [log-file-path]      (default: hulk_probe_log.txt in the current directory)
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
#if defined(__x86_64__) || defined(__i386__)
#include <cpuid.h>
#endif

#ifndef MAP_ANONYMOUS
#define MAP_ANONYMOUS MAP_ANON
#endif

static FILE* g_log;
static void say(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
#include <stdarg.h>
static void say(const char* fmt, ...)
{
    va_list a;
    va_start(a, fmt); vprintf(fmt, a); va_end(a);
    if (g_log) { va_start(a, fmt); vfprintf(g_log, fmt, a); va_end(a); fflush(g_log); }
}
static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)t.tv_sec + t.tv_nsec / 1e9; }

static void cpu_features(void)
{
#if defined(__x86_64__) || defined(__i386__)
    unsigned a, b, c, d;
    char vendor[13] = { 0 };
    __cpuid(0, a, b, c, d);
    memcpy(vendor, &b, 4); memcpy(vendor + 4, &d, 4); memcpy(vendor + 8, &c, 4);
    say("cpu vendor      : %s\n", vendor);
    unsigned maxLeaf = a;
    if (maxLeaf >= 1)
    {
        __cpuid(1, a, b, c, d);
        say("sse2 sse3 ssse3 sse4.1 sse4.2 popcnt avx f16c : %d %d %d %d %d %d %d %d\n",
            !!(d & (1u << 26)), !!(c & 1u), !!(c & (1u << 9)), !!(c & (1u << 19)), !!(c & (1u << 20)), !!(c & (1u << 23)), !!(c & (1u << 28)), !!(c & (1u << 29)));
        say("fma (cpuid)   : %d\n", !!(c & (1u << 12)));
    }
    if (maxLeaf >= 7)
    {
        __cpuid_count(7, 0, a, b, c, d);
        say("avx2 bmi1 bmi2 : %d %d %d   (Jaguar is expected to report 0 0 0)\n", !!(b & (1u << 5)), !!(b & (1u << 3)), !!(b & (1u << 8)));
    }
    else say("avx2 bmi1 bmi2 : leaf 7 not available (treated as absent)\n");
#else
    say("cpu            : not x86 (cpuid skipped)\n");
#endif
}

static volatile long g_counter;
static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static void* worker(void* arg)
{
    (void)arg;
    for (int i = 0; i < 200000; i++) { pthread_mutex_lock(&g_mu); g_counter++; pthread_mutex_unlock(&g_mu); }
    return NULL;
}

int main(int argc, char** argv)
{
    const char* path = argc > 1 ? argv[1] : "hulk_probe_log.txt";
    g_log = fopen(path, "w");
    say("hulk_probe 0.1  (diagnostic only; not a game, not a port)\n");
    say("log file       : %s\n", g_log ? "opened" : "COULD NOT BE OPENED (console output only)");
    say("pointer size   : %zu bytes\n", sizeof(void*));
    say("page size      : %ld\n", (long)sysconf(_SC_PAGESIZE));
    long cpus = sysconf(_SC_NPROCESSORS_ONLN);
    say("online cpus    : %ld\n", cpus);
    cpu_features();

    /* threads */
    {
        enum { N = 4 }; pthread_t th[N]; int created = 0; g_counter = 0;
        double t0 = now_s();
        for (int i = 0; i < N; i++) if (pthread_create(&th[i], NULL, worker, NULL) == 0) created++;
        for (int i = 0; i < created; i++) pthread_join(th[i], NULL);
        say("threads        : created %d of %d, counter %ld (expected %d), %.3f s\n", created, (int)N, (long)g_counter, created * 200000, now_s() - t0);
    }

    /* anonymous mappings of growing size: shows what the process can reserve */
    {
        static const size_t mib[] = { 64, 128, 256, 512, 768, 1024, 2048 };
        for (size_t i = 0; i < sizeof mib / sizeof mib[0]; i++)
        {
            size_t sz = mib[i] << 20;
            void* p = mmap(NULL, sz, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED) { say("mmap %5zu MiB : FAILED\n", mib[i]); continue; }
            /* touch one byte per 64 KiB so the pages are really committed in the first 64 MiB */
            size_t touch = sz < (64u << 20) ? sz : (64u << 20);
            for (size_t o = 0; o < touch; o += 65536) ((volatile char*)p)[o] = 1;
            say("mmap %5zu MiB : ok\n", mib[i]);
            munmap(p, sz);
        }
    }

    /* hint at the Xbox 360 image base: only reports what the OS returns; a different address is normal */
    {
        void* want = (void*)(uintptr_t)0x82000000u;
        void* p = mmap(want, 16u << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) say("mmap hint 0x82000000 : FAILED\n");
        else { say("mmap hint 0x82000000 : returned %p (%s)\n", p, p == want ? "exact address" : "different address"); munmap(p, 16u << 20); }
    }

    /* memory bandwidth (very rough) */
    {
        size_t sz = 64u << 20; char* a = malloc(sz); char* b = malloc(sz);
        if (a && b)
        {
            memset(a, 1, sz); memset(b, 2, sz);
            double t0 = now_s(); for (int i = 0; i < 8; i++) { b[i] = (char)i; memcpy(a, b, sz); __asm__ volatile("" : : "r"(a) : "memory"); } double dt = now_s() - t0;
            say("memcpy         : %.0f MiB/s (rough, 8 x 64 MiB)\n", dt > 0 ? (8.0 * 64.0) / dt : 0.0);
        }
        else say("memcpy         : could not allocate 2 x 64 MiB\n");
        free(a); free(b);
    }

    /* integer loop speed (very rough, for comparing machines, not a benchmark) */
    {
        volatile uint64_t x = 1; double t0 = now_s();
        for (uint64_t i = 0; i < 200000000ull; i++) x = x * 6364136223846793005ull + 1442695040888963407ull;
        double dt = now_s() - t0;
        say("int loop       : %.0f M iterations/s (rough)\n", dt > 0 ? 200.0 / dt : 0.0);
    }

    say("done\n");
    if (g_log) fclose(g_log);
    return 0;
}
