#include "common.h"

/* localdecomp:start func_L35_003A5F00 */
typedef struct {
    u8 pad0[0x31];
    u8 active;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0xCA];
} S_003A5F00;
extern S_003A5F00 *D_L35_001DF89C;
extern u8 *D_L35_001DF980;
__asm__(".extern D_L35_001DF980, 4");
extern s32 D_L35_0021D880[];
extern void func_L01_004450F0(void *, s32, s32);

/* Initializes the rising hazard: scales its four rise speeds by 0.02, sets the start height,
   activates the linked moby, resolves its linked cuboid and second table entry, and moves to
   state 1. */
void func_L35_003A5F00(u8 *moby) {
    u8 *pvars;
    f32 *speed;
    s32 i;
    S_003A5F00 *linked_moby;
    f32 start_height;

    moby[0x30] = 0xFF;
    pvars = *(u8 **)(moby + 0x68);
    *(s16 *)(moby + 0x32) = 0;
    speed = (f32 *)(pvars + 0x10);
    for (i = 3; i >= 0; i--) {
        *speed = *speed * 0.020000001f;
        speed++;
    }
    start_height = *(f32 *)(pvars + 0x54);
    linked_moby = &D_L35_001DF89C[*(s32 *)(pvars + 0x6C)];
    *(f32 *)(pvars + 0x48) = start_height;
    *(s32 *)(pvars + 0x58) = 0;
    linked_moby->active = 1;
    linked_moby->flags &= ~1;
    if (*(s32 *)(pvars + 0x5C) != -1) {
        *(u8 **)(pvars + 0x60) = D_L35_001DF980 + *(s32 *)(pvars + 0x5C) * 0x80;
    }
    if (*(s32 *)(pvars + 0x64) != -1) {
        *(s32 *)(pvars + 0x68) = D_L35_0021D880[*(s32 *)(pvars + 0x64)];
    }
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L35_003A5F00 */
