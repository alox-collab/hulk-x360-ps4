/*
 * M3 runtime: recompiled SYNTHETIC PowerPC code calls Xbox kernel imports that are implemented
 * by the hulk kernel layer (registry + handlers). Same source for host (HULK_M3_HOST) and PS4.
 * No game code. Logs everything; on the PS4 the result is shown in dialogs and /data/hulk_m3_log.txt.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <unistd.h>

#include "ppc_recomp_shared.h"
#include "hulk/kernel/kernel.hpp"

#ifdef HULK_M3_HOST
#include <sys/mman.h>
#define LOG_PATH "m3_log.txt"
#else
#include <orbis/CommonDialog.h>
#include <orbis/MsgDialog.h>
#include <orbis/Sysmodule.h>
#include <orbis/libkernel.h>
#define LOG_PATH "/data/hulk_m3_log.txt"
#endif

using namespace hulk::kernel;

static const uint32_t kGuestBase = 0x82000000u;
static const uint32_t kGuestSize = 16u << 20;
static const uint32_t kScratch = 0x82100000u;

static FILE* g_log;
static char g_detail[8192];
static size_t g_len;
static int g_checks, g_fail;

static void say(const char* fmt, ...)
{
    char line[320];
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
    if (got != want) { g_fail++; say("FAIL %s: got 0x%llX want 0x%llX\n", what, (unsigned long long)got, (unsigned long long)want); }
    else say("ok   %s = 0x%llX\n", what, (unsigned long long)got);
}

static double now_s(void)
{
    struct timespec t;
#ifdef HULK_M3_HOST
    clock_gettime(CLOCK_MONOTONIC, &t);
#else
    clock_gettime(4, &t);   /* id 4 tracks real time on the console (M1 result) */
#endif
    return (double)t.tv_sec + t.tv_nsec / 1e9;
}

