#include "common.h"

/* localdecomp:start func_L14_0035F9B0 */
extern void func_L01_004450F0(void *, int, int);

/* Shows a hidden moby: clears flag bits 0x41, restores bit 0x1000 and the collision from its
   class, and sets state 1. */
void func_L14_0035F9B0(char *moby)
{
    char *pclass = *(char **)(moby + 0x24);
    *(unsigned short *)(moby + 0x34) &= 0xFFBE;
    *(unsigned short *)(moby + 0x34) |= *(unsigned short *)(pclass + 0x44) & 0x1000;
    *(int *)(moby + 0x98) = *(int *)(pclass + 0x10);
    func_L01_004450F0(moby, 1, 5);
}
/* localdecomp:end func_L14_0035F9B0 */

/* localdecomp:start func_L14_0035FA00 */
void func_003C3A10(void *, s32, s32, s32);

/* Writes 2 to the word at pvar +0x2D0, probably telling the passenger to leave, and blends back
   to animation 0 if another one is playing. */
void func_L14_0035FA00(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x2D0) = 2;
    if ((*(u8 *)((u8 *)moby + 0x43)) != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L14_0035FA00 */
