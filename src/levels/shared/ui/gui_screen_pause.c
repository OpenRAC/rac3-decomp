#include "common.h"

/* localdecomp:start func_L01_00516010 */
extern s32 func_L01_00516000_00516010(s32);
extern void func_003E6FF0(s32, s32);
/* If the screen is running (state 1), sets state 2, probably paused. Returns 1 when it did. */
s32 func_L01_00516010(s32 screen) {
    if (func_L01_00516000_00516010(screen) != 1) return 0;
    func_003E6FF0(screen, 2);
    return 1;
}
/* localdecomp:end func_L01_00516010 */

/* localdecomp:start func_L01_00516050 */
extern s32 func_L01_00516000_00516050(s32);
extern void func_003E6FF0(s32, s32);
/* If the screen is in state 2 (probably paused), sets it running again (state 1). Returns 1 when
   it did. */
s32 func_L01_00516050(s32 screen) {
    if (func_L01_00516000_00516050(screen) != 2) return 0;
    func_003E6FF0(screen, 1);
    return 1;
}
/* localdecomp:end func_L01_00516050 */

/* localdecomp:start func_L01_00516090 */
extern void func_003E6FF0_00516090(s32, s32);
extern void func_L01_00516090(void *p);
extern void func_L01_00516090(void *);


/* Stops a screen by setting its state to 0. */
void func_L01_00516090(void *screen) {
    ((void (*)(void *, s32))func_003E6FF0_00516090)(screen, 0);
}
/* localdecomp:end func_L01_00516090 */
