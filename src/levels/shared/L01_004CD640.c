#include "common.h"

/* localdecomp:start func_L01_004CD640 */
/* Stores a value at +0x38 of a widget. */
void func_L01_004CD640(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 0x38) = value;
}
/* localdecomp:end func_L01_004CD640 */
