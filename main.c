/*
 * MATRIX BLUETOOTH ENGINE — RSX startup recovery build
 * APPID: MTXBT001
 *
 * Uses the PSL1GHT RSX/video initialization sequence. The previous build
 * opened a system dialog without initializing a framebuffer, which could
 * leave a black screen on some launch paths. This build owns its display
 * loop and does not depend on msgDialogOpen2.
 *
 * Audio backends remain unimplemented; this is a launch/UI foundation.
 */
#include <ppu-lv2.h>
#include <ppu-types.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <unistd.h>

#include <sysutil/sysutil.h>
#include <sysutil/video.h>
#include <rsx/gcm_sys.h>
#include <rsx/rsx.h>
#include <io/pad.h>

#define MATRIX_HOST_SIZE (32 * 1024 * 1024)
#define MATRIX_CB_SIZE   0x100000
#define MATRIX_BUFFERS   2

typedef struct {
    u32 *ptr;
    u32 offset;
    u16 width;
    u16 height;
    int id;
} MatrixBuffer;

static volatile int g_exit_requested = 0;
static gcmContextData *g_rsx = NULL;
static void *g_host_addr = NULL;
static MatrixBuffer g_buffers[MATRIX_BUFFERS];
static u16 g_width = 0, g_height = 0;
static int g_current = 0;

static void exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        g_exit_requested = 1;
}

static void wait_flip(void)
{
    while (gcmGetFlipStatus() != 0)
        usleep(200);
    gcmResetFlipStatus();
}

static int flip_buffer(int id)
{
    if (gcmSetFlip(g_rsx, id) != 0)
        return 0;
    rsxFlushBuffer(g_rsx);
    gcmSetWaitFlip(g_rsx);
    return 1;
}

static int init_video(void)
{
    videoState state;
    videoResolution resolution;
    videoConfiguration config;
    int i;

    g_host_addr = memalign(1024 * 1024, MATRIX_HOST_SIZE);
    if (!g_host_addr)
        return -1;

    if (rsxInit(&g_rsx, MATRIX_CB_SIZE, MATRIX_HOST_SIZE, g_host_addr) != 0 ||
        !g_rsx)
        return -2;

    if (videoGetState(0, 0, &state) != 0 || state.state != 0)
        return -3;
    if (videoGetResolution(state.displayMode.resolution, &resolution) != 0)
        return -4;

    g_width = resolution.width;
    g_height = resolution.height;
    if (g_width < 640 || g_height < 480)
        return -5;

    memset(&config, 0, sizeof(config));
    config.resolution = state.displayMode.resolution;
    config.format = VIDEO_BUFFER_FORMAT_XRGB;
    config.pitch = g_width * sizeof(u32);
    config.aspect = state.displayMode.aspect;

    if (videoConfigure(0, &config, NULL, 0) != 0)
        return -6;

    gcmSetFlipMode(GCM_FLIP_VSYNC);
    gcmResetFlipStatus();

    for (i = 0; i < MATRIX_BUFFERS; ++i) {
        u32 bytes = (u32)g_width * (u32)g_height * sizeof(u32);
        g_buffers[i].ptr = (u32 *)rsxMemalign(64, bytes);
        if (!g_buffers[i].ptr)
            return -7;
        if (rsxAddressToOffset(g_buffers[i].ptr, &g_buffers[i].offset) != 0)
            return -8;
        if (gcmSetDisplayBuffer(i, g_buffers[i].offset,
                                g_width * sizeof(u32), g_width, g_height) != 0)
            return -9;
        g_buffers[i].width = g_width;
        g_buffers[i].height = g_height;
        g_buffers[i].id = i;
    }

    return flip_buffer(MATRIX_BUFFERS - 1) ? 0 : -10;
}

static void rect(u32 *pixels, int x, int y, int w, int h, u32 color)
{
    int xx, yy;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > g_width) w = g_width - x;
    if (y + h > g_height) h = g_height - y;
    if (w <= 0 || h <= 0) return;
    for (yy = y; yy < y + h; ++yy)
        for (xx = x; xx < x + w; ++xx)
            pixels[yy * g_width + xx] = color;
}

