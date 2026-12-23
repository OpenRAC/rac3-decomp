#include "common.h"

/* localdecomp:start func_L01_00516000 */
extern s32 func_L01_00516000();

/* Returns a GUI screen's state: its first word. */
s32 func_L01_00516000(void *screen) {
    return *(s32 *)((u8 *)screen + 0x0);
}
/* localdecomp:end func_L01_00516000 */
