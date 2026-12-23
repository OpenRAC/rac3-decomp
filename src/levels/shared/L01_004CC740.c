#include "common.h"

/* localdecomp:start func_L01_004CC740 */
extern s32 D_L01_001E11A0;
/* Returns the global word D_L01_001E11A0. */
s32 func_L01_004CC740(void) {
    return D_L01_001E11A0;
}
/* localdecomp:end func_L01_004CC740 */

/* localdecomp:start func_L01_004CC748 */
extern s32 func_L01_004CC748();

/* Returns a widget's first field, the pointer to its position (x, y). */
s32 func_L01_004CC748(void *widget) {
    return *(s32 *)((u8 *)widget + 0x0);
}
/* localdecomp:end func_L01_004CC748 */

/* localdecomp:start func_L01_004CC750 */
/* Returns the word at +4 of a widget, probably the pointer to its scale or opacity. */
s32 func_L01_004CC750(void *widget) {
    return *(s32 *)((u8 *)widget + 0x4);
}
/* localdecomp:end func_L01_004CC750 */

/* localdecomp:start func_L01_004CC758 */
/* Returns the word at +0xC of a widget, the pointer to its color. */
s32 func_L01_004CC758(void *widget) {
    return *(s32 *)((u8 *)widget + 0xC);
}
/* localdecomp:end func_L01_004CC758 */