static void draw_frame(MatrixBuffer *b, unsigned int frame, int loading)
{
    int x, y;
    int panel_w = (g_width * 3) / 4;
    int panel_h = (g_height * 2) / 3;
    int left = (g_width - panel_w) / 2;
    int top = (g_height - panel_h) / 2;
    u32 *p = b->ptr;

    /* Deep navy background with a restrained animated accent. */
    for (y = 0; y < g_height; ++y) {
        u32 shade = (u32)(8 + (y * 8 / g_height));
        u32 color = (shade << 16) | (shade << 8) | (shade + 12);
        for (x = 0; x < g_width; ++x)
            p[y * g_width + x] = color;
    }

    rect(p, 0, 0, g_width, 7, 0x0017A9C8);
    rect(p, 0, g_height - 7, g_width, 7, 0x0017A9C8);
    rect(p, left, top, panel_w, panel_h, 0x00121D30);
    rect(p, left, top, panel_w, 4, 0x0027C5E8);

    /* MATRIX mark: equalizer bars and a central audio waveform motif. */
    for (x = 0; x < 9; ++x) {
        int bar_h = 28 + ((x * 19 + (int)(frame % 31)) % 90);
        rect(p, left + 45 + x * 24, top + 70 + (110 - bar_h),
             12, bar_h, 0x0027C5E8);
    }
    rect(p, left + 320, top + 92, panel_w - 365, 5, 0x00E6F4FA);
    rect(p, left + 320, top + 108, panel_w - 430, 4, 0x007A91A8);
    rect(p, left + 320, top + 124, panel_w - 390, 4, 0x007A91A8);

    /* Three visible subsystem panels; capabilities are intentionally not
       advertised as connected until real backends exist. */
    {
        int row_y = top + panel_h - 145;
        int row_w = (panel_w - 100) / 3;
        int i;
        for (i = 0; i < 3; ++i) {
            int rx = left + 25 + i * (row_w + 12);
            rect(p, rx, row_y, row_w, 78, 0x001C2C42);
            rect(p, rx, row_y, row_w, 3, 0x004D718B);
            rect(p, rx + 14, row_y + 18, row_w - 28, 5, 0x00B8D4E4);
            rect(p, rx + 14, row_y + 34, row_w - 48, 4, 0x006B879C);
            rect(p, rx + 14, row_y + 51, 16, 10, 0x00D49A39);
        }
    }

    rect(p, left + 25, top + panel_h - 42, panel_w - 50, 2, 0x003A536B);
    if (loading) {
        int bar_w = panel_w - 120, bar_x = left + 60, bar_y = top + panel_h - 105;
        int fill = (bar_w * loading) / 100;
        rect(p, bar_x, bar_y, bar_w, 12, 0x0030445A);
        rect(p, bar_x, bar_y, fill, 12, 0x0027C5E8);
        rect(p, bar_x, bar_y + 18, bar_w, 2, 0x00506D83);
        rect(p, bar_x + ((int)(frame * 7) % (bar_w - 24)), bar_y - 5, 24, 3, 0x00E6F4FA);
    }
}

static void cleanup(void)
{
    int i;
    if (g_rsx) {
        gcmSetWaitFlip(g_rsx);
        for (i = 0; i < MATRIX_BUFFERS; ++i) {
            if (g_buffers[i].ptr) {
                rsxFree(g_buffers[i].ptr);
                g_buffers[i].ptr = NULL;
            }
        }
        rsxFinish(g_rsx, 1);
        g_rsx = NULL;
    }
    if (g_host_addr) {
        free(g_host_addr);
        g_host_addr = NULL;
    }
    ioPadEnd();
    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
}

int main(int argc, char **argv)
{
    padInfo padinfo;
    padData paddata;
    unsigned int frame = 0;
    int i;
    int loading_frames = 150;

    (void)argc;
    (void)argv;

    memset(g_buffers, 0, sizeof(g_buffers));

    if (sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL) != SYSUTIL_OK)
        return 1;
    atexit(cleanup);

    if (ioPadInit(7) != 0)
        return 2;

    if (init_video() != 0)
        return 3;

    while (!g_exit_requested) {
        ioPadGetInfo(&padinfo);
        for (i = 0; i < MAX_PADS; ++i) {
            if (padinfo.status[i]) {
                if (ioPadGetData(i, &paddata) == 0 && paddata.BTN_CROSS) {
                    g_exit_requested = 1;
                    break;
                }
            }
        }

        wait_flip();
        {
            int loading = 0;
            if (loading_frames > 0) {
                loading = ((150 - loading_frames) * 100) / 150;
                --loading_frames;
                if (loading_frames == 0) loading = 100;
            }
            draw_frame(&g_buffers[g_current], frame++, loading);
        }
        if (!flip_buffer(g_buffers[g_current].id)) break;
        g_current = (g_current + 1) % MATRIX_BUFFERS;
        sysUtilCheckCallback();
    }

    return 0;
}
