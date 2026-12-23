#include "common.h"

/* localdecomp:start func_L01_0041C828 */
typedef struct {
    u8 pad[16];
    void (*fn)(void *);
    u8 pad2[124];
} Entry_41A120;
extern Entry_41A120 D_L01_002E60D0[];
/* Runs the callback of the HUD widget slot given by the low four bits of a0, if it has one.
   Returns whether it ran. */
s32 func_L01_0041C828(s32 slot_flags) {
    Entry_41A120 *widget = &D_L01_002E60D0[slot_flags & 0xF];
    s32 ran = 0;
    if (widget != 0 && widget->fn != 0) {
        widget->fn(widget);
        ran = 1;
    }
    return ran;
}
/* localdecomp:end func_L01_0041C828 */
