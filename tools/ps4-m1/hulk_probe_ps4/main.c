/*
 * hulk_probe_ps4 0.4: diagnostic program for milestone M1. NOT the game, NOT a port.
 * Measures on the real console: CPU features, page size, anonymous mappings (C library mmap),
 * kernel memory sizes, direct memory (allocate + map + touch, 256 MiB steps up to 3 GiB),
 * the 0x82000000 address hint, memory copy speed, a rough integer loop speed,
 * and thread scaling (1, 2, 4, 6 threads doing the same fixed work).
 * 0.4 fixes the timing clock (0.3 showed clock_gettime(1) does not track wall time on the
 * console): the clock is now chosen by testing ids 1, 4, 0 against a real sleep and the CPU tick
 * counter, and it adds fixed 32 MiB direct-memory mappings at six more 32-bit addresses.
 * 0.3 adds: a clock check (usleep vs clock_gettime vs the CPU tick counter), per-thread run
 * times with a sleeping main thread, a big PROT_NONE address reservation test, and a test that
 * maps 512 MiB of direct memory at the Xbox 360 image base 0x82000000 with MAP_FIXED.
 * Output: (1) a log file, one line at a time, with "STEP n" markers written BEFORE each
 *         risky step so a crash shows where it happened;
 *         (2) message dialogs in pages. Results so far are shown BEFORE the thread test, so a
 *         crash in the thread test still leaves the earlier numbers on screen.
 * Build: OpenOrbis toolchain (see docs/M1_HULK_PROBE_GUIDE.md).
 * Host test: compile with -DHULK_PROBE_HOST to run the portable part on a PC (no dialogs,
 *            no kernel calls; threads use POSIX threads).
 * Written for this project; no game data, no Xbox code. Uses the toolchain headers at build time.
 * Kernel API use follows the toolchain's libkernel.h. Direct-memory constants (type 0 = WB_ONION,
 * protection 3 = CPU read+write) are numeric and UNVERIFIED on the console until this runs.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <cpuid.h>

#ifndef MAP_ANONYMOUS
#define MAP_ANONYMOUS MAP_ANON
#endif

#ifndef HULK_PROBE_HOST
#include <orbis/CommonDialog.h>
#include <orbis/MsgDialog.h>
#include <orbis/Sysmodule.h>
#include <orbis/libkernel.h>
#else
#include <pthread.h>
typedef pthread_t OrbisPthread;
static int scePthreadCreate(OrbisPthread* t, const void* a, void* (*f)(void*), void* arg, const char* name)
{
    (void)a; (void)name;
    int r = pthread_create(t, NULL, f, arg);
    if (r == 0) pthread_detach(*t);
    return r;
}
#endif

#ifdef HULK_PROBE_HOST
#define LOG_PATH "hulk_probe_log.txt"
#else
#define LOG_PATH "/data/hulk_probe_log.txt"
#endif

static FILE* g_log;
static char g_sum[8192];
static size_t g_sumLen;
static size_t g_shown;     /* how much of g_sum has been shown in dialogs already */

static void say(const char* fmt, ...)
{
    char line[256];
    va_list a;
    va_start(a, fmt);
    vsnprintf(line, sizeof line, fmt, a);
    va_end(a);
    printf("%s", line);
    if (g_log) { fputs(line, g_log); fflush(g_log); }
    size_t n = strlen(line);
    if (g_sumLen + n < sizeof g_sum - 1) { memcpy(g_sum + g_sumLen, line, n + 1); g_sumLen += n; }
}

static int g_clk = 1;          /* clock id used by now_s(); chosen by clock_check() */
static int g_clk_tsc = 0;      /* 1 = fall back to the CPU tick counter */
static double g_tsc_hz = 1.6e9;

static double raw_clock(int id)
{
    struct timespec t;
    if (clock_gettime(id, &t) != 0) return -1.0;
    return (double)t.tv_sec + t.tv_nsec / 1e9;
}

static double now_s(void)
{
    if (g_clk_tsc) return (double)__builtin_ia32_rdtsc() / g_tsc_hz;
    return raw_clock(g_clk);
}

