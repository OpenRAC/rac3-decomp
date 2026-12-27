#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} HudWidgetSetTintWidget;


/* localdecomp:start func_L01_004CD640 */
/* Stores a value of a widget. */
void hud_widget_set_tint(HudWidgetSetTintWidget *widget, s32 value) {
    widget->unk_38 = value;
}
/* localdecomp:end func_L01_004CD640 */
