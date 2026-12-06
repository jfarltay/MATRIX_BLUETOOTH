/*
 * MATRIX BLUETOOTH ENGINE — stable multi-page diagnostic shell
 * APPID: MTXBT001
 *
 * Update 1: stable event loop and navigable status pages.
 * Bluetooth / USB streaming / microphone / game routing remain unimplemented.
 */
#include <ppu-types.h>
#include <sysutil/sysutil.h>
#include <sysutil/msg.h>
#include <sys/process.h>
#include <unistd.h>

static volatile int g_done = 0;
static volatile int g_dialog_closed = 0;
static volatile int g_dialog_open = 0;
static unsigned int g_page = 0;

static const char *const pages[] = {
    "MATRIX BLUETOOTH ENGINE  |  UPDATE 1\n"
    "----------------------------------\n"
    "AR: لوحة التحكم الرئيسية\n"
    "الحالة: واجهة تشخيص قيد التطوير\n"
    "Bluetooth: لم يتم تفعيل الاتصال بعد\n"
    "USB Audio: لم يتم تفعيل البث بعد\n"
    "Game Audio: غير مفعل\n"
    "Microphone: غير مفعل\n"
    "\n"
    "EN: MAIN DASHBOARD\n"
    "This is a diagnostic shell, not an audio driver.\n"
    "Press OK to view the next panel.",

    "MATRIX BLUETOOTH ENGINE  |  DEVICES\n"
    "----------------------------------\n"
    "AR: الأجهزة\n"
    "لا توجد قائمة أجهزة مؤكدة حالياً.\n"
    "لن نعرض سماعة على أنها متصلة دون تأكيد من النظام.\n"
    "\n"
    "EN: DEVICE STATUS\n"
    "Bluetooth discovery: NOT IMPLEMENTED\n"
    "USB audio enumeration: NOT IMPLEMENTED\n"
    "Pairing / connection: NOT IMPLEMENTED\n"
    "\n"
    "Press OK for audio status.",

    "MATRIX BLUETOOTH ENGINE  |  AUDIO\n"
    "----------------------------------\n"
    "AR: إعدادات الصوت\n"
    "مسار ستيريو عالي الجودة: غير متاح بعد\n"
    "تحويل صوت الألعاب: غير منفذ\n"
    "الميكروفون: يحتاج اختباراً مستقلاً\n"
    "\n"
    "EN: AUDIO STATUS\n"
    "A2DP / USB playback / capture: NOT IMPLEMENTED\n"
    "No firmware modifications are performed.\n"
    "\n"
    "Press OK for compatibility.",

    "MATRIX BLUETOOTH ENGINE  |  COMPATIBILITY\n"
    "----------------------------------------\n"
    "AR: التوافق والاستعادة\n"
    "CFW: يحتاج اختباراً على الجهاز الفعلي.\n"
    "HFW: يتطلب HEN لتشغيل Homebrew.\n"
    "لا توجد تعديلات LV1/LV2 أو offsets عشوائية.\n"
    "\n"
    "EN: COMPATIBILITY\n"
    "Unsupported firmware is not modified.\n"
    "No universal headset/game support is claimed.\n"
    "\n"
    "Press OK to return to the dashboard."
};

#define PAGE_COUNT (sizeof(pages) / sizeof(pages[0]))

static void dialog_callback(msgButton button, void *userdata)
{
    (void)button;
    (void)userdata;
    g_dialog_open = 0;
    g_dialog_closed = 1;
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

    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL);

    while (!g_done) {
        sysUtilCheckCallback();

        if (g_dialog_closed) {
            g_dialog_closed = 0;
            g_page = (g_page + 1U) % PAGE_COUNT;
        }

        if (!g_done && !g_dialog_open) {
            s32 result = msgDialogOpen2(
                MSG_DIALOG_NORMAL | MSG_DIALOG_BTN_TYPE_OK,
                pages[g_page], dialog_callback, NULL, NULL);
            if (result < 0) {
                g_done = 1;
            } else {
                g_dialog_open = 1;
            }
        }

        usleep(1000);
    }

    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    sysProcessExit(0);
    return 0;
}