static void cpu_features(void)
{
    unsigned a, b, c, d;
    char vendor[13] = { 0 };
    __cpuid(0, a, b, c, d);
    memcpy(vendor, &b, 4); memcpy(vendor + 4, &d, 4); memcpy(vendor + 8, &c, 4);
    say("cpu: %s\n", vendor);
    unsigned maxLeaf = a;
    if (maxLeaf >= 1)
    {
        __cpuid(1, a, b, c, d);
        say("sse2 %d sse3 %d ssse3 %d\n", !!(d & (1u << 26)), !!(c & 1u), !!(c & (1u << 9)));
        say("sse4.1 %d sse4.2 %d popcnt %d\n", !!(c & (1u << 19)), !!(c & (1u << 20)), !!(c & (1u << 23)));
        say("avx %d f16c %d fma %d\n", !!(c & (1u << 28)), !!(c & (1u << 29)), !!(c & (1u << 12)));
    }
    if (maxLeaf >= 7)
    {
        __cpuid_count(7, 0, a, b, c, d);
        say("avx2 %d bmi1 %d bmi2 %d\n", !!(b & (1u << 5)), !!(b & (1u << 3)), !!(b & (1u << 8)));
    }
    else say("avx2/bmi: leaf 7 absent\n");
}

static void clock_check(void)
{
    static const int ids[] = { 1, 4, 0 };
    int chosen = -1;
    for (size_t i = 0; i < sizeof ids / sizeof ids[0]; i++)
    {
        double a = raw_clock(ids[i]);
        unsigned long long c0 = __builtin_ia32_rdtsc();
        usleep(200000);
        unsigned long long c1 = __builtin_ia32_rdtsc();
        double b = raw_clock(ids[i]);
        double d = (a < 0 || b < 0) ? -1.0 : b - a;
        say("clock %d: %.4f s; ticks/1.6GHz %.4f s\n", ids[i], d, (double)(c1 - c0) / 1.6e9);
        if (chosen < 0 && d > 0.15 && d < 0.30) chosen = ids[i];
    }
    if (chosen >= 0) { g_clk = chosen; say("using clock %d\n", chosen); }
    else { g_clk_tsc = 1; say("no clock tracks sleep: using tick counter at 1.6 GHz (assumed)\n"); }
}

#ifndef HULK_PROBE_HOST
static void kernel_info(void)
{
    say("direct mem total: %zu MiB\n", (size_t)(sceKernelGetDirectMemorySize() >> 20));
    say("cpu freq raw: %ld\n", (long)sceKernelGetCpuFrequency());
    say("cpumode: %d\n", (int)sceKernelGetCpumode());
    /* The header declares this with a by-value parameter; the real function takes an output
       pointer, so the pointer is passed as an integer. Result is UNVERIFIED. */
    size_t flex = 0;
    int rc = sceKernelAvailableFlexibleMemorySize((size_t)(uintptr_t)&flex);
    say("flex avail rc=0x%08x %zu MiB\n", (unsigned)rc, flex >> 20);
}

static void direct_memory_probe(void)
{
    const size_t chunk = 256u << 20;
    const size_t cap = 3072u << 20;
    off_t total = (off_t)sceKernelGetDirectMemorySize();
    size_t got = 0;
    for (int i = 0; got < cap; i++)
    {
        say("try direct +%zu MiB\n", chunk >> 20);
        off_t phys = 0;
        int rc = sceKernelAllocateDirectMemory(0, total, chunk, 0x10000, 0, &phys);
        if (rc < 0) { say("alloc FAILED rc=0x%08x\n", (unsigned)rc); break; }
        void* addr = NULL;
        rc = sceKernelMapDirectMemory(&addr, chunk, 3, 0, phys, 0x10000);
        if (rc < 0) { say("map FAILED rc=0x%08x\n", (unsigned)rc); sceKernelReleaseDirectMemory(phys, chunk); break; }
        /* write and read back a pattern across the first 8 MiB of the chunk */
        int bad = 0;
        for (size_t o = 0; o < (8u << 20); o += 65536) ((volatile unsigned char*)addr)[o] = (unsigned char)(i + 1);
        for (size_t o = 0; o < (8u << 20); o += 65536) if (((volatile unsigned char*)addr)[o] != (unsigned char)(i + 1)) bad++;
        got += chunk;
        say("direct total %zu MiB ok, bad=%d, at %p\n", got >> 20, bad, addr);
    }
    say("direct result: %zu MiB usable\n", got >> 20);
}

