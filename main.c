/*
 * MATRIX BLUETOOTH ENGINE — bilingual PS3 Homebrew starter
 * APPID: MTXBT001
 *
 * This is a safe diagnostic shell. Audio transports and game-audio routing
 * remain unavailable until a verified PS3 backend is implemented.
 */
#include <ppu-types.h>
#include <sysutil/sysutil.h>
#include <sys/process.h>

/* cellMsgDialog is exported by the PS3 system utility module. */
typedef void (*MatrixDialogCallback)(s32 button_type, void *userdata);
extern s32 cellMsgDialogOpen2(u32 type, const char *message,
                              MatrixDialogCallback callback,
                              void *userdata, void *ext_param);

#define MATRIX_DIALOG_NORMAL 0
#define MATRIX_DIALOG_BUTTON_OK 1

static volatile int g_done = 0;

static void dialog_callback(s32 button_type, void *userdata)
{
    (void)button_type;
    (void)userdata;
    g_done = 1;
}

static void exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        g_done = 1;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    static const char message[] =
        "MATRIX BLUETOOTH ENGINE  |  v0.1 DEV\n"
        "------------------------------------\n"
        "AR: مركز تشخيص الصوت\n"
        "حالة البلوتوث: غير منفذ بعد\n"
        "صوت USB: غير منفذ بعد\n"
        "صوت الألعاب: غير مفعل\n"
        "الميكروفون: غير منفذ بعد\n"
        "\n"
        "EN: AUDIO DIAGNOSTICS\n"
        "Bluetooth backend: NOT IMPLEMENTED\n"
        "USB audio: NOT IMPLEMENTED\n"
        "Game audio routing: INACTIVE\n"
        "Microphone: NOT IMPLEMENTED\n"
        "\n"
        "No LV1/LV2 or firmware patches are applied.\n"
        "This build is a bilingual diagnostic shell, not a finished audio driver.";

    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL);
    cellMsgDialogOpen2(MATRIX_DIALOG_NORMAL, message,
                       dialog_callback, NULL, NULL);

    while (!g_done)
        sysUtilCheckCallback();

    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    sysProcessExit(0);
    return 0;
}
