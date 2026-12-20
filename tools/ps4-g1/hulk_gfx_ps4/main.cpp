/*
 * hulk_gfx_ps4 0.1 - first PS4 graphics experiment (own code, written from the public header
 * declarations and the call order of the video-out API; no sample code copied).
 * Draws animated colour bars into two 1920x1080 display buffers with the CPU, flips them to the
 * screen at vsync, reads the controller, and measures frame times. Then shows the results in dialogs.
 * It proves ONLY: video out works from homebrew, CPU-drawn frames reach the screen, pad input works,
 * and what the CPU cost of filling a frame is. It is NOT the Xbox 360 GPU path.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#include <orbis/CommonDialog.h>
#include <orbis/MsgDialog.h>
#include <orbis/Sysmodule.h>
#include <orbis/libkernel.h>
#include <orbis/VideoOut.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>

extern "C" int usleep(unsigned int);

static const int W = 1920, H = 1080;
static const int kFrames = 600;
static const size_t kBufBytes = 8u << 20;   /* 1920*1080*4 = 8294400, rounded to a 2 MiB multiple */

static FILE* g_log;
static char g_detail[8192];
static size_t g_len;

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

static double now_s(void)
{
    struct timespec t;
    clock_gettime(4, &t);   /* id 4 tracks real time on the console (M1 result) */
    return (double)t.tv_sec + t.tv_nsec / 1e9;
}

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

/* pixel = A8B8G8R8: byte order R,G,B,A in memory (value 0xAABBGGRR). */
static inline uint32_t rgba(uint8_t r, uint8_t g, uint8_t b) { return 0xFF000000u | ((uint32_t)b << 16) | ((uint32_t)g << 8) | r; }

static void draw(uint32_t* px, int frame)
{
    static const uint32_t bars[8] = {
        0xFFFFFFFFu, rgba(255, 255, 0), rgba(0, 255, 255), rgba(0, 255, 0),
        rgba(255, 0, 255), rgba(255, 0, 0), rgba(0, 0, 255), rgba(20, 20, 20)};
    const int bx = (frame * 8) % (W - 200), by = 400 + (frame * 3) % 400;
    for (int y = 0; y < H; y++)
    {
        uint32_t* row = px + (size_t)y * W;
        if (y < 300)
            for (int x = 0; x < W; x++) row[x] = bars[x * 8 / W];
        else
        {
            const uint32_t shade = rgba((uint8_t)((y * 255) / H), (uint8_t)((frame * 2) & 255), (uint8_t)(255 - (y * 255) / H));
            for (int x = 0; x < W; x++) row[x] = shade;
        }
    }
    for (int y = by; y < by + 120 && y < H; y++)
        for (int x = bx; x < bx + 200; x++) px[(size_t)y * W + x] = 0xFFFFFFFFu;
}