static void virtual_probe(void)
{
    static const size_t gib[] = { 1, 2, 4, 8 };
    for (size_t i = 0; i < sizeof gib / sizeof gib[0]; i++)
    {
        say("try reserve %zu GiB (no access)\n", gib[i]);
        void* p = mmap(NULL, gib[i] << 30, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) { say("reserve %zu GiB: FAILED\n", gib[i]); continue; }
        say("reserve %zu GiB: ok at %p\n", gib[i], p);
        munmap(p, gib[i] << 30);
    }
}

/* maps 512 MiB of direct memory at the Xbox 360 image base. flag 0x10 = MAP_FIXED (UNVERIFIED value) */
static void fixed_guest_probe(void)
{
    const size_t len = 512u << 20;
    off_t total = (off_t)sceKernelGetDirectMemorySize();
    off_t phys = 0;
    int rc = sceKernelAllocateDirectMemory(0, total, len, 0x10000, 0, &phys);
    if (rc < 0) { say("fixed test: alloc FAILED rc=0x%08x\n", (unsigned)rc); return; }
    void* addr = (void*)(uintptr_t)0x82000000u;
    rc = sceKernelMapDirectMemory(&addr, len, 3, 0x10, phys, 0x10000);
    say("fixed map 512 MiB at 0x82000000: rc=0x%08x addr=%p\n", (unsigned)rc, addr);
    if (rc < 0) { sceKernelReleaseDirectMemory(phys, len); return; }
    int bad = 0;
    for (size_t o = 0; o < (8u << 20); o += 65536) ((volatile unsigned char*)addr)[o] = 0x5A;
    for (size_t o = len - (8u << 20); o < len; o += 65536) ((volatile unsigned char*)addr)[o] = 0xA5;
    for (size_t o = 0; o < (8u << 20); o += 65536) if (((volatile unsigned char*)addr)[o] != 0x5A) bad++;
    for (size_t o = len - (8u << 20); o < len; o += 65536) if (((volatile unsigned char*)addr)[o] != 0xA5) bad++;
    say("fixed map %s, bad=%d\n", addr == (void*)(uintptr_t)0x82000000u ? "at exact address" : "at OTHER address", bad);
}

/* more fixed direct-memory mappings at common 32-bit test addresses (not a claim about any layout) */
static void fixed_extra_probe(void)
{
    static const unsigned addrs[] = { 0x10000000u, 0x40000000u, 0x70000000u, 0x90000000u, 0xA0000000u, 0xC0000000u, 0xE0000000u };
    const size_t len = 32u << 20;
    off_t total = (off_t)sceKernelGetDirectMemorySize();
    for (size_t i = 0; i < sizeof addrs / sizeof addrs[0]; i++)
    {
        say("try fixed 32 MiB at 0x%08x\n", addrs[i]);
        off_t phys = 0;
        int rc = sceKernelAllocateDirectMemory(0, total, len, 0x10000, 0, &phys);
        if (rc < 0) { say("alloc FAILED rc=0x%08x\n", (unsigned)rc); break; }
        void* addr = (void*)(uintptr_t)addrs[i];
        rc = sceKernelMapDirectMemory(&addr, len, 3, 0x10, phys, 0x10000);
        if (rc < 0) { say("fixed 0x%08x: map FAILED rc=0x%08x\n", addrs[i], (unsigned)rc); sceKernelReleaseDirectMemory(phys, len); continue; }
        unsigned char pat = (unsigned char)(addrs[i] >> 24);
        int bad = 0;
        for (size_t o = 0; o < (1u << 20); o += 65536) ((volatile unsigned char*)addr)[o] = pat;
        for (size_t o = len - (1u << 20); o < len; o += 65536) ((volatile unsigned char*)addr)[o] = pat;
        for (size_t o = 0; o < (1u << 20); o += 65536) if (((volatile unsigned char*)addr)[o] != pat) bad++;
        for (size_t o = len - (1u << 20); o < len; o += 65536) if (((volatile unsigned char*)addr)[o] != pat) bad++;
        say("fixed 0x%08x: %s, bad=%d\n", addrs[i], addr == (void*)(uintptr_t)addrs[i] ? "exact address" : "OTHER address", bad);
    }
}
#endif

