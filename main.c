/*
 * MATRIX BLUETOOTH ENGINE — conservative startup recovery build
 * APPID: MTXBT001
 *
 * Keep startup independent from RSX/GCM and avoid terminating the title
 * when a system dialog is dismissed. This is a launch diagnostic stage;
 * Bluetooth/USB audio backends are not enabled in this build.
 */
#include <ppu-types.h>
#include <sysutil/sysutil.h>
#include <sysutil/msg.h>
#include <stdlib.h>
#include <unistd.h>

static volatile int g_exit_requested = 0;
static volatile int g_dialog_finished = 0;

static const char g_message[] =
    "MATRIX BLUETOOTH ENGINE\n"
    "=======================\n"
    "\n"
    "Startup recovery test\n"
    "\n"
    "The title has started successfully.\n"
    "This build checks the launch and exit lifecycle.\n"
    "\n"
    "Bluetooth and USB audio are not enabled yet.\n"
    "\n"
    "Press X to close this diagnostic.";

static void dialog_callback(msgButton button, void *userdata)
{
    (void)button;
    (void)userdata;
    g_dialog_finished = 1;
}

static void exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        g_exit_requested = 1;
}

static void cleanup(void)
{
    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
}

int main(int argc, char **argv)
{
    s32 result;
    (void)argc;
    (void)argv;

    if (sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL) != SYSUTIL_OK)
        return 1;

    atexit(cleanup);

    result = msgDialogOpen2(
        MSG_DIALOG_NORMAL | MSG_DIALOG_BTN_TYPE_OK,
        g_message,
        dialog_callback,
        NULL,
        NULL
    );

    if (result != SYSUTIL_OK) {
        /* Keep the title alive even if the diagnostic overlay is unavailable. */
        while (!g_exit_requested) {
            sysUtilCheckCallback();
            usleep(10000);
        }
        return 0;
    }

    while (!g_exit_requested && !g_dialog_finished) {
        sysUtilCheckCallback();
        usleep(10000);
    }

    /*
     * A dismissed dialog is not an application exit request.
     * Keep a minimal idle loop so the title cannot fall back to XMB
     * merely because the diagnostic message was acknowledged.
     */
    while (!g_exit_requested) {
        sysUtilCheckCallback();
        usleep(10000);
    }

    return 0;
}
