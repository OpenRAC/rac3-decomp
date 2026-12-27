#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00699668 */
typedef struct MpMessageBoxTextWidget MpMessageBoxTextWidget;
typedef struct {
    char _p0[0xB8];
    void (*unk_B8)(MpMessageBoxTextWidget *menu);
} MpMessageBoxTextWidgetMethods;
struct MpMessageBoxTextWidget {
    char _p0[0x60];
    MpMessageBoxTextWidgetMethods *unk_60;
};
typedef struct {
    char _p0[0x110];
    MpMessageBoxTextWidget *text_widget;
} MpMessageBoxScreen;

/* From rac4-decomp's func_L00_0071AB38 It is how mp_menu_message_box passes the message text. */
void mp_message_box_set_text(MpMessageBoxScreen *menu) {
    MpMessageBoxTextWidget *text_widget = menu->text_widget;
    text_widget->unk_60->unk_B8(text_widget);
}
/* localdecomp:end func_L39_00699668 */
