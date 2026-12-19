#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0019AE90 */
/* Byte options of the block D_00241648 (reset by func_0019AE60) that a game
 * mode turns on or off. Declared without a size, so -G8 leaves them out of
 * the small data. The order of the stores is the one that schedules like
 * retail: the last store of 1 moves first. */
extern s8 D_0024164C[];
extern s8 D_0024164D[];
extern s8 D_0024164E[];
extern s8 D_0024164F[];
extern s8 D_00241650[];
extern s8 D_00241651[];
extern s8 D_00241652[];
extern s8 D_00241653[];
extern s8 D_00241654[];
extern void func_0019AE60(void);

void func_0019AE90(s32 mode) {
    func_0019AE60();
    switch (mode) {
    case 0:
        D_00241650[0] = 1;
        D_0024164F[0] = 1;
        D_00241653[0] = 1;
        D_00241654[0] = 1;
        D_0024164E[0] = 0;
        break;
    case 1:
        D_00241650[0] = 1;
        D_00241654[0] = 0;
        D_0024164E[0] = 0;
        break;
    case 2:
        D_00241650[0] = 0;
        D_0024164F[0] = 0;
        D_00241653[0] = 0;
        D_00241654[0] = 0;
        D_0024164E[0] = 0;
        D_00241651[0] = 1;
        D_0024164C[0] = 0;
        D_0024164D[0] = 0;
        D_00241652[0] = 1;
        break;
    default:
        __asm__ __volatile__(".set push\n\t.set noreorder\n\tbreak 0\n\tnop\n\t.set pop");
    }
}
/* localdecomp:end func_0019AE90 */
