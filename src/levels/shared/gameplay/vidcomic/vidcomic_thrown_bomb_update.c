#include "common.h"

/* localdecomp:start func_L32_0034D748 */
#include "vu0.h"

typedef struct {
    s32 x0;
    f32 x4;
    s32 x8;
    f32 xC;
    s32 x10;
    s32 x14;
} V_34D748;

extern u8 D_001A30B0[];
extern u8 *D_001A71A0[];
extern u8 *D_L32_001EDA00[];
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038CAD0(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L32_0034DB98(u8 *);
extern void func_003C2880(void *);

/* Update of a thrown or rolling explosive in a vidcomic level (probably). State 0 spins it,
   slides it along its heading and drops it onto the ground until its timer runs out, it falls
   below the kill height or it hits something; state 2 lets it fall freely. On any of those it
   explodes and is removed. */
void func_L32_0034D748(u8 *moby) {
    V_34D748 *pvars = *(V_34D748 **)(moby + 0x68);
    vu0_v4 step;
    u8 *hit;
    u8 *air_hit;
    u8 *attacker;
    u8 *other;
    u8 *sound;
    s32 sound_slot;
    s32 count;
    s32 i;
    f32 ground_z;
    f32 radius;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), -0.13962635f);
        sound_slot = pvars->x10;
        if (sound_slot == -1 || (sound = D_001A30B0 + (sound_slot << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            pvars->x10 = func_003A52A0(0, 4, moby);
        }
        step.x = func_0038D098(*(f32 *)(moby + 0xF8)) * -0.14000001f;
        step.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * -0.14000001f;
        step.z = 0.0f;
        vec_add_ab(moby + 0x10, moby + 0x10, &step);
        pvars->x8++;
        if (func_0038CAD0(pvars) != 0) {
            goto die;
        }
        if (*(f32 *)(moby + 0x18) < pvars->xC) {
            goto die;
        }
        hit = func_L01_00447490(moby, 0x10000, 0);
        if (hit != 0 && (attacker = *(u8 **)(hit + 0x20)) != 0 &&
            (attacker == D_001A71A0[0] || *(s16 *)(attacker + 0xAA) == 0x13A1 || *(s16 *)(attacker + 0xAA) == 0x18F5)) {
            if (attacker == 0) {
                goto die;
            }
            if (*(s16 *)(attacker + 0xAA) == 0x18F5 && pvars->x14 == 0) {
                pvars->x14 = 1;
                func_003A52A0(3, 0, moby);
            }
            other = *(u8 **)(hit + 0x20);
            if (other == 0 || *(s16 *)(other + 0xAA) != 0x13A1) {
                goto die;
            }
            pvars->x0 = 6;
        }
        moby[0xA8] = 0xFF;
        if (pvars->x8 >= 9 && func_L01_003FB640(moby + 0x10, 2, 0, 0.7f) != 0) {
            pvars->x0 = 0;
            goto die;
        }
        count = func_003D4D00(moby + 0x10, 0, moby, 0, 0.7f);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (D_L32_001EDA00[i] == D_001A71A0[0]) {
                    goto die;
                }
            }
        }
        ground_z = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        pvars->x4 -= 0.012f;
        ground_z += 0.75f;
        *(f32 *)(moby + 0x18) += pvars->x4;
        if (*(f32 *)(moby + 0x18) <= ground_z) {
            *(f32 *)(moby + 0x18) = ground_z;
            pvars->x4 = 0.0f;
        }
        break;
    case 1:
        break;
    case 2:
        radius = 0.3f;
        if (pvars->x8 == 0) {
            func_003A52A0(2, 0, moby);
        }
        pvars->x8++;
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), -0.19896755f);
        pvars->x4 -= 0.006f;
        *(f32 *)(moby + 0x18) += pvars->x4;
        air_hit = func_L01_00447490(moby, 0x10000, 0);
        if (air_hit != 0) {
            other = *(u8 **)(air_hit + 0x20);
            if (other != 0 && *(s16 *)(other + 0xAA) == 0x18F5 && pvars->x14 == 0) {
                pvars->x14 = 1;
                func_003A52A0(3, 0, moby);
            }
            goto die;
        }
        if (pvars->x8 >= 9 && func_L01_003FB640(moby + 0x10, 2, 0, 0.25f) != 0) {
        die:
            func_L32_0034DB98(moby);
            func_003C2880(moby);
            return;
        }
        count = func_003D4D00(moby + 0x10, 0, moby, 0, radius - 0.05f);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (D_L32_001EDA00[i] == D_001A71A0[0]) {
                    goto die;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L32_0034D748 */

/* localdecomp:start func_L32_0034DB98 */
extern u8 D_L32_001D66B0[8];
__asm__(".extern D_L32_001D66B0, 16");
extern void func_003A4F28(s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Explodes the moby: stops its looping sound, plays the explosion sound, throws debris, spawns
   an explosion sized by the moby's scale and its state, and removes it. */
void func_L32_0034DB98(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 sound_slot = pvars[4];
    s32 count;
    s32 state;
    s32 not_falling;
    f32 size_ratio;
    f32 explosion_size;

    if (sound_slot != -1) {
        u8 *e = D_001A30B0 + (sound_slot << 7);
        if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
            func_003A4F28(sound_slot);
        }
    }
    do {
        pvars[4] = -1;
        func_003A52A0(1, 0, moby);
        func_L01_00451FE0(moby, 0x1F, D_L32_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        count = 20;
        size_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        state = moby[0x20];
        not_falling = state != 2;
        explosion_size = size_ratio + size_ratio;
        if (state == 2) {
            explosion_size = size_ratio * 1.1f;
        } else if (pvars[0] == 0) {
            explosion_size = size_ratio;
        }
        func_L01_003303B8(moby + 0x10, not_falling, 25, count, count, count, 45, 0, size_ratio * 0.57f, 0.0f, (f32)count, explosion_size,
                          1, 1, 0, 0, 0, 1, 0x30001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
    } while (0);
}
/* localdecomp:end func_L32_0034DB98 */
