#include "common.h"

/* localdecomp:start func_L01_004B0EE0 */
extern s16 D_0016C5A6[];

/* Asks the playing departure sequence to skip (sets the halfword at +0x26 of its state). */
void func_L01_004B0EE0(void) {
    D_0016C5A6[0] = 1;
}
/* localdecomp:end func_L01_004B0EE0 */
