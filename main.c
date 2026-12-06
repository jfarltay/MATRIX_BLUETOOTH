/*
 * MATRIX BLUETOOTH ENGINE — bilingual PS3 Homebrew diagnostic shell
 * APPID: MTXBT001
 * Audio transport/game routing is not implemented in this build.
 */
#include <ppu-types.h>
#include <sysutil/sysutil.h>
#include <sysutil/msg.h>
#include <sys/process.h>

static volatile int g_done = 0;

static void dialog_callback(msgButton button, void *userdata)
{
    (void)button;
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
        "البلوتوث: غير منفذ بعد\n"
        "صوت USB: غير منفذ بعد\n"
        "صوت الألعاب: غير مفعل\n"
        "الميكروفون: غير منفذ بعد\n"
        "\n"
        "EN: AUDIO DIAGNOSTICS\n"
        "Bluetooth: NOT IMPLEMENTED\n"
        "USB audio: NOT IMPLEMENTED\n"
        "Game audio routing: INACTIVE\n"
        "Microphone: NOT IMPLEMENTED\n"
        "\n"
        "No firmware patches are applied.\n"
        "Diagnostic interface only; not an audio driver.";

    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL);
    msgDialogOpen2(MSG_DIALOG_NORMAL | MSG_DIALOG_BTN_TYPE_OK,
                   message, dialog_callback, NULL, NULL);

    while (!g_done)
        sysUtilCheckCallback();

    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    sysProcessExit(0);
    return 0;
}
