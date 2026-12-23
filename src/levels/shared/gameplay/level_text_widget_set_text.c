#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004CD398 */
/* Stores a value at +0x38 of a widget; callers pass a text buffer to some widgets. */
void level_text_widget_set_text(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 0x38) = value;
}
/* localdecomp:end func_L01_004CD398 */
