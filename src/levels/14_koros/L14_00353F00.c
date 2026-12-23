#include "common.h"

/* localdecomp:start func_L14_00353F00 */
extern u8 D_L14_002B4E60[];
extern u8 D_L14_001E2140[];
extern s32 *func_L01_0043B568(s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
/* Moby update: on the first frame calls the set-up function that class 0x194C exports, then
   rests with no collision and its sounds stopped. State 3 returns to rest after 500 frames.
   While drawn and within 24 units of the camera it probes the ground under it. */
void func_L14_00353F00(u8 *moby) {
    s32 *exports;
    s32 frames;
    switch (moby[0x20]) {
    case 0:
        exports = func_L01_0043B568(0x194C, 0, 4);
        if (exports != 0) {
            ((void (*)(void *, void *))exports[0])(moby, D_L14_002B4E60);
        }
        goto trans;
    case 3:
        frames = *(u16 *)(moby + 0x96) + 1;
        *(u16 *)(moby + 0x96) = frames;
        if ((u16)frames < 0x1F5) {
            break;
        }
    trans:
        func_L01_004450F0(moby, 1, -1);
    case 1:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        *(u16 *)(moby + 0x34) |= 2;
        break;
    case 2:
        break;
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L14_001E2140, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L14_00353F00 */
