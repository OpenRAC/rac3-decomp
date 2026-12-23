#include "common.h"

/* localdecomp:start func_L01_004CD620 */
/* Stores a value at +0x2C of a widget. */
void func_L01_004CD620(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 0x2C) = value;
}
/* localdecomp:end func_L01_004CD620 */
