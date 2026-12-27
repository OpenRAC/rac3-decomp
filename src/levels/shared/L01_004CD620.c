#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} WidgetView;


/* localdecomp:start func_L01_004CD620 */
/* Stores a value of a widget. */
void func_L01_004CD620(WidgetView *widget, s32 value) {
    widget->unk_2C = value;
}
/* localdecomp:end func_L01_004CD620 */
