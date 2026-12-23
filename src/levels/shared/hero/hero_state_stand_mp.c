#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0064AA70 */
#include "vu0.h"

typedef int u128_0064AA70 __attribute__((mode(TI)));

typedef union HeroValueDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroValueDecodeBuffer;

typedef struct HeroVtable {
    u8 pad0[0x30];
    void (*fn30)(void *);
} HeroVtable;

typedef struct HeroStandMobyView {
    u8 pad0[0x41];
    u8 b41;
    u8 b42;
    u8 b43;
} HeroStandMobyView;

typedef struct MpStandSettingsView {
    u8 pad0[0xA4];
    u8 bA4[4];
} MpStandSettingsView;

extern MpStandSettingsView mp_player_settings;
extern u8 hero_value_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern s32 hero_walk_anim_start_keyframes;

extern s32 hero_stop_at_ledge_mp(void *, f32, f32, f32);
extern s32 hero_stand_fire_anim_start_mp(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_decay_momentum_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_wall_collide_mp(void *, s32);
extern void hero_slide_off_steep_mp(void *);

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static inline u32 Dec_0064AA70(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static inline s32 DecEq_0064AA70(u8 *handle, s32 value) {
    return Dec_0064AA70(handle) == value;
}

/* Returns whether the hero is in state 1 or 0x1D, or either flag at +0x24FE and +0x2500 is set. */
static inline s32 Busy_0064AA70(u8 *ratchet) {
    return DecEq_0064AA70(ratchet + 0x19E4, 1) || DecEq_0064AA70(ratchet + 0x19E4, 0x1D) ||
           ratchet[0x24FE] != 0 || ratchet[0x2500] != 0;
}

/* Decodes the protected float whose one-byte handle is at handle; an empty handle gives 0. */
static inline f32 DecF_0064AA70(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return buf.f[1];
}

/* Returns whether the protected float at handle equals value. */
static inline s32 DecFEq_0064AA70(u8 *handle, f32 value) {
    return DecF_0064AA70(handle) == value;
}

/* Decodes the protected 16-bit value whose one-byte handle is at handle (from the second,
   smaller table); an empty handle gives 0. */
static inline u16 Dec2_0064AA70(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* State handler for the standing and crouching states: faces the hero along the camera or stick,
   plays the turn-on-the-spot or idle animation, brakes to a stop (or accelerates in state 3) and
   moves the hero. */
void hero_state_stand_mp(u8 *ratchet) {
    f32 turn_rate;
    f32 deceleration;
    s32 sequence;
    s32 blend_frames;
    u8 busy;

    if (DecEq_0064AA70(ratchet + 0x19E7, 0x76) && DecEq_0064AA70(ratchet + 0x19E4, 0x90)) {
        (*(HeroVtable **)(ratchet + 0x14))->fn30(ratchet);
        return;
    }
    hero_stop_at_ledge_mp(ratchet, 3.7f, 0.0f, 0.35f);
    if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 0 ||
        ((busy = Busy_0064AA70(ratchet)) != 0 && (ratchet[0x1A0A] != 0 || ratchet[0x1A14] == 0))) {
        *(u128_0064AA70 *)(ratchet + 0xFC0) = *(u128_0064AA70 *)(ratchet + 0x11A0);
        *(f32 *)(ratchet + 0xFD0) = *(f32 *)(ratchet + 0x11E0);
    } else if (*(s16 *)(ratchet + 0x3E4) != 0) {
        *(u128_0064AA70 *)(ratchet + 0xFC0) = *(u128_0064AA70 *)(ratchet + 0x23C0);
        *(f32 *)(ratchet + 0xFD0) = *(f32 *)(ratchet + 0x23B8);
    } else {
        hero_stick_move_mp(ratchet, 0, 1.0f);
    }
    if (DecEq_0064AA70(ratchet + 0x19E4, 3)) {
        if (hero_stand_fire_anim_start_mp(ratchet) != 0) {
            return;
        }
    }
    if (ratchet[0x24FE] == 0 && *(s16 *)(ratchet + 0x320) == 0) {
        if (DecEq_0064AA70(ratchet + 0x19E4, 4) || DecEq_0064AA70(ratchet + 0x19E4, 1) ||
            DecEq_0064AA70(ratchet + 0x19E4, 0x1D) || ratchet[0x24FD] != 0) {
            if (DecEq_0064AA70(ratchet + 0x19E4, 4)) {
                hero_turn_towards_mp(ratchet, 0, 0.00288000028f, 0.100800008f, 0.139626354f);
            } else {
                hero_turn_towards_mp(ratchet, 0, 0.0532800034f, 0.187199995f, 0.244346097f);
            }
            turn_rate = *(f32 *)(ratchet + 0xFD4);
            if (0.00698131742f < fabs_asm(turn_rate)) {
                sequence = turn_rate < 0.0f;
                if (DecEq_0064AA70(ratchet + 0x19E4, 4) || ratchet[0x24FD] != 0) {
                    sequence += 14;
                } else {
                    sequence = 3;
                }
                if ((*(HeroStandMobyView **)(ratchet + 0x2524))->b43 != sequence &&
                    ((*(HeroStandMobyView **)(ratchet + 0x2524))->b43 != 40 || 21.0f <= *(f32 *)(ratchet + 0x628))) {
                    blend_frames = 7;
                    if (DecFEq_0064AA70(ratchet + 0x2476, 1.0f)) {
                        blend_frames = 10;
                    }
                    if (DecEq_0064AA70(ratchet + 0x19EA, 0x22) || DecEq_0064AA70(ratchet + 0x19E7, 0x22)) {
                        blend_frames = 12;
                    }
                    if (DecEq_0064AA70(ratchet + 0x19EA, 0x85) || DecEq_0064AA70(ratchet + 0x19E7, 0x85)) {
                        blend_frames = 12;
                    }
                    if (DecEq_0064AA70(ratchet + 0x19E7, 0x13)) {
                        blend_frames = 11;
                    }
                    if (DecEq_0064AA70(ratchet + 0x19EA, 6) || DecEq_0064AA70(ratchet + 0x19EA, 0x2C)) {
                        blend_frames = 15;
                    }
                    if (DecEq_0064AA70(ratchet + 0x19EB, 4) && ratchet[0x14AC] >= 5) {
                        blend_frames = 11;
                    }
                    if (sequence == 3) {
                        hero_anim_set_mp(ratchet, 3, hero_walk_anim_start_keyframes, 0, blend_frames);
                    } else {
                        hero_anim_set_mp(ratchet, sequence, 0, 0, blend_frames);
                    }
                    *(f32 *)(ratchet + 0x610) = fabs_asm(*(f32 *)(ratchet + 0xFD4)) * 5.0f / 6.0f / 0.0663225204f;
                    if (*(f32 *)(ratchet + 0x610) < 0.55f) {
                        *(f32 *)(ratchet + 0x610) = 0.55f;
                    }
                    if (2.5f < *(f32 *)(ratchet + 0x610)) {
                        *(f32 *)(ratchet + 0x610) = 2.5f;
                    }
                }
            } else if (turn_rate == 0.0f && ratchet[0x1A07] == 0) {
                if (DecEq_0064AA70(ratchet + 0x19E4, 4) || ratchet[0x24FD] != 0) {
                    sequence = 13;
                } else {
                    sequence = 0;
                }
                if ((*(HeroStandMobyView **)(ratchet + 0x2524))->b43 != sequence) {
                    hero_anim_set_mp(ratchet, sequence, 0, 0, 6.0f);
                }
            }
        }
    }
    *(s32 *)(ratchet + 0xFB0) = 0;
    if (DecEq_0064AA70(ratchet + 0x19E4, 3)) {
        f32 t = *(f32 *)(ratchet + 0x1AC) + 1.0f;
        HeroStandMobyView *an;
        if (1.0f < t) {
            t = 1.0f;
        }
        deceleration = t * 0.0108000003f;
        *(f32 *)(ratchet + 0x2484) = deceleration;
        an = *(HeroStandMobyView **)(ratchet + 0x2524);
        if (an->b42 == an->b43) {
            f32 q = *(f32 *)(ratchet + 0x1A4) / deceleration;
            if (4.0f < q && (f32)an->b41 < 5.5f) {
                hero_anim_speed_to_frame_mp(ratchet, 13.0f, q, 0.5f, -1.0f);
                if (1.1f < *(f32 *)(ratchet + 0x610)) {
                    *(f32 *)(ratchet + 0x610) = 1.1f;
                }
            } else if (6.5f < (f32)(*(HeroStandMobyView **)(ratchet + 0x2524))->b41) {
                *(f32 *)(ratchet + 0x610) = 1.0f;
            }
        }
    } else if (DecEq_0064AA70(ratchet + 0x19E4, 4) || ratchet[0x24FD] != 0) {
        deceleration = 0.0108000003f;
    } else {
        deceleration = 0.00708000083f;
    }
    hero_approach_speed_mp(ratchet, 0.0f, deceleration);
    qzero(ratchet + 0x120);
    hero_decay_momentum_mp(ratchet, deceleration);
    if (ratchet[0x377] != 0 && (Dec2_0064AA70(ratchet + 0x1A40) >> 14) & 1) {
        if (0.2f < *(f32 *)(ratchet + 0x2AC)) {
            hero_apply_gravity_mp(ratchet, ratchet + 0x120, ratchet + 0x150, 0.00879999995f);
            return;
        }
        hero_apply_gravity_mp(ratchet, ratchet + 0x120, ratchet + 0x120, 0.0216000006f);
        if (*(s32 *)(ratchet + 0x2CC) != 0) {
            *(u128_0064AA70 *)(ratchet + 0xA0) = *(u128_0064AA70 *)(ratchet + 0x260);
            *(f32 *)(ratchet + 0x2AC) = 0.0f;
            *(s16 *)(ratchet + 0x2DE) = 0;
        }
        return;
    }
    hero_wall_collide_mp(ratchet, 0);
    if (*(s16 *)(ratchet + 0x2DE) != 0) {
        hero_apply_gravity_mp(ratchet, ratchet + 0x120, ratchet + 0x160, 0.0100000007f);
        hero_slide_off_steep_mp(ratchet);
    } else {
        hero_apply_gravity_mp(ratchet, ratchet + 0x120, ratchet + 0x120, 0.0216000006f);
    }
}
/* localdecomp:end func_L39_0064AA70 */

/* localdecomp:start func_L39_0064BC28 */
#include "vu0.h"

typedef struct HeroWalkVector {
    f32 x, y, z, w;
} HeroWalkVector __attribute__((aligned(16)));

typedef struct HeroWalkView {
    u8 pad0[0x20 - 0x0];
    /* 0x20 */ HeroWalkVector q20;
    u8 pad30[0xA8 - 0x30];
    /* 0xA8 */ f32 fA8;
    u8 padAC[0xB8 - 0xAC];
    /* 0xB8 */ f32 fB8;
    u8 padBC[0x120 - 0xBC];
    /* 0x120 */ f32 f120;
    u8 pad124[0x160 - 0x124];
    /* 0x160 */ f32 f160;
    u8 pad164[0x1A4 - 0x164];
    /* 0x1A4 */ f32 f1A4;
    u8 pad1A8[0x2C0 - 0x1A8];
    /* 0x2C0 */ f32 f2C0;
    u8 pad2C4[0x2C8 - 0x2C4];
    /* 0x2C8 */ s32 w2C8;
    u8 pad2CC[0x2DE - 0x2CC];
    /* 0x2DE */ s16 h2DE;
    u8 pad2E0[0x324 - 0x2E0];
    /* 0x324 */ s32 w324;
    u8 pad328[0x33A - 0x328];
    /* 0x33A */ s16 h33A;
    u8 pad33C[0x3D0 - 0x33C];
    /* 0x3D0 */ HeroWalkVector q3D0;
    u8 pad3E0[0x3E4 - 0x3E0];
    /* 0x3E4 */ s16 h3E4;
    /* 0x3E6 */ u8 b3E6;
    u8 pad3E7[0x3E8 - 0x3E7];
    /* 0x3E8 */ f32 f3E8;
    u8 pad3EC[0x474 - 0x3EC];
    /* 0x474 */ s32 w474;
    /* 0x478 */ s32 w478;
    u8 pad47C[0xFB0 - 0x47C];
    /* 0xFB0 */ f32 fFB0;
    u8 padFB4[0xFC0 - 0xFB4];
    /* 0xFC0 */ HeroWalkVector qFC0;
    /* 0xFD0 */ f32 fFD0;
    u8 padFD4[0xFD8 - 0xFD4];
    /* 0xFD8 */ f32 fFD8;
    u8 padFDC[0x1310 - 0xFDC];
    /* 0x1310 */ s32 w1310;
    u8 pad1314[0x1410 - 0x1314];
    /* 0x1410 */ HeroWalkVector q1410;
    u8 pad1420[0x1428 - 0x1420];
    /* 0x1428 */ f32 f1428;
    /* 0x142C */ u8 b142C;
    u8 pad142D[0x142F - 0x142D];
    /* 0x142F */ u8 b142F;
    /* 0x1430 */ s32 w1430;
    u8 pad1434[0x15A0 - 0x1434];
    /* 0x15A0 */ HeroWalkVector q15A0;
    /* 0x15B0 */ f32 f15B0;
    u8 pad15B4[0x19E4 - 0x15B4];
    /* 0x19E4 */ u8 b19E4;
    /* 0x19E5 */ u8 b19E5;
    u8 pad19E6[0x1A05 - 0x19E6];
    /* 0x1A05 */ u8 b1A05;
    /* 0x1A06 */ u8 b1A06;
    u8 pad1A07[0x2468 - 0x1A07];
    /* 0x2468 */ f32 f2468;
    u8 pad246C[0x248C - 0x246C];
    /* 0x248C */ f32 f248C;
    u8 pad2490[0x2534 - 0x2490];
    /* 0x2534 */ s32 p2534;
} HeroWalkView;

typedef union HeroWalkDecodeBuffer {
    u8 b[16];
    u32 w[4];
} HeroWalkDecodeBuffer;

extern u8 hero_value_decode_table[];

extern void hero_water_wake_mp(u8 *state, s32 period, s32 threshold);
extern void hero_water_drips_mp(u8 *state, s32 period, s32 threshold);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 pad_stick_angle_back(s32, s32);
extern f32 angle_between(f32, f32);
extern void hero_stick_move_scaled_mp(void *);
extern void func_L31_004F3CA0_0064BC28(void *, f32, f32);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_strafe_update_mp(u8 *g);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_turn_mp(void *);
extern void hero_joint_lean_mp(void *);
extern void func_L30_004F4800_0064BC28(void *);
extern void hero_set_velocity_mp(u8 *self, f32 angle);
extern void hero_set_velocity_along_mp(void *, void *);
extern void hero_wall_collide_mp(void *, s32);
extern void hero_slide_off_steep_mp(void *);

/* reads a protected 32-bit value stored as an index byte at q */
static __inline__ u32 get_state_0064BC28(u8 *q) {
    u32 dec;

    if (*q == 0) {
        dec = 0;
    } else {
        HeroWalkDecodeBuffer buf;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        dec = b;
    }
    return dec;
}

/* State handler for walking: makes water effects, detects a sharp turn-around, turns and
   accelerates the hero according to the stick and camera mode, and moves him. */
void hero_state_walk_mp(HeroWalkView *ratchet) {
    s32 wet;
    f32 water_depth;
    f32 accel_scale;
    f32 accel;
    f32 decel;
    f32 turn;

    wet = 0;
    water_depth = ratchet->f2C0 - ratchet->fA8;
    if (ratchet->w2C8 != 0 && water_depth < 0.25f) {
        wet = 1;
    }
    if (water_depth < 0.5f || wet != 0) {
        if (0.020000001f < ratchet->f1A4) {
            hero_water_wake_mp((u8 *)ratchet, 0, 2);
        }
        if (0.010000001f < ratchet->f1A4) {
            hero_water_drips_mp((u8 *)ratchet, 2, 4);
        }
    }
    if (!((ratchet->h3E4 != 0 ||
         (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->p2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->b19E4) ^ 0x10) != 0)) {
        f32 x;

        if (ratchet->f1A4 < 0.034f) {
            ratchet->b142C = 1;
            if (2.0943952f < fabs_asm(ratchet->fFD8) && ratchet->f2468 == 1.0f) {
                ratchet->b142F = 1;
            }
        }
        x = pad_stick_angle_back(1, ratchet->p2534);
        if (1.9198622f < angle_between(x, pad_stick_angle_back(7, ratchet->p2534)) &&
            1.2217305f < fabs_asm(ratchet->fFD8) && ratchet->f2468 == 1.0f) {
            ratchet->b142F = 1;
            ratchet->b142C = 1;
        }
        if (fabs_asm(ratchet->fFD8) < 0.08726646f) {
            ratchet->b142C = 0;
        }
    }
    if (ratchet->w324 < 2 && 1.5707964f < fabs_asm(ratchet->fFD8) && ratchet->b3E6 != 0) {
        ratchet->b142F = 1;
        ratchet->b142C = 1;
    }
    if (ratchet->b142F != 0 && fabs_asm(ratchet->fFD8) < 0.06981317f) {
        ratchet->b142F = 0;
    }
    if (ratchet->f2468 < 0.2f) {
        if (ratchet->w1430 != 0) {
            ratchet->b142F = 1;
        }
        ratchet->qFC0 = ratchet->q1410;
        ratchet->fFD0 = ratchet->f1428;
        ratchet->fFB0 = 0.0f;
    } else {
        s32 v;

        hero_stick_move_scaled_mp(ratchet);
        v = -1;
        if (ratchet->w474 == 2) {
            v = ratchet->w478;
        }
        if (v == 10 && (ratchet->f248C == 1.0f || ratchet->w1430 != 0) && ratchet->b1A05 == 0) {
            ratchet->q1410 = ratchet->qFC0;
            ratchet->f1428 = ratchet->fFD0;
            ratchet->w1430 = 1;
        } else {
            ratchet->q1410 = ratchet->q20;
            ratchet->f1428 = ratchet->fB8;
        }
    }
    if (0.0f < ratchet->f15B0) {
        func_L31_004F3CA0_0064BC28(ratchet, 0.7f, 0.0f);
        {
            HeroWalkVector tmp;

            tmp = ratchet->q15A0;
            ratchet->fFB0 = ratchet->fFB0 + hero_forward_component_mp(ratchet, &tmp);
        }
        if (ratchet->fFB0 < 0.014f) {
            ratchet->fFB0 = 0.014f;
        }
        qzero(&ratchet->q15A0);
    }
    accel_scale = 1.0f;
    if (((ratchet->h3E4 != 0 ||
         (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->p2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->b19E4) ^ 0x10) != 0)) {
        hero_strafe_update_mp((u8 *)ratchet);
    } else {
        ratchet->f3E8 = ratchet->fB8;
        ratchet->q3D0 = ratchet->q20;
        if ((get_state_0064BC28(&ratchet->b19E5) ^ 1) == 0 && ratchet->b142F == 0 && ratchet->b1A05 == 0) {
            hero_turn_towards_mp(ratchet, 0, 0.053280003f, 0.1872f, 0.2443461f);
        } else {
            f32 a = fabs_asm(ratchet->fFD8);

            if (ratchet->f2468 < 0.9f || (ratchet->b1A05 != 0 && ratchet->b142F == 0)) {
                if (0.7853982f < a) {
                    accel_scale = 0.0f;
                }
            }
            hero_turn_mp(ratchet);
        }
    }
    hero_joint_lean_mp(ratchet);
    func_L30_004F4800_0064BC28(ratchet);
    if (ratchet->b142F != 0) {
        f32 lim = 0.14500001f - fabs_asm(ratchet->fFD8) * 0.11000001f / 3.1415927f;

        if (lim < 0.0f) {
            lim = 0.0f;
        }
        if (lim < ratchet->fFB0) {
            ratchet->fFB0 = lim;
        }
    }
    accel = accel_scale * 0.014800001f;
    decel = 0.012f;
    if (ratchet->b142F != 0) {
        f32 k = 2.6179938f - ratchet->fFD8;

        if (1.0f < k) {
            k = 1.0f;
        }
        if (k < 0.2f) {
            k = 0.2f;
        }
        ratchet->fFB0 = ratchet->fFB0 * k;
        decel = 0.0068000006f;
    }
    turn = fabs_asm(ratchet->fFD8);
    if (ratchet->f2468 < 0.75f && 0.61086524f < turn) {
        f32 k = 1.0f - turn * 0.4f;

        if (k < 0.0f) {
            k = 0.0f;
        }
        ratchet->fFB0 = ratchet->fFB0 * k;
    }
    hero_approach_speed_mp((u8 *)ratchet, accel, decel);
    if (ratchet->b142C != 0 || ((ratchet->h3E4 != 0 ||
         (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->p2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->b19E4) ^ 0x10) != 0)) {
        if (ratchet->b1A06 == 0) {
            hero_set_velocity_mp((u8 *)ratchet, ((ratchet->h3E4 != 0 ||
         (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->p2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->b19E4) ^ 0x10) != 0) ? ratchet->f3E8 : ratchet->fFD0);
        } else if (((ratchet->h3E4 != 0 ||
         (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->p2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->b19E4) ^ 0x10) != 0)) {
            hero_set_velocity_along_mp(ratchet, &ratchet->q3D0);
        } else {
            hero_set_velocity_along_mp(ratchet, &ratchet->qFC0);
        }
    } else {
        hero_set_velocity_mp((u8 *)ratchet, 99999.0f);
    }
    hero_wall_collide_mp(ratchet, 0);
    if (ratchet->h33A != 0) {
        hero_stop_at_ledge_mp(ratchet, 5.0f, 0.2f, 0.35f);
    }
    if (ratchet->h2DE != 0) {
        hero_apply_gravity_mp(ratchet, &ratchet->f120, &ratchet->f160, 0.010000001f);
        hero_slide_off_steep_mp(ratchet);
    } else {
        hero_apply_gravity_mp(ratchet, &ratchet->f120, &ratchet->f120, 0.0216f);
    }
}
/* localdecomp:end func_L39_0064BC28 */
