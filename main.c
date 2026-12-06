/*
 * MATRIX BLUETOOTH ENGINE — launch lifecycle diagnostic
 * APPID MTXBT001
 *
 * Keep the title process alive after the system dialog callback.
 * The dialog callback only reports that the dialog was dismissed; it
 * must NOT terminate the title. The PS3 exit event is the only normal
 * path that ends this process.
 */
#include <ppu-types.h>
#include <sysutil/sysutil.h>
#include <sysutil/msg.h>
#include <sys/process.h>
#include <unistd.h>

static volatile int g_exit_requested = 0;

static const char g_message[] =
    "MATRIX BLUETOOTH ENGINE\n"
    "=======================\n"
    "\n"
    "Launch stability diagnostic\n"
    "\n"
    "This build checks the PS3 title lifecycle.\n"
    "Bluetooth playback, USB audio routing and\n"
    "microphone support are not implemented yet.\n"
    "\n"
    "Press X / OK to dismiss this message.\n"
    "The application process should remain active.";

static void dialog_callback(msgButton button, void *userdata)
{
    (void)button;
    (void)userdata;
    /* Deliberately do not exit from a dialog callback. */
}

static void exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        g_exit_requested = 1;
}

int main(int argc, char **argv)
{
    s32 result;
    (void)argc;
    (void)argv;

    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL);

    result = msgDialogOpen2(
        MSG_DIALOG_NORMAL | MSG_DIALOG_BTN_TYPE_OK,
        g_message,
        dialog_callback,
        NULL,
        NULL
    );

    if (result < 0) {
        sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
        sysProcessExit(1);
        return 1;
    }

    /*
     * Do not use dialog completion as a process-exit condition.
     * Continue servicing system callbacks until the PS3 requests exit.
     */
    while (!g_exit_requested) {
        sysUtilCheckCallback();
        usleep(10000);
    }

    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    sysProcessExit(0);
    return 0;
}