/* thread scaling: each thread does the same fixed register-only integer work */
static volatile int g_done;
static uint64_t g_res[8];
static double g_dur[8];
static void* tworker(void* p)
{
    int id = (int)(intptr_t)p;
    uint64_t x = (uint64_t)id + 1;
    double t0 = now_s();
    for (uint64_t i = 0; i < 30000000ull; i++)
    {
        x = x * 6364136223846793005ull + 1442695040888963407ull;
        __asm__ volatile("" : "+r"(x));   /* keep the compiler from folding the loop away */
    }
    g_dur[id & 7] = now_s() - t0;
    g_res[id & 7] = x;
    __atomic_fetch_add(&g_done, 1, __ATOMIC_SEQ_CST);
    return NULL;
}

static double run_threads(int n, int* created)
{
    OrbisPthread th;
    int c = 0;
    g_done = 0;
    double t0 = now_s();
    for (int i = 0; i < n; i++)
        if (scePthreadCreate(&th, NULL, tworker, (void*)(intptr_t)i, "probe") == 0) c++;
    while (__atomic_load_n(&g_done, __ATOMIC_SEQ_CST) < c && now_s() - t0 < 30.0) usleep(1000);
    *created = c;
    return now_s() - t0;
}

static void show_pages(void);

static void run_probe(void)
{
    say("hulk_probe_ps4 0.4\n");
    say("log: %s\n", g_log ? "ok" : "NOT OPENED");
    say("ptr %zu bytes, page %ld\n", sizeof(void*), (long)sysconf(_SC_PAGESIZE));
    say("STEP 1 cpu\n");
    cpu_features();
    say("STEP 1b clock check\n");
    clock_check();

#ifndef HULK_PROBE_HOST
    say("STEP 2 kernel info\n");
    kernel_info();
#endif

    say("STEP 3 mmap sizes\n");
    {
        static const size_t mib[] = { 64, 128, 256, 512 };
        for (size_t i = 0; i < sizeof mib / sizeof mib[0]; i++)
        {
            say("try mmap %zu MiB\n", mib[i]);
            size_t sz = mib[i] << 20;
            void* p = mmap(NULL, sz, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED) { say("mmap %zu MiB: FAILED\n", mib[i]); continue; }
            size_t touch = sz < (64u << 20) ? sz : (64u << 20);
            for (size_t o = 0; o < touch; o += 65536) ((volatile char*)p)[o] = 1;
            say("mmap %zu MiB: ok\n", mib[i]);
            munmap(p, sz);
        }
    }

#ifndef HULK_PROBE_HOST
    say("STEP 3b virtual reservation\n");
    virtual_probe();
    say("STEP 4a fixed guest map\n");
    fixed_guest_probe();
    say("STEP 4b more fixed regions\n");
    fixed_extra_probe();
    say("STEP 4 direct memory\n");
    direct_memory_probe();
#endif

    say("STEP 5 address hint\n");
    {
        void* want = (void*)(uintptr_t)0x82000000u;
        void* p = mmap(want, 16u << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) say("hint 0x82000000: FAILED\n");
        else { say("hint 0x82000000: %s\n", p == want ? "exact" : "other address"); munmap(p, 16u << 20); }
    }

    say("STEP 6 memcpy\n");
    {
        size_t sz = 32u << 20; char* a = malloc(sz); char* b = malloc(sz);
        if (a && b)
        {
            memset(a, 1, sz); memset(b, 2, sz);
            double t0 = now_s();
            for (int i = 0; i < 8; i++) { b[i] = (char)i; memcpy(a, b, sz); __asm__ volatile("" : : "r"(a) : "memory"); }
            double dt = now_s() - t0;
            say("memcpy %.0f MiB/s\n", dt > 0 ? (8.0 * 32.0) / dt : 0.0);
        }
        else say("memcpy: 2x32 MiB alloc failed\n");
        free(a); free(b);
    }

    /* show what we have before the thread test, in case that test crashes */
    say("-- part 1 done --\n");
    show_pages();

    say("STEP 7 threads (same work per thread)\n");
    {
        static const int counts[] = { 1, 2, 4, 6, 1, 6 };
        for (size_t i = 0; i < sizeof counts / sizeof counts[0]; i++)
        {
            say("try %d threads\n", counts[i]);
            int created = 0;
            double dt = run_threads(counts[i], &created);
            char each[128]; size_t m = 0; each[0] = 0;
            for (int k = 0; k < created && k < 6 && m < sizeof each - 12; k++)
                m += (size_t)snprintf(each + m, sizeof each - m, " %.2f", g_dur[k]);
            say("threads %d: created %d, wall %.2f s; each:%s\n", counts[i], created, dt, each);
        }
    }
    say("DONE\n");
}