static bool map_guest_memory()
{
#ifdef HULK_M3_HOST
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

/* ---- import thunks: guest `bctrl` to a thunk address lands here --------------------------- */
static KernelState* g_ks;

template <uint32_t ORD>
static void importThunk(PPCContext& ctx, uint8_t*)
{
    CallArgs a;
    a.r[0] = ctx.r3.u64; a.r[1] = ctx.r4.u64; a.r[2] = ctx.r5.u64; a.r[3] = ctx.r6.u64;
    a.r[4] = ctx.r7.u64; a.r[5] = ctx.r8.u64; a.r[6] = ctx.r9.u64; a.r[7] = ctx.r10.u64;
    ctx.r3.u64 = g_ks->registry().dispatch(*g_ks, Library::Kernel, ORD, a);
}

static void installThunks(uint8_t* base)
{
#define THUNK(ord, addr, name) \
    do { \
        uint64_t slot = (uint64_t)PPC_IMAGE_BASE + PPC_IMAGE_SIZE + (uint64_t)((uint32_t)(addr) - PPC_CODE_BASE) * 2; \
        *(PPCFunc**)(base + slot) = importThunk<ord>; \
    } while (0);
#include "thunks.inc"
#undef THUNK
}

static void run_tests()
{
    say("M3 runtime 0.1 (synthetic guest code -> kernel layer)\n");
    g_checks++;
    if (!map_guest_memory()) { g_fail++; say("FAIL guest memory at 0x82000000\n"); return; }
    say("ok   guest memory 16 MiB at 0x82000000\n");
    memset((void*)(uintptr_t)kGuestBase, 0, kGuestSize);

    volatile uintptr_t zero = 0;
    uint8_t* base = (uint8_t*)zero;

    for (PPCFuncMapping* m = PPCFuncMappings; m->guest; m++)
    {
        uint64_t slot = (uint64_t)PPC_IMAGE_BASE + PPC_IMAGE_SIZE + (uint64_t)(uint32_t(m->guest) - PPC_CODE_BASE) * 2;
        *(PPCFunc**)(base + slot) = m->host;
    }

    GuestMemory gm((uint8_t*)(uintptr_t)kGuestBase, kGuestBase, kGuestSize);
    KernelState ks(gm, 0x82200000u, 0x82800000u, 0x82800000u, 0x83000000u);
    ks.hooks().logSink = [](const std::string& s) { say("%s", s.c_str()); };
    g_ks = &ks;
    installThunks(base);

    say("registry: kernel %zu functions, partial=%zu stub=%zu implemented=%zu\n",
        ks.registry().countLibrary(Library::Kernel), ks.registry().count(Library::Kernel, Status::Partial),
        ks.registry().count(Library::Kernel, Status::Stub), ks.registry().count(Library::Kernel, Status::Implemented));

    PPCContext ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.r3.u64 = kScratch;
    ctx.r1.u64 = kGuestBase + (8u << 20);
    _xstart(ctx, base);

    check("m3main returns 0x600D", ctx.r3.u32, 0x600D);
    uint32_t v;
    gm.read32(kScratch + 0x00, v); check("KeQueryPerformanceFrequency", v, 50000000);
    gm.read32(kScratch + 0x08, v); check("NtAllocateVirtualMemory status", v, 0);
    gm.read32(kScratch + 0x0C, v); check("guest write/read in allocated memory", v, 0x1234);
    gm.read32(kScratch + 0x24, v); check("critical section recursion while held twice", v, 2);
    gm.read32(kScratch + 0x18, v); check("critical section recursion after release", v, 0);
    gm.read32(kScratch + 0x28, v); check("NtCreateEvent status", v, 0);
    gm.read32(kScratch + 0x1C, v); check("NtWaitForSingleObjectEx on signaled event", v, 0);
    gm.read32(kScratch + 0x20, v); check("unimplemented import returns STATUS_NOT_IMPLEMENTED", v, 0xC0000002);
    gm.read32(kScratch + 0x10, v);
    check("allocated block inside virtual heap", (v >= 0x82200000u && v < 0x82800000u) ? 1 : 0, 1);
    check("virtual heap bytes in use", ks.virtualHeap().usedBytes(), 0x2000);
    check("DbgBreakPoint call counted", ks.registry().findByName(Library::Kernel, "DbgBreakPoint")->calls.load(), 1);
    check("DbgBreakPoint status still Unimplemented", (uint64_t)ks.registry().findByName(Library::Kernel, "DbgBreakPoint")->status, (uint64_t)Status::Unimplemented);

    /* dispatch cost: guest loop calling KeQueryPerformanceFrequency N times through the registry */
    const uint32_t n = 1000000;
    memset(&ctx, 0, sizeof ctx);
    ctx.r3.u64 = n;
    ctx.r1.u64 = kGuestBase + (8u << 20);
    double t0 = now_s();
    sub_82010158(ctx, base);
    double dt = now_s() - t0;
    check("bench: import calls counted", ks.registry().findByName(Library::Kernel, "KeQueryPerformanceFrequency")->calls.load(), (uint64_t)n + 1);
    say("MEASURED guest->kernel import call: %u calls in %.3f s = %.0f ns per call (single thread)\n", n, dt, dt * 1e9 / n);
    say("(includes guest loop, thunk, registry lookup by ordinal; the lookup is a linear scan and will be optimised)\n");
    say("threads in this build: %s\n", kThreadsAvailable ? "yes" : "no (ExCreateThread -> NOT_IMPLEMENTED)");
}

#ifdef HULK_M3_HOST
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
#ifndef HULK_M3_HOST
    if (sceSysmoduleLoadModule(ORBIS_SYSMODULE_MESSAGE_DIALOG) < 0 || sceCommonDialogInitialize() < 0)
    {
        printf("dialog init failed\n");
        for (;;) { }
    }
#endif
    g_log = fopen(LOG_PATH, "w");
    run_tests();
    char head[128];
    snprintf(head, sizeof head, "M3 RESULT: %s (%d checks, %d failed)\n", g_fail == 0 ? "PASS" : "FAIL", g_checks, g_fail);
    printf("%s", head);
    if (g_log) { fputs(head, g_log); fclose(g_log); }
    show_pages(head);
#ifndef HULK_M3_HOST
    for (;;) { }
#endif
    return g_fail == 0 ? 0 : 1;
}
