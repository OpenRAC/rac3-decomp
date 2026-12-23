#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/variants/levels/24_insomniac_museum/vehicles/walker_thrower_pre_update.h"

/* declared by functions of L24_003519E8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L24_00354948 */
typedef struct {
    u8 p0[0x10]; u128_t q10; u8 p20[0x14]; u16 h34; u8 p36[0x74]; s16 hAA; u8 pAC[0x14];
    u128_t qC0; u128_t qD0; u128_t qE0;
} WalkerThrowerHeldMoby;
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0x10]; u8 b31; u8 p32[2]; u16 h34; u8 p36[0xC]; u8 b42; u8 b43;
    u8 p44[4]; f32 f48; u8 p4C[0x1C]; u8 *f68; u8 p6C[0x29]; u8 b95; u8 p96[0x2A]; u8 vC0[0x10];
} WalkerThrowerMoby;
typedef struct {
    u8 p0[0x30]; f32 f30; u8 p34[0xA]; u8 b3E; u8 p3F[0x1F]; u8 b5E; u8 b5F; u8 p60[0xD0];
    s16 h130; u8 p132[0x2E]; u8 v160[0x1A]; u8 b17A; u8 p17B[0x29]; s32 f1A4; u8 p1A8[0x118];
    s32 f2C0; f32 f2C4; s32 f2C8; f32 f2CC; u8 p2D0[0xC]; WalkerThrowerHeldMoby *f2DC;
} P_00354948;
extern u8 zero_vector[8];
extern s32 frame_counter; __asm__(".extern D_001DF0C0_sda, 4");
extern f32 D_001DD548_sda; __asm__(".extern D_001DD548_sda, 4");
extern f32 D_001DD54C_sda; __asm__(".extern D_001DD54C_sda, 4");
extern s32 walker_thrower_init(void *);
extern void moby_killed_default(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern void vec_set_length(void *, void *, f32);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);
extern void moby_killed(void *, s32, s32);
extern void *damage_queue_get(void *, u32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_group_flag_pvar_2d8(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Early part of the walker's frame: initializes it, keeps a carried object attached to joint 0,
   handles death and incoming damage, and refreshes its target. Returns 1 when the rest of the
   update must be skipped. */
s32 walker_thrower_pre_update(WalkerThrowerMoby *moby) {
    P_00354948 *pvars = (P_00354948 *)moby->f68;
    u8 *damage;
    s32 hit_result;
    u128_t joint_matrix[4];

    if (moby->b20 == 0 && walker_thrower_init(moby) != 0) return 1;
    if (pvars->b3E == 2) {
        moby_killed_default(moby);
        return 1;
    }
    if (pvars->f2DC != 0) {
        moby_joint_matrix(moby, 0, joint_matrix);
        pvars->f2DC->q10 = joint_matrix[3];
        moby_anim_advance(pvars->f2DC);
        if ((pvars->f2DC->h34 & 4) == 0) moby_update_bounds(pvars->f2DC);
        vec_set_length(joint_matrix, joint_matrix, -1.0f);
        pvars->f2DC->qC0 = joint_matrix[2];
        pvars->f2DC->qD0 = joint_matrix[1];
        pvars->f2DC->qE0 = joint_matrix[0];
        mat3_normalize_columns(&pvars->f2DC->qC0);
        refresh_moby_spatial_bounds_from_basis(pvars->f2DC);
        if (moby->h34 & 1) pvars->f2DC->h34 |= 0x41;
        else pvars->f2DC->h34 &= ~0x41;
        pvars->f2DC->h34 |= 6;
    }
    if (pvars->b5E != 0) {
        if (pvars->f2DC != 0) {
            if (pvars->f2DC->hAA == 0x1F4) {
                func_L01_00451FE0(pvars->f2DC, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                func_L01_00451FE0(pvars->f2DC, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            }
            moby_remove(pvars->f2DC);
            pvars->f2DC = 0;
        }
        moby_killed(moby, 0, 3);
        moby_remove(moby);
        return 1;
    }
    damage = damage_queue_get(moby, 0x10000, 1);
    hit_result = func_L01_00452FB0(moby, pvars->v160, 0, 0, 0);
    if (hit_result != 0) {
        if (pvars->h130 == 0 && hit_result >= 2) {
            pvars->f30 = 0.0f;
            if (damage != 0) {
                joint_matrix[0] = *(u128_t *)(damage + 0x10);
            } else {
                vec_scale(joint_matrix, moby->vC0, -1.0f);
                ((f32 *)joint_matrix)[2] = 1.0f;
                ((f32 *)joint_matrix)[3] = 5627.925f;
            }
            if (moby_start_hit_reaction(moby, pvars->v160, joint_matrix, 4, -1) != 0) {
                pvars->f1A4 = frame_counter;
                moby_set_state(moby, 0x16, 3);
                pvars->b17A = 0;
            }
        }
        if (moby->b42 == 0xC || moby->b43 == 0xC) {
            moby->f48 *= rand_range(D_001DD548_sda, D_001DD54C_sda);
        }
        moby_group_flag_pvar_2d8(moby);
        if (pvars->f2DC != 0 && moby->b95 == 3) {
            if (pvars->f2DC->hAA == 0x1F4) {
                func_L01_00451FE0(pvars->f2DC, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                func_L01_00451FE0(pvars->f2DC, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            }
            moby_remove(pvars->f2DC);
            pvars->f2DC = 0;
        }
    }
    enemy_infection_update(moby, &pvars->f30, 0);
    if (pvars->b5F != 0) {
        if (pvars->f30 > 0.0f && moby->b31 != 0) enemy_roster_add(moby, 5);
        if (moby->b95 == 0) enemy_find_target(moby, pvars->f2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2C4, 5.0f, 1.0f);
        else enemy_find_target(moby, pvars->f2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2CC, 5.0f, 1.0f);
    } else {
        if (pvars->f30 > 0.0f && moby->b31 != 0) enemy_roster_add(moby, 3);
        if (moby->b95 == 0) enemy_find_target(moby, pvars->f2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2C4, 5.0f, 1.0f);
        else enemy_find_target(moby, pvars->f2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2CC, 5.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L24_00354948 */

/* localdecomp:start func_L24_00354F38 */
#include "vu0.h"
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_below(s32);
extern void moby_sounds_stop(void *, s32);
__asm__(".extern D_L24_001DD518, 4");
__asm__(".extern D_L24_001DD51C, 4");
__asm__(".extern D_L24_001DD520, 4");
__asm__(".extern D_L24_001DD524, 4");
extern f32 walker_thrower_chase_speed;
extern f32 walker_thrower_chase_accel;
extern f32 walker_thrower_chase_turn_speed;
extern f32 walker_thrower_chase_turn_accel;

typedef struct WalkerThrowerPvars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x3];
    u8 b39;
    u8 pad3A[0x4];
    u8 b3E;
    u8 pad3F[0x1];
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x15];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0x8];
    s32 wAC;
    u8 padB0[0xAC];
    f32 f15C;
    u8 pad160[0x10];
    u8 b170;
    u8 b171;
    u8 b172;
    u8 pad173[0x3];
    u8 b176;
    u8 pad177[0x5];
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    f32 f1A0;
    u8 pad1A4[0x4];
    u8 b1A8;
    u8 b1A9;
    u8 pad1AA[0x22];
    u8 b1CC;
    u8 b1CD;
    u8 pad1CE[0x4];
    u8 b1D2;
    u8 b1D3;
    u8 pad1D4[0x3];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    s32 w1DC;
    u8 pad1E0[0x28];
    f32 f208;
    u8 pad20C[0xD0];
    s32 w2DC;
    u8 pad2E0[0x4];
    s32 w2E4;
    u8 pad2E8[0x4];
    s32 w2EC;
    u8 pad2F0[0x4];
    s32 w2F4;
    u8 pad2F8[0x18];
    vu0_q q310;
    u8 pad320[0x18];
    s32 w338;
    u8 pad33C[0x14];
    s32 w350;
} WalkerThrowerPvars;

/* Initializes the walker: fills in its damage reaction, movement and animation settings in the
   pvars, snaps it to the ground, and picks the starting animation and state from its pvar
   options. Returns 0. */
s32 walker_thrower_init(void *moby_arg) {
    u8 *moby = moby_arg;
    WalkerThrowerPvars *pvars = *(WalkerThrowerPvars **)(moby + 0x68);

    pvars->b1A8 = 3;
    pvars->b170 = 0x16;
    pvars->b176 = 0xE;
    pvars->b1D3 = 0x10;
    pvars->b1D2 = 0xB;
    pvars->b1DA = 3;
    pvars->b171 = 0xC;
    pvars->b172 = 0xC;
    pvars->b1CC = 0;
    pvars->b1CD = 0;
    pvars->b1D8 = 3;
    pvars->b1D9 = 3;
    pvars->f190 = 0.8f;
    pvars->f194 = 1.2f;
    pvars->f19C = 0.15f;
    pvars->b1D7 = 1;
    pvars->b1DB = 0xFF;
    pvars->f17C = 0.40000004f;
    pvars->f184 = 0.010000001f;
    pvars->f180 = 0.020000001f;
    pvars->f188 = 0.014f;
    pvars->f18C = 0.002f;
    pvars->f1A0 = 5.0f;
    pvars->f208 = 0.5f;
    if (pvars->w2E4 == 0) {
        pvars->b1A9 = 1;
    }
    if (pvars->w350 != -1) {
        pvars->w1DC = pvars->w350;
    }
    if (pvars->w2E4 == 0) {
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, moby, 0.5f);
    }
    pvars->q310 = *(vu0_q *)(moby + 0x10);
    if (pvars->w350 != -1) {
        pvars->wAC = pvars->w350;
    }
    pvars->f15C = 0.8f;
    pvars->f78 = 1.2f;
    pvars->f70 = 1.1f;
    pvars->f74 = 0.4f;
    pvars->f7C = 1.5f;
    pvars->f80 = 1.5707964f;
    pvars->fA0 = 0.2443461f;
    pvars->f9C = 0.10000001f;
    walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 10;
        pvars->f30 = 10.0f;
    }
    pvars->f40 = 1.2f;
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->w2DC = 0;
    moby_set_state(moby, 1, 0);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    if (pvars->w2F4 != -1) {
        if (moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, 0);
        }
        moby_set_state(moby, 2, -1);
    } else if (pvars->w2E4 == 0 && pvars->w338 == 0) {
        if (moby[0x43] != 4) {
            moby_anim_blend(moby, 4, rand_below(3), rand_below(6));
        }
        moby_set_state(moby, 6, -1);
    }
    if (pvars->w2E4 != 0) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        if (pvars->w2E4 != 0 && pvars->w2EC != -1) {
            moby_set_state(moby, 7, 5);
        }
    }
    return 0;
}
/* localdecomp:end func_L24_00354F38 */
