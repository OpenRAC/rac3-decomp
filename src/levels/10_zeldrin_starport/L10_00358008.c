#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_00358008 */
extern u8 D_001A4C60[];
extern u8 *D_L10_001DF380[] __attribute__((section(".sdata")));
extern f32 func_0038CF00(void *, void *);

/* Says which end of the platform's run the hero is nearer: 1 the start, 0 the far end. The far
   end is the cuboid at pvars+0x90; with none, it is pvars+0xA0 above the moby and only heights
   are compared, and 2 is returned if that rise is zero. */
s32 func_L10_00358008(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 home_distance;
    f32 moby_z;
    f32 hero_z;
    f32 start_distance;
    f32 end_distance;
    s32 side;

    if (*(s32 *)(pvars + 0x90) != -1) {
        home_distance = func_0038CF00(D_001A4C60, pvars + 0x70);
        end_distance = func_0038CF00(D_001A4C60, D_L10_001DF380[0] + *(s32 *)(pvars + 0x90) * 0x80 + 0x30);
        start_distance = home_distance;
        side = 0;
        if (!(end_distance < start_distance)) {
            side = 1;
        }
        return side;
    }
    if (*(f32 *)(pvars + 0xA0) == 0.0f) {
        return 2;
    }
    moby_z = *(f32 *)(moby + 0x18);
    hero_z = *(f32 *)(D_001A4C60 + 8);
    start_distance = fabs_asm(hero_z - moby_z);
    end_distance = fabs_asm(hero_z - (moby_z + *(f32 *)(pvars + 0xA0)));
    side = 0;
    if (!(end_distance < start_distance)) {
        side = 1;
    }
    return side;
}
/* localdecomp:end func_L10_00358008 */

/* localdecomp:start func_L10_003580D8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3580D8;
typedef struct { u8 pad0[0x80]; u8 f80[8]; f32 f88; u8 pad8C[0x2D0]; u8 *f35C; s32 f360; u8 pad364[0xA]; s16 f36E; } G_3580D8;
extern G_3580D8 D_001A4BE0;
extern u8 D_001A30B0[];
extern u8 D_L10_001E1BC0[];
extern s32 func_L10_00358008(u8 *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern f32 func_0038D098(f32);
extern void func_L05_004512F8(void *, void *, void *, s32, f32);
extern s32 func_00382380(void *, s32, s32);
extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Update for a platform that travels between its starting pose and the cuboid at pvars+0x90. It
   leaves when its triggered bit is set, when the hero is nearer the other end, or after he has
   stood on it for 8 frames, and it records its motion each frame so that riders are carried. The
   return trip from the far end also waits for the moby group at pvars+0xA4 to be empty the first
   time, and pauses while the hero is in the cuboid at pvars+0x98 below it. */
