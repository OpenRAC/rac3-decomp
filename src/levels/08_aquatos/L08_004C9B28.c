#include "common.h"

/* localdecomp:start func_L08_004C9B28 */
extern u8 D_1A4BE0[];
extern s32 D_00142668[];
extern u8 D_00142CAD[];
extern void func_0038CBA0(void *, s32);
extern void func_L01_004DFEA0(s32);
extern s32 func_L08_004DD0C0(s32, s32);

/* Rebuilds the hero's ground material flags at +0x1470 from the material under him: slower
   walking, wading in water, puddles, and damage with a knockback action on material 0x11. */
void func_L08_004C9B28(void)
{
    u8 *hero = D_1A4BE0;
    s16 material = *(s16 *)(hero + 0x1470);
    u8 saved_byte = *(u8 *)(hero + 0x147F);
    func_0038CBA0(hero + 0x1470, 16);
    *(u8 *)(hero + 0x147F) = saved_byte;
    *(s16 *)(hero + 0x1470) = material;
    *(u8 *)(hero + 0x25EA) = 0;
    *(s16 *)(hero + 0x368) = 0;
    if (*(u8 *)(hero + 0x25EE) != 0)
        return;
    if (*(s32 *)(hero + 0x360) != 0) {
        if (material == -1)
            return;
    } else {
        if (material == -1)
            return;
    }
    if (material == 2 || material == 0x11 || material == 0x12) {
        u8 *m = D_1A4BE0;
        if (*(s16 *)(m + 0x1DE) == 0 && (*(s16 *)(m + 0x36C) == 0 || *(f32 *)(m + 0x33C) < 2.5f)) {
            *(u8 *)(m + 0x1479) = 1;
            if (*(u8 *)(m + 0x25E4) == 0 && D_00142CAD[0] != 0)
                *(s16 *)(m + 0x368) = 1;
        }
    }
    if (material == 0x11) {
        u8 *h = D_1A4BE0;
        if (*(s16 *)(h + 0x1DC) == 0 && *(s16 *)(h + 0x36C) == 0) {
            if (*(s32 *)(h + 0x25CC) != 7) {
                func_L01_004DFEA0(D_00142668[0] / 8);
                *(s16 *)(h + 0x1DC) = 0x4B;
                func_L08_004DD0C0(0xB1, 1);
            }
        }
    }
    if (material == 0xE) {
        u8 *h = D_1A4BE0;
        *(u8 *)(h + 0x1476) = 1;
        *(f32 *)(h + 0x2848) = 0.2f;
        *(f32 *)(h + 0x350) = *(f32 *)(h + 0x338) + 0.2f;
    }
    if (material == 0) {
        f32 depth;
        u8 *h = D_1A4BE0;
        depth = *(f32 *)(h + 0x350) - *(f32 *)(h + 0x338);
        *(f32 *)(h + 0x2848) = depth;
        if (depth < 0.85f && depth > 0.25f)
            *(u8 *)(h + 0x25EA) = 1;
        h = D_1A4BE0;
        *(u8 *)(h + 0x1476) = 1;
    }
    if (material == 8 || material == 0x12) {
        u8 *h = D_1A4BE0;
        *(u8 *)(h + 0x147C) = 1;
    }
    if (material == 0xC) {
        u8 *h = D_1A4BE0;
        *(u8 *)(h + 0x147C) = 1;
    }
}
/* localdecomp:end func_L08_004C9B28 */
