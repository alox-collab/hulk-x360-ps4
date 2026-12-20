/*
 * M2 runtime: runs recompiled SYNTHETIC PowerPC code (no game code) and checks the results.
 * Same source for the host (Linux) and the PS4 (OpenOrbis). Define HULK_M2_HOST for the host.
 * It proves, step by step: guest memory at 0x82000000, function table, direct and indirect calls,
 * loops, loads/stores in big-endian guest order, link register handling, and a speed figure.
 * Checks use two references: fixed numbers computed by hand in make_synthetic_ppc.py and a native
 * C++ model written here.
 * Output: a log file plus (on the PS4) message dialogs, headline first.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <unistd.h>

#include "ppc_recomp_shared.h"
#ifdef HULK_M2_UNITY
#include "ppc_recomp.0.cpp"
#include "ppc_func_mapping.cpp"
#endif

#ifdef HULK_M2_HOST
#include <sys/mman.h>
#define LOG_PATH "m2_log.txt"
#else
#include <orbis/CommonDialog.h>
#include <orbis/MsgDialog.h>
#include <orbis/Sysmodule.h>
#include <orbis/libkernel.h>
#define LOG_PATH "/data/hulk_m2_log.txt"
#endif

static const uint32_t kGuestBase = 0x82000000u;
static const size_t kGuestSize = 16u << 20;
static const uint32_t kScratch = 0x82100000u;

static FILE* g_log;
static char g_detail[6144];
static size_t g_len;
static int g_checks, g_fail;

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
    if (g_len + n < sizeof g_detail - 1) { memcpy(g_detail + g_len, line, n + 1); g_len += n; }
}

static void check(const char* what, uint64_t got, uint64_t want)
{
    g_checks++;
    if (got != want) { g_fail++; say("FAIL %s: got %llu want %llu\n", what, (unsigned long long)got, (unsigned long long)want); }
    else say("ok   %s = %llu\n", what, (unsigned long long)got);
}

static double now_s(void)
{
    struct timespec t;
#ifdef HULK_M2_HOST
    clock_gettime(CLOCK_MONOTONIC, &t);
#else
    clock_gettime(4, &t);   /* clock id 4 tracks real time on the console; id 1 does not (M1 result) */
#endif
    return (double)t.tv_sec + t.tv_nsec / 1e9;
}

/* native model of the synthetic program */
static uint32_t ref_mix(uint32_t x) { return x == 0 ? 0x1234u : ((x * 3u) ^ 0x55u) + 1u; }
struct Ref { uint32_t mem0, mem4, mem8, r3; };
static Ref ref_run(uint32_t n)
{
    Ref r;
    r.mem0 = (uint32_t)(((uint64_t)n * ((uint64_t)n + 1)) / 2);
    r.mem4 = ref_mix(r.mem0);
    r.mem8 = ref_mix(0);
    r.r3 = r.mem0 + r.mem4 + r.mem8;
    return r;
}