void func_L10_003580D8(u8 *moby) {
    u8 *pvars;
    V4_3580D8 prev_position;
    V4_3580D8 prev_angles;
    V4_3580D8 movement;
    s32 t;
    u8 *slot;
    s32 sound_slot;
    s32 side;
    u8 hero_at_far_end;

    prev_position = *(V4_3580D8 *)(moby + 0x10);
    prev_angles = *(V4_3580D8 *)(moby + 0xF0);
    pvars = *(u8 **)(moby + 0x68);
    if (D_001A4BE0.f35C == moby && D_001A4BE0.f360 >= 2 && D_001A4BE0.f36E <= 0) {
        pvars[0x9F]++;
    } else if (D_001A4BE0.f35C != moby && pvars[0x9F] != 0) {
        pvars[0x9F]--;
    }
    if (pvars[0x9F] > 8) {
        pvars[0x9F] = 8;
    }
    /* States: 0 set up, 1 waiting at the start, 2 traveling out, 3 waiting at the far end, 4
       traveling back, 5 finished. */
    switch (moby[0x20]) {
    case 0:
        if (pvars == 0) {
            func_L01_004450F0(moby, 6, -1);
            return;
        }
        if (*(s32 *)(pvars + 0x90) == -1) {
            *(u16 *)(moby + 0x34) |= 2;
            func_L01_004450F0(moby, 6, -1);
            return;
        }
        pvars[0xA8] = 0;
        *(s32 *)(pvars + 0x6C) |= 1;
        *(V4_3580D8 *)(pvars + 0x70) = *(V4_3580D8 *)(moby + 0x10);
        *(V4_3580D8 *)(pvars + 0x80) = *(V4_3580D8 *)(moby + 0xF0);
        pvars[0x9E] = 0;
        if (pvars[0x9C] != 0) {
            *(V4_3580D8 *)(moby + 0x10) = *(V4_3580D8 *)(D_L10_001DF380[0] + 0x30 + (*(s32 *)(pvars + 0x90) << 7));
            *(V4_3580D8 *)(moby + 0xF0) = *(V4_3580D8 *)(D_L10_001DF380[0] + 0x70 + (*(s32 *)(pvars + 0x90) << 7));
            *(f32 *)(pvars + 0x8C) = 1.0f;
            func_L01_004450F0(moby, 3, -1);
        } else {
            *(f32 *)(pvars + 0x8C) = 0.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        hero_at_far_end = func_L10_00358008(moby) == 0;
        if (pvars[0x9E] == 0 && (func_L01_00456250(moby) != 0 || hero_at_far_end != 0 || pvars[0x9F] >= 8)) {
            pvars[0x9E] = 1;
            func_L01_004450F0(moby, 2, -1);
            break;
        }
        if (func_L01_00456250(moby) == 0 && pvars[0x9F] == 0) {
            pvars[0x9E] = 0;
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars[0xAA] != 0) {
                *(s32 *)(pvars + 0xAC) = func_003A52A0(pvars[0xA9], 4, moby);
            } else {
                func_003A52A0(pvars[0xA9], 0, moby);
            }
        }
        *(f32 *)(pvars + 0x8C) += 1.0f / ((*(f32 *)(pvars + 0x94) * 5.0f + 2.0f) / 6.0f);
        if (1.0f < *(f32 *)(pvars + 0x8C)) {
            *(f32 *)(pvars + 0x8C) = 1.0f;
        }
        func_L05_004512F8(moby, pvars + 0x70, pvars + 0x80, *(s32 *)(pvars + 0x90), (1.0f - func_0038D098(*(f32 *)(pvars + 0x8C) * 3.1415927f)) * 0.5f);
        if (1.0f <= *(f32 *)(pvars + 0x8C)) {
            if (pvars[0xAA] != 0) {
                sound_slot = *(s32 *)(pvars + 0xAC);
                if (sound_slot != -1) {
                    slot = D_001A30B0 + (sound_slot << 7);
                    if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                        func_003A4F28(sound_slot);
                    }
                }
                *(s32 *)(pvars + 0xAC) = -1;
            }
            *(f32 *)(pvars + 0x8C) = 1.0f;
            if (pvars[0x9D] != 0) {
                func_L01_004450F0(moby, 5, -1);
            } else {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 3:
        side = func_L10_00358008(moby);
        if (side == 1) {
            t = 1;
        } else {
            t = 0;
        }
        if ((pvars[0xA8] == 1 || func_L01_00445AD0(*(s32 *)(pvars + 0xA4), -1, 0) == 0) && pvars[0x9E] == 0 &&
            (func_L01_00456250(moby) != 0 || t != 0 || pvars[0x9F] >= 8)) {
            pvars[0x9E] = 1;
            pvars[0xA8] = 1;
            func_L01_004450F0(moby, 4, -1);
            break;
        }
        if (func_L01_00456250(moby) == 0 && pvars[0x9F] == 0) {
            pvars[0x9E] = 0;
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars[0xAA] != 0) {
                *(s32 *)(pvars + 0xAC) = func_003A52A0(pvars[0xA9], 4, moby);
            } else {
                func_003A52A0(pvars[0xA9], 0, moby);
            }
        }
        t = 0;
        if (*(s32 *)(pvars + 0x98) != -1 && D_001A4BE0.f88 < *(f32 *)(moby + 0x18)) {
            if (func_00382380(D_001A4BE0.f80, *(s32 *)(pvars + 0x98), 0) != 0 || func_00382380(D_L10_001E1BC0, *(s32 *)(pvars + 0x98), 0) != 0) {
                t = 1;
            }
        }
        if (t == 0) {
            *(f32 *)(pvars + 0x8C) -= 1.0f / ((*(f32 *)(pvars + 0x94) * 5.0f + 2.0f) / 6.0f);
            if (*(f32 *)(pvars + 0x8C) < 0.0f) {
                *(f32 *)(pvars + 0x8C) = 0.0f;
            }
            func_L05_004512F8(moby, pvars + 0x70, pvars + 0x80, *(s32 *)(pvars + 0x90), (1.0f - func_0038D098(*(f32 *)(pvars + 0x8C) * 3.1415927f)) * 0.5f);
        }
        if (*(f32 *)(pvars + 0x8C) <= 0.0f) {
            if (pvars[0xAA] != 0) {
                sound_slot = *(s32 *)(pvars + 0xAC);
                if (sound_slot != -1) {
                    slot = D_001A30B0 + (sound_slot << 7);
                    if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                        func_003A4F28(sound_slot);
                    }
                }
                *(s32 *)(pvars + 0xAC) = -1;
            }
            *(f32 *)(pvars + 0x8C) = 0.0f;
            if (pvars[0x9D] != 0) {
                func_L01_004450F0(moby, 5, -1);
            } else {
                func_L01_004450F0(moby, 1, -1);
            }
        }
        break;
    case 5:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
    if (moby[0x20] < 5) {
        vec_sub_ba(&movement, moby + 0x10, &prev_position);
        func_003C4DA8(pvars + 0x30, &movement, &prev_angles, moby + 0xF0);
    }
}
/* localdecomp:end func_L10_003580D8 */
