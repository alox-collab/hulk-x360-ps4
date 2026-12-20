/*
 * hulk_probe_ps4: diagnostic program for milestone M1. NOT the game, NOT a port.
 * Measures on the real console: CPU features, page size, large anonymous mappings,
 * memory copy speed and a rough integer loop speed.
 * Output: (1) a log file, one line at a time, with "STEP n" markers written BEFORE each
 *         risky step so a crash shows where it happened;
 *         (2) message dialogs in pages, so the numbers can be read on the TV.
 * Build: OpenOrbis toolchain (see docs/M1_HULK_PROBE_GUIDE.md).
 * Host test: compile with -DHULK_PROBE_HOST to run the same logic on a PC (no dialogs).
 * Threads are OFF by default (-DHULK_PROBE_THREADS=1 enables them; untested on the console).
 * Written for this project; no game data, no Xbox code. Uses the toolchain headers at build time.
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
#ifndef HULK_PROBE_THREADS
#define HULK_PROBE_THREADS 0
#endif
#if HULK_PROBE_THREADS
#include <pthread.h>
#endif

#ifndef HULK_PROBE_HOST
#include <orbis/CommonDialog.h>
#include <orbis/MsgDialog.h>
#include <orbis/Sysmodule.h>
#endif

#ifdef HULK_PROBE_HOST
#define LOG_PATH "hulk_probe_log.txt"
#else
#define LOG_PATH "/data/hulk_probe_log.txt"
#endif

static FILE* g_log;
static char g_sum[4096];
static size_t g_sumLen;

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

static double now_s(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + t.tv_nsec / 1e9;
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

#if HULK_PROBE_THREADS
static volatile long g_counter;
static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static void* worker(void* arg)
{
    (void)arg;
    for (int i = 0; i < 200000; i++) { pthread_mutex_lock(&g_mu); g_counter++; pthread_mutex_unlock(&g_mu); }
    return NULL;
}
#endif

static void run_probe(void)
{
    say("hulk_probe_ps4 0.1\n");
    say("log: %s\n", g_log ? "ok" : "NOT OPENED");
    say("ptr %zu bytes, page %ld\n", sizeof(void*), (long)sysconf(_SC_PAGESIZE));
    say("STEP 1 cpu\n");
    cpu_features();

#if HULK_PROBE_THREADS
    say("STEP 2 threads\n");
    {
        enum { N = 4 }; pthread_t th[N]; int created = 0; g_counter = 0;
        for (int i = 0; i < N; i++) if (pthread_create(&th[i], NULL, worker, NULL) == 0) created++;
        for (int i = 0; i < created; i++) pthread_join(th[i], NULL);
        say("threads %d of %d, count %ld\n", created, (int)N, (long)g_counter);
    }
#else
    say("STEP 2 threads: skipped (off)\n");
#endif

    say("STEP 3 mmap sizes\n");
    {
        static const size_t mib[] = { 64, 128, 256, 512, 1024, 1536, 2048 };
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

    say("STEP 4 address hint\n");
    {
        void* want = (void*)(uintptr_t)0x82000000u;
        void* p = mmap(want, 16u << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) say("hint 0x82000000: FAILED\n");
        else { say("hint 0x82000000: %s\n", p == want ? "exact" : "other address"); munmap(p, 16u << 20); }
    }

    say("STEP 5 memcpy\n");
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

    say("STEP 6 int loop\n");
    {
        volatile uint64_t x = 1; double t0 = now_s();
        for (uint64_t i = 0; i < 100000000ull; i++) x = x * 6364136223846793005ull + 1442695040888963407ull;
        double dt = now_s() - t0;
        say("int loop %.0f M/s\n", dt > 0 ? 100.0 / dt : 0.0);
    }
    say("DONE\n");
}

#ifdef HULK_PROBE_HOST
static void show_pages(void) { printf("---- (dialogs skipped on host) ----\n"); }
#else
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

static void show_pages(void)
{
    /* split the summary at line breaks into pages of at most ~500 characters */
    char page[640];
    size_t pos = 0;
    int pageNo = 1;
    while (pos < g_sumLen)
    {
        size_t n = 0;
        int hdr = snprintf(page, sizeof page, "[page %d]\n", pageNo);
        n = (size_t)hdr;
        while (pos < g_sumLen)
        {
            const char* nl = memchr(g_sum + pos, '\n', g_sumLen - pos);
            size_t len = nl ? (size_t)(nl - (g_sum + pos)) + 1 : g_sumLen - pos;
            if (n + len >= 500 && n > (size_t)hdr) break;
            if (n + len >= sizeof page - 1) len = sizeof page - 1 - n;
            memcpy(page + n, g_sum + pos, len); n += len; pos += len;
        }
        page[n] = 0;
        show_ok(page);
        pageNo++;
    }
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
