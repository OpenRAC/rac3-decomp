#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_004D03F0 */
void draw_callback2_add(void *, s32);
extern u8 D_L19_004D0418[];

/* Queues func_L19_004D0418 as a one-frame draw callback with the given argument. */
void func_L19_004D03F0(s32 callback_arg) {
    draw_callback2_add(D_L19_004D0418, callback_arg);
}
/* localdecomp:end func_L19_004D03F0 */
