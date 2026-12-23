#include "common.h"

/* localdecomp:start func_L01_00454370 */
extern s32 D_L01_001D673C;
extern void func_L01_00449088(void *a0, void *a1, s32 a2);
extern void func_L01_0044A030(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0, f32 f12);
extern void func_L01_00449BA8(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void func_L01_004495F0(void *a0, void *a1, s32 a2);
extern s32 func_L01_00454728(void *a0, u8 *a1);
extern s32 func_L01_00455550(void *a0, u8 *a1);

/* Runs one frame of the hit block that enemy_take_hit fills: applies the effect kind at +0x18
   and, for states 0 to 2, the knockback motion. Returns that motion's flags and ends the effect
   when bit 2 is set. */
s32 func_L01_00454370(void *moby, u8 *hit_block) {
    s32 flags = 0;
    if (hit_block[24] == 1 && hit_block[25] != 0) {
        func_L01_00449088(moby, hit_block + 128, hit_block[25]);
    }
    if (hit_block[24] == 2 && hit_block[25] != 0) {
        func_L01_0044A030(moby, hit_block + 128, hit_block[25], 0x4F804020, 10, 16, 94, 0, 0, 1.2f);
    }
    if (hit_block[24] == 3 && hit_block[25] != 0) {
        func_L01_00449BA8(moby, hit_block + 128, hit_block[25], 0x4F804020, 2, 3);
    }
    if (hit_block[24] == 4 && hit_block[25] != 0) {
        func_L01_004495F0(moby, hit_block + 128, hit_block[25]);
    }
    switch (hit_block[26]) {
    case 0:
    case 1:
    case 2:
        if (D_L01_001D673C == 0) {
            flags = func_L01_00454728(moby, hit_block);
        } else {
            flags = func_L01_00455550(moby, hit_block);
        }
        break;
    }
    if (flags & 2) {
        hit_block[24] = 0;
    }
    return flags;
}
/* localdecomp:end func_L01_00454370 */
