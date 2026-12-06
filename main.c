/*
 * MATRIX BLUETOOTH ENGINE — conservative launch-stability build
 * APPID MTXBT001
 *
 * This build intentionally opens ONE system dialog only.
 * Re-opening dialogs from a polling loop caused unstable UI lifecycle
 * behavior on some console setups. Confirming the dialog exits cleanly.
 */
#include <ppu-types.h>
#include <sysutil/sysutil.h>
#include <sysutil/msg.h>
#include <sys/process.h>
#include <unistd.h>

static volatile int g_exit_requested = 0;
static volatile int g_dialog_finished = 0;

static const char g_message[] =
    "MATRIX BLUETOOTH ENGINE\n"
    "=======================\n"
    "\n"
    "AR: تم تشغيل واجهة التشخيص.\n"
    "هذا إصدار فحص أولي وليس محرك صوت مكتمل.\n"
    "\n"
    "Bluetooth: غير منفذ بعد\n"
    "USB Audio: غير منفذ بعد\n"
    "Game Audio Routing: غير منفذ بعد\n"
    "Microphone: غير منفذ بعد\n"
    "\n"
    "EN: Diagnostic launch test.\n"
    "Bluetooth / USB playback / game routing / mic\n"
    "are not implemented in this build.\n"
    "\n"
    "Press X / OK to close this test screen.";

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

    /* Keep the process alive while the one dialog is displayed. */
    while (!g_dialog_finished && !g_exit_requested) {
        sysUtilCheckCallback();
        usleep(10000);
    }

    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    sysProcessExit(0);
    return 0;
}
