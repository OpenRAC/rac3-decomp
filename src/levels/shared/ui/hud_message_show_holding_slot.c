#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_0041D0B0);

/* localdecomp:start func_L01_0041D0F8 */
extern void func_L01_004366A0(void *, int);
extern s32 func_L01_00452560(int, int, int, int, int, int, int);
/* Passes a to func_L01_004366A0 with 1, then holds message slot 0 for one frame under owner 14
   with no text. */
void func_L01_0041D0F8(void *a)
{
    func_L01_004366A0(a, 1);
    func_L01_00452560(0, 14, 0, 1, 0, 0, 0);
}
/* localdecomp:end func_L01_0041D0F8 */

LINKER_REMNANT("asm/levels", func_L01_0041D138);