static bool map_guest_memory()
{
#ifdef HULK_M2_HOST
    void* p = mmap((void*)(uintptr_t)kGuestBase, kGuestSize, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    return p == (void*)(uintptr_t)kGuestBase;
#else
    off_t total = (off_t)sceKernelGetDirectMemorySize();
    off_t phys = 0;
    int rc = sceKernelAllocateDirectMemory(0, total, kGuestSize, 0x10000, 0, &phys);
    if (rc < 0) { say("alloc rc=0x%08x\n", (unsigned)rc); return false; }
    void* addr = (void*)(uintptr_t)kGuestBase;
    rc = sceKernelMapDirectMemory(&addr, kGuestSize, 3, 0x10 /* fixed */, phys, 0x10000);
    if (rc < 0) { say("map rc=0x%08x\n", (unsigned)rc); return false; }
    return addr == (void*)(uintptr_t)kGuestBase;
#endif
}

static uint32_t run_guest(uint8_t* base, uint32_t n, PPCContext& ctx)
{
    memset(&ctx, 0, sizeof ctx);
    ctx.r3.u64 = n;
    ctx.r4.u64 = kScratch;
    ctx.r1.u64 = kGuestBase + (8u << 20);   /* stack, unused by this program */
    ctx.lr = 0;
    _xstart(ctx, base);
    return ctx.r3.u32;
}

static void run_tests()
{
    say("M2 runtime 0.1\n");
    g_checks++;
    if (!map_guest_memory()) { g_fail++; say("FAIL guest memory at 0x82000000\n"); return; }
    say("ok   guest memory 16 MiB at 0x82000000\n");
    memset((void*)(uintptr_t)kGuestBase, 0, kGuestSize);

    /* identity mapping: guest address == host address, so the base pointer is 0 */
    volatile uintptr_t zero = 0;
    uint8_t* base = (uint8_t*)zero;

    /* function table used by indirect calls (bctrl) sits right after the image */
    int mapped = 0;
    for (PPCFuncMapping* m = PPCFuncMappings; m->guest; m++)
    {
        uint64_t slot = (uint64_t)PPC_IMAGE_BASE + PPC_IMAGE_SIZE + (uint64_t)(uint32_t(m->guest) - PPC_CODE_BASE) * 2;
        if (slot + sizeof(void*) > (uint64_t)kGuestBase + kGuestSize) { g_checks++; g_fail++; say("FAIL function table slot outside guest memory\n"); return; }
        *(PPCFunc**)(base + slot) = m->host;
        mapped++;
    }
    check("functions in table", (uint64_t)mapped, 2);

    PPCContext ctx;
    {
        uint32_t r3 = run_guest(base, 100, ctx);
        check("n=100 r3", r3, 24938);
        check("n=100 mem+0 (sum)", PPC_LOAD_U32(kScratch + 0), 5050);
        check("n=100 mem+4 (mix via table)", PPC_LOAD_U32(kScratch + 4), 15228);
        check("n=100 mem+8 (mix(0) branch)", PPC_LOAD_U32(kScratch + 8), 4660);
        check("n=100 lr restored", ctx.lr, 0);
    }
    {
        uint32_t r3 = run_guest(base, 10, ctx);
        check("n=10 r3", r3, 4956);
        check("n=10 mem+4", PPC_LOAD_U32(kScratch + 4), 241);
    }
    {
        const uint32_t n = 1000000;
        Ref ref = ref_run(n);
        uint32_t r3 = run_guest(base, n, ctx);
        check("n=1e6 r3 vs native model", r3, ref.r3);
        check("n=1e6 mem+0 vs native model", PPC_LOAD_U32(kScratch + 0), ref.mem0);
    }
    {
        const uint32_t n = 50000000;
        Ref ref = ref_run(n);
        double t0 = now_s();
        uint32_t r3 = run_guest(base, n, ctx);
        double dt = now_s() - t0;
        check("n=5e7 r3 vs native model", r3, ref.r3);
        say("speed (NOT a real benchmark, the compiler may shortcut the loop): %u iterations, %.3f s, %.0f M/s\n", n, dt, dt > 0 ? n / dt / 1e6 : 0.0);
    }
}

#ifdef HULK_M2_HOST
static void show_pages(const char* head) { printf("---- (dialogs skipped on host) ----\n%s\n", head); }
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

static void show_pages(const char* head)
{
    char page[640];
    size_t pos = 0;
    int pageNo = 1;
    bool first = true;
    while (first || pos < g_len)
    {
        int hdr = snprintf(page, sizeof page, "[page %d]\n%s", pageNo, first ? head : "");
        size_t n = (size_t)hdr;
        first = false;
        while (pos < g_len)
        {
            const char* nl = (const char*)memchr(g_detail + pos, '\n', g_len - pos);
            size_t len = nl ? (size_t)(nl - (g_detail + pos)) + 1 : g_len - pos;
            if (n + len >= 480 && n > (size_t)hdr) break;
            if (n + len >= sizeof page - 1) len = sizeof page - 1 - n;
            memcpy(page + n, g_detail + pos, len); n += len; pos += len;
        }
        page[n] = 0;
        show_ok(page);
        pageNo++;
    }
}
#endif

int main()
{
#ifndef HULK_M2_HOST
    if (sceSysmoduleLoadModule(ORBIS_SYSMODULE_MESSAGE_DIALOG) < 0 || sceCommonDialogInitialize() < 0)
    {
        printf("dialog init failed\n");
        for (;;) { }
    }
#endif
    g_log = fopen(LOG_PATH, "w");
    run_tests();
    char head[128];
    snprintf(head, sizeof head, "M2 RESULT: %s (%d checks, %d failed)\n", g_fail == 0 ? "PASS" : "FAIL", g_checks, g_fail);
    printf("%s", head);
    if (g_log) { fputs(head, g_log); fclose(g_log); }
    show_pages(head);
#ifndef HULK_M2_HOST
    for (;;) { }   /* stay alive; leave with the PS button */
#endif
    return g_fail == 0 ? 0 : 1;
}
