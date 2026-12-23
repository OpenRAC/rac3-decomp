#include "common.h"

/* localdecomp:start func_L05_00361940 */
extern void func_L01_004450F0(s32, s32, s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_0044F450(void *, void *);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);

/* Update of a moby with four attachments: on its first frame it builds their transforms, sets a
   byte on each and moves to state 1. While the moby is triggered it keeps the attachments
   placed. */
void func_L05_00361940(void *moby) {
    u8 *pvars;
    u8 *attachment_flag;
    s32 i;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        func_L01_0044ED88(moby, pvars, 4, -1, -1, *(s32 *)(pvars + 0x140), 7, 0);
        i = 3;
        attachment_flag = pvars + 0x13D;
        do {
            *attachment_flag = 1;
            i -= 1;
            attachment_flag -= 0x50;
        } while (i >= 0);
        func_L01_004450F0((s32) moby, 1, -1);
    }
    if (func_L01_00456250(moby)) {
        func_L01_0044F450(moby, pvars);
    }
}
/* localdecomp:end func_L05_00361940 */