#ifdef HULK_PROBE_HOST
static void show_pages(void)
{
    printf("---- (dialogs skipped on host; %zu chars not yet shown) ----\n", g_sumLen - g_shown);
    g_shown = g_sumLen;
}
#else
static int g_pageNo = 1;

static void show_ok(const char* text)
{
    OrbisMsgDialogParam param;
    OrbisMsgDialogUserMessageParam um;
    OrbisMsgDialogResult result;

    sceMsgDialogInitialize();
    memset(&param, 0, sizeof param);
    param.baseParam.size = (uint32_t)sizeof(OrbisCommonDialogBaseParam);
    param.baseParam.magic = (uint32_t)(ORBIS_COMMON_DIALOG_MAGIC_NUMBER + (uint64_t)&param.baseParam);
    param.size = sizeof param;
    param.mode = ORBIS_MSG_DIALOG_MODE_USER_MSG;
    memset(&um, 0, sizeof um);
    um.msg = text;
    um.buttonType = ORBIS_MSG_DIALOG_BUTTON_TYPE_OK;
    param.userMsgParam = &um;
    if (sceMsgDialogOpen(&param) < 0) return;
    while (sceMsgDialogUpdateStatus() != ORBIS_COMMON_DIALOG_STATUS_FINISHED) { }
    sceMsgDialogClose();
    memset(&result, 0, sizeof result);
    sceMsgDialogGetResult(&result);
    sceMsgDialogTerminate();
}

/* shows g_sum[g_shown..g_sumLen) in pages of at most ~500 characters, split at line breaks */
static void show_pages(void)
{
    char page[640];
    size_t pos = g_shown;
    size_t end = g_sumLen;
    while (pos < end)
    {
        int hdr = snprintf(page, sizeof page, "[page %d]\n", g_pageNo);
        size_t n = (size_t)hdr;
        while (pos < end)
        {
            const char* nl = memchr(g_sum + pos, '\n', end - pos);
            size_t len = nl ? (size_t)(nl - (g_sum + pos)) + 1 : end - pos;
            if (n + len >= 500 && n > (size_t)hdr) break;
            if (n + len >= sizeof page - 1) len = sizeof page - 1 - n;
            memcpy(page + n, g_sum + pos, len); n += len; pos += len;
        }
        page[n] = 0;
        show_ok(page);
        g_pageNo++;
    }
    g_shown = end;
}
#endif

int main(void)
{
#ifndef HULK_PROBE_HOST
    if (sceSysmoduleLoadModule(ORBIS_SYSMODULE_MESSAGE_DIALOG) < 0 || sceCommonDialogInitialize() < 0)
    {
        printf("dialog init failed\n");
        for (;;) { }
    }
#endif
    g_log = fopen(LOG_PATH, "w");
    run_probe();
    if (g_log) fclose(g_log);
    show_pages();
#ifndef HULK_PROBE_HOST
    for (;;) { }   /* stay alive; leave with the PS button */
#endif
    return 0;
}
