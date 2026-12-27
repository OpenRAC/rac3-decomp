#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} LevelTextWidgetSetTextWidget;


/* localdecomp:start func_L01_004CD398 */
/* Stores a value of a widget; callers pass a text buffer to some widgets. */
void level_text_widget_set_text(LevelTextWidgetSetTextWidget *widget, s32 value) {
    widget->unk_38 = value;
}
/* localdecomp:end func_L01_004CD398 */
