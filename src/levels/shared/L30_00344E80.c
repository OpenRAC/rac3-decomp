#include "common.h"

/* localdecomp:start func_L30_00344E80 */
typedef struct {
    u8 pad_0[0x130];
    f32 position[4];        /* 0x130 */
    f32 start[4];           /* 0x140 */
    f32 end[4];             /* 0x150 */
    f32 progress;           /* 0x160 */
    f32 speed;              /* 0x164 */
    f32 pad_168[2];
    f32 acceleration;       /* 0x170 */
    f32 f174;               /* 0x174 */
    f32 max_speed;          /* 0x178 */
    u8 pad_17C[0x180 - 0x17C];
    s32 timer;              /* 0x180 */
    u8 pad_184[0x194 - 0x184];
    s32 side;               /* 0x194 */
    u8 pad_198[0x1A0 - 0x198];
    s32 sound;              /* 0x1A0 */
    u8 pad_1A4[0x1B5 - 0x1A4];
    u8 hero_on;             /* 0x1B5 */
    u8 b1B6;                /* 0x1B6 */
    u8 b1B7;                /* 0x1B7 */
} Vars_00344E80;

typedef struct {
    u8 pad_0[0x88];
    f32 z;                  /* 0x88 */
    u8 pad_8C[0x35C - 0x8C];
    u8 *p35C;               /* 0x35C */
    u8 pad_360[0x36E - 0x360];
    s16 h36E;               /* 0x36E */
} Hero_00344E80;

extern Hero_00344E80 D_1A4BE0;
extern u8 D_1A30B0[];
extern s32 D_L30_001DCE94;
extern s32 D_L30_001DCE98;
extern f32 D_L30_001DCF14;

extern s32 func_L01_004561B8(u8 *);
extern void func_L30_003434E8(u8 *);
extern f32 func_0038CF00(void *, void *);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L05_00328FF8(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L30_003435C0(u8 *);
extern void func_L30_00343798(u8 *, f32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);

/* Update of a platform that shuttles between its two end points. In state 0xB it keeps changing
   ends; after the hero has been off it for long enough it enters state 0xC and heads back to its
   rest end, or follows its progress when it is below the hero, until he boards again. Class
   0x19B9 and 0x1B16 also run a movement sound. */
void func_L30_00344E80(u8 *moby)
{
    Vars_00344E80 *pvars = *(Vars_00344E80 **)(moby + 0x68);
    u8 state = moby[0x20];
    s32 saved_side;
    f32 target_fraction;
    f32 fraction;
    u8 *sound_slot;

    switch (state) {
    case 0xB:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->b1B7 == 0) {
                pvars->side = (pvars->side + 1) % 2;
            }
            pvars->b1B7 = 0;
            pvars->hero_on = 1;
            pvars->timer = 0;
        }
        func_L30_003434E8(moby);
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            if ((pvars->side != 0 && func_0038CF00(pvars->position, pvars->end) <= 0.0f)
                || (pvars->side == 0 && func_0038CF00(pvars->position, pvars->start) <= 0.0f)) {
                if (pvars->sound != -1) {
                    sound_slot = D_1A30B0 + (pvars->sound << 7);
                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        func_003A4F28(pvars->sound);
                    }
                }
                pvars->sound = -1;
            } else {
                if (pvars->sound != -1) {
                    sound_slot = D_1A30B0 + (pvars->sound << 7);
                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        goto skip;
                    }
                }
                pvars->sound = func_003A52A0(0, 4, moby);
            }
        }
    skip:
        if (func_L05_00328FF8(moby) == 0) {
            if (pvars->hero_on != 0) {
                pvars->hero_on = 0;
                pvars->timer = 0;
            } else {
                pvars->timer++;
            }
            if (pvars->timer > D_L30_001DCE94) {
                pvars->b1B7 = 1;
                func_L01_004450F0(moby, 0xC, -1);
            }
        } else {
            if (pvars->hero_on == 0) {
                pvars->timer = 0;
                pvars->hero_on = 1;
            } else if ((pvars->side != 0 && func_0038CF00(pvars->position, pvars->end) <= 0.0f)
                       || (pvars->side == 0 && func_0038CF00(pvars->position, pvars->start) <= 0.0f)) {
                pvars->timer++;
            }
            if (pvars->timer > D_L30_001DCE98) {
                pvars->timer = 0;
                pvars->side = !pvars->side;
            }
        }
        break;
    case 0xC:
        if (pvars->b1B7 == 0 || pvars->b1B6 == 0xFF) {
            func_L30_003435C0(moby);
        } else {
            saved_side = pvars->side;
            pvars->side = pvars->b1B6;
            if (pvars->position[2] < D_1A4BE0.z - D_L30_001DCF14) {
                fraction = func_0038CF00(pvars->position, pvars->start);
                fraction = fraction / func_0038CF00(pvars->start, pvars->end);
                target_fraction = fraction;
                func_003C41A0(&target_fraction, &pvars->speed, fraction, pvars->acceleration, pvars->f174, pvars->max_speed);
                if (target_fraction > 1.0f) {
                    target_fraction = 1.0f;
                } else if (target_fraction < 0.0f) {
                    target_fraction = 0.0f;
                }
                func_L30_00343798(moby, target_fraction);
                pvars->side = saved_side;
            } else {
                func_L30_003434E8(moby);
                pvars->side = saved_side;
            }
        }
        if (D_1A4BE0.h36E == 0 && D_1A4BE0.p35C == moby) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    }
    if (*(s16 *)(moby + 0xAA) == 0x1B16) {
        if (moby[0x20] == 0xB && pvars->speed > 0.0f) {
            if (pvars->sound != -1) {
                sound_slot = D_1A30B0 + (pvars->sound << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    return;
                }
            }
            pvars->sound = func_003A52A0(0, 4, moby);
        } else if (moby[0x20] == 0xB && pvars->speed < 0.0f) {
            if (pvars->sound != -1) {
                sound_slot = D_1A30B0 + (pvars->sound << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    return;
                }
            }
            pvars->sound = func_003A52A0(1, 4, moby);
        } else {
            if (pvars->sound != -1) {
                sound_slot = D_1A30B0 + (pvars->sound << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(pvars->sound);
                }
            }
            pvars->sound = -1;
        }
    }
}
/* localdecomp:end func_L30_00344E80 */
