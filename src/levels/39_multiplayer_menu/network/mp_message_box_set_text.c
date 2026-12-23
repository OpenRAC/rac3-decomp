#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00699668 */
/*
 * mp_message_box_set_text: Sets the text of the message box the message box screen (screen 11,
 * vtable `mp_message_box_screen_vtable`: the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes,
 * No, OK, Cancel, Retry and Disconnect, texts 0x102B to 0x102F and 0xF5F) (through the text
 * widget's vtable method +0xB8). It is how mp_menu_message_box passes the message text.
 */
typedef struct MpMessageBoxTextWidget MpMessageBoxTextWidget;
typedef struct {
    char _p0[0xB8];
    void (*fB8)(MpMessageBoxTextWidget *menu);
} MpMessageBoxTextWidgetMethods;
struct MpMessageBoxTextWidget {
    char _p0[0x60];
    MpMessageBoxTextWidgetMethods *f60;
};
typedef struct {
    char _p0[0x110];
    MpMessageBoxTextWidget *f110;
} MpMessageBoxScreen;

/* from rac4-decomp's func_L00_0071AB38 */
void mp_message_box_set_text(MpMessageBoxScreen *menu) {
    MpMessageBoxTextWidget *text_widget = menu->f110;
    text_widget->f60->fB8(text_widget);
}
/* localdecomp:end func_L39_00699668 */