int main()
{
    if (sceSysmoduleLoadModule(ORBIS_SYSMODULE_MESSAGE_DIALOG) < 0 || sceCommonDialogInitialize() < 0)
    {
        printf("dialog init failed\n");
        for (;;) { }
    }
    g_log = fopen("/data/hulk_gfx_log.txt", "w");
    say("hulk_gfx_ps4 0.1\n");

    int ok = 1;
    int video = -1;
    uint32_t* fb[2] = {0, 0};
    static double ft[kFrames], fill[kFrames];
    int frames = 0;
    uint32_t lastButtons = 0, buttonChanges = 0;
    int padHandle = -1;

    /* 1. display buffers in direct memory (2 MiB aligned, CPU+GPU read/write) */
    off_t phys = 0;
    int rc = sceKernelAllocateDirectMemory(0, (off_t)sceKernelGetDirectMemorySize(), 2 * kBufBytes, 0x200000, 3, &phys);
    say("alloc display memory rc=0x%08x\n", (unsigned)rc);
    void* mem = 0;
    if (rc >= 0)
    {
        rc = sceKernelMapDirectMemory(&mem, 2 * kBufBytes, 0x33, 0, phys, 0x200000);
        say("map display memory rc=0x%08x addr=%p\n", (unsigned)rc, mem);
    }
    if (rc < 0 || !mem) ok = 0;
    if (ok) { fb[0] = (uint32_t*)mem; fb[1] = (uint32_t*)((char*)mem + kBufBytes); }

    /* 2. video out */
    if (ok)
    {
        video = sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN, ORBIS_VIDEO_OUT_BUS_MAIN, 0, NULL);
        say("sceVideoOutOpen -> %d\n", video);
        if (video < 0) ok = 0;
    }
    if (ok)
    {
        alignas(16) static uint8_t attr[256];   /* generous: the real struct is smaller */
        sceVideoOutSetBufferAttribute(attr, ORBIS_VIDEO_OUT_PIXEL_FORMAT_A8B8G8R8_SRGB, ORBIS_VIDEO_OUT_TILING_MODE_LINEAR, 0 /* 16:9 */, W, H, W);
        void* addrs[2] = {fb[0], fb[1]};
        rc = sceVideoOutRegisterBuffers(video, 0, addrs, 2, (const OrbisVideoOutBufferAttribute*)attr);
        say("sceVideoOutRegisterBuffers -> 0x%08x\n", (unsigned)rc);
        if (rc < 0) ok = 0;
        else say("sceVideoOutSetFlipRate -> %d\n", sceVideoOutSetFlipRate(video, 0));
    }

    /* 3. controller */
    {
        int32_t uid = 0;
        int r1 = sceUserServiceInitialize(NULL);
        int r2 = sceUserServiceGetInitialUser(&uid);
        int r3 = scePadInit();
        padHandle = scePadOpen(uid, 0, 0, NULL);
        say("user init=0x%x initial user rc=0x%x id=%d padInit=0x%x padOpen=%d\n", (unsigned)r1, (unsigned)r2, (int)uid, (unsigned)r3, padHandle);
    }

    /* 4. frame loop */
    if (ok)
    {
        alignas(16) static uint8_t padbuf[512];   /* larger than OrbisPadData; buttons word is first */
        double prev = now_s();
        for (int f = 0; f < kFrames; f++)
        {
            const int b = f & 1;
            double t0 = now_s();
            draw(fb[b], f);
            double t1 = now_s();
            rc = sceVideoOutSubmitFlip(video, b, ORBIS_VIDEO_OUT_FLIP_VSYNC, (int64_t)f);
            if (rc < 0) { say("SubmitFlip failed rc=0x%08x at frame %d\n", (unsigned)rc, f); ok = 0; break; }
            while (sceVideoOutIsFlipPending(video) > 1) usleep(200);
            double t2 = now_s();
            fill[f] = (t1 - t0) * 1000.0;
            ft[f] = (t2 - prev) * 1000.0;
            prev = t2;
            frames++;
            if (padHandle >= 0)
            {
                memset(padbuf, 0, sizeof padbuf);
                if (scePadReadState(padHandle, (OrbisPadData*)padbuf) >= 0)
                {
                    uint32_t btn = *(uint32_t*)padbuf;
                    if (btn != lastButtons) { buttonChanges++; lastButtons = btn; if (buttonChanges <= 6) say("pad buttons now 0x%08X at frame %d\n", btn, f); }
                    if ((btn & 0x4000u) && f > 60) { say("Cross (0x4000) pressed, stopping at frame %d\n", f); break; }
                }
            }
        }
    }

    /* 5. statistics (skip the first 10 frames: start-up) */
    if (frames > 20)
    {
        double sum = 0, mn = 1e9, mx = 0, fs = 0, fmx = 0;
        int n = 0, slow = 0;
        for (int i = 10; i < frames; i++)
        {
            sum += ft[i]; if (ft[i] < mn) mn = ft[i]; if (ft[i] > mx) mx = ft[i];
            fs += fill[i]; if (fill[i] > fmx) fmx = fill[i];
            if (ft[i] > 20.0) slow++;
            n++;
        }
        say("frames shown: %d\n", frames);
        say("frame time ms: avg %.2f min %.2f max %.2f; frames over 20 ms: %d of %d\n", sum / n, mn, mx, slow, n);
        say("CPU fill of one 1080p frame ms: avg %.2f max %.2f\n", fs / n, fmx);
        say("average rate: %.1f frames per second\n", 1000.0 * n / sum);
    }
    if (padHandle >= 0) { scePadClose(padHandle); }
    if (video >= 0) sceVideoOutClose(video);

    char head[160];
    snprintf(head, sizeof head, "GFX RESULT: %s (%d frames shown; pad changes %u)\n", (ok && frames > 20) ? "PASS" : "FAIL", frames, (unsigned)buttonChanges);
    printf("%s", head);
    if (g_log) { fputs(head, g_log); fclose(g_log); }
    show_pages(head);
    for (;;) { }
    return 0;
}
