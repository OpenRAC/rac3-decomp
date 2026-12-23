#include "common.h"

/* localdecomp:start func_L03_0039B248 */
extern void func_L01_004450F0(u8 *o, s32 a, s32 b);

/* In state 0, zeroes the openness at pvars +8 and goes to state 4 (closed). */
void func_L03_0039B248(u8 *moby) {
    if (moby[32] == 0) {
        *(s32 *)(*(u8 **)(moby + 104) + 8) = 0;
        func_L01_004450F0(moby, 4, -1);
    }
}
/* localdecomp:end func_L03_0039B248 */

/* localdecomp:start func_L03_0039B280 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 *D_L03_001DFA80;
__asm__(".extern D_L03_001DFA80, 16");
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s16 *D_L03_0021C620[];
extern s32 D_L03_001DF9D8;
extern f32 func_0038CE68(void *, void *);
extern s32 func_00382380(void *, s32, s32);
typedef struct { s32 cuboid; s32 moby_group; u8 pad8[4]; u8 check_side; } S_39B280;
/* Returns 1 when the trigger cuboid at pvars +0 is occupied: by the hero, or by any moby of the
   group at pvars +4. With the byte at +0xC set, the hero being on the positive side of the
   cuboid's first axis also counts. */
s32 func_L03_0039B280(u8 *moby) {
    S_39B280 *pvars = *(S_39B280 **)(moby + 0x68);
    s16 *members;
    u8 *other;
    s32 cuboid;
    vu0_v4 hero_offset;
    cuboid = pvars->cuboid;
    if (cuboid == -1) return 0;
    if (pvars->check_side != 0) {
        vec_sub_ba(&hero_offset, D_001A4C60, moby + 0x10);
        if (0.0f < func_0038CE68(D_L03_001DFA80 + (cuboid << 7), &hero_offset)) return 1;
    }
    if (func_00382380(D_001A4C60, pvars->cuboid, 0) != 0) {
ret1:
        return 1;
    }
    if (pvars->moby_group == -1) return 0;
    members = D_L03_0021C620[pvars->moby_group];
    while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= D_L03_001DF9D8 && members != 0
           && (members[-1] >= 0 || members == D_L03_0021C620[pvars->moby_group])) {
        other = D_L03_001DF99C + ((*members & 0x7FFF) << 8);
        if (other == 0) return 0;
        if (func_00382380(other + 0x10, pvars->cuboid, 0) != 0) goto ret1;
        members++;
    }
    return 0;
}
/* localdecomp:end func_L03_0039B280 */
