#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/variants/levels/24_insomniac_museum/vehicles/walker_thrower_pre_update.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* declared by functions of L24_003519E8.c, which this file was cut from */

/* localdecomp:start func_L24_00354948 */
typedef struct {
    /* 0x00 */ u8 bsphere[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 state[0x14];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 occlusion[0x74];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 pose_key[0x14];
    /* 0xC0 */ vu0_q matrix;
    /* 0xD0 */ vu0_q unk_D0;
    /* 0xE0 */ vu0_q unk_E0;
} WalkerThrowerHeldMoby;
typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0xA];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1F];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0xD0];
    /* 0x130 */ s16 unk_130;
    /* 0x132 */ u8 unk_132[0x2E];
    /* 0x160 */ u8 knock[0x1A];
    /* 0x17A */ u8 unk_17A;
    /* 0x17B */ u8 unk_17B[0x29];
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x118];
    /* 0x2C0 */ s32 zone;
    /* 0x2C4 */ f32 scale;
    /* 0x2C8 */ s32 zone2;
    /* 0x2CC */ f32 scale2;
    /* 0x2D0 */ u8 unk_2D0[0xC];
    /* 0x2DC */ WalkerThrowerHeldMoby *parent;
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
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);
extern void moby_killed(void *, s32, s32);
extern struct MobyHit *damage_queue_get(void *, u32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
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
s32 walker_thrower_pre_update(struct Moby *moby) {
    P_00354948 *pvars = (P_00354948 *)moby->pvar;
    struct MobyHit *damage;
    s32 hit_result;
    vu0_q joint_matrix[4];

    if (moby->state == 0 && walker_thrower_init(moby) != 0) return 1;
    if (pvars->unk_3E == 2) {
        moby_killed_default(moby);
        return 1;
    }
    if (pvars->parent != 0) {
        moby_joint_matrix(moby, 0, joint_matrix);
        pvars->parent->position = joint_matrix[3];
        moby_anim_advance(pvars->parent);
        if ((pvars->parent->mode_flags & 4) == 0) moby_update_bounds(pvars->parent);
        vec_set_length(joint_matrix, joint_matrix, -1.0f);
        pvars->parent->matrix = joint_matrix[2];
        pvars->parent->unk_D0 = joint_matrix[1];
        pvars->parent->unk_E0 = joint_matrix[0];
        mat3_normalize_columns(&pvars->parent->matrix);
        refresh_moby_spatial_bounds_from_basis(pvars->parent);
        if (moby->mode_flags & 1) pvars->parent->mode_flags |= 0x41;
        else pvars->parent->mode_flags &= ~0x41;
        pvars->parent->mode_flags |= 6;
    }
    if (pvars->unk_5E != 0) {
        if (pvars->parent != 0) {
            if (pvars->parent->oclass == 0x1F4) {
                crate_debris_spawn(pvars->parent, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                crate_debris_spawn(pvars->parent, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            }
            moby_remove(pvars->parent);
            pvars->parent = 0;
        }
        moby_killed(moby, 0, 3);
        moby_remove(moby);
        return 1;
    }
    damage = damage_queue_get(moby, 0x10000, 1);
    hit_result = enemy_take_hit(moby, pvars->knock, 0, 0, 0);
    if (hit_result != 0) {
        if (pvars->unk_130 == 0 && hit_result >= 2) {
            pvars->unk_30 = 0.0f;
            if (damage != 0) {
                joint_matrix[0] = *(vu0_q *)&damage->momentum;
            } else {
                vec_scale(joint_matrix, moby->matrix, -1.0f);
                ((vu0_v4 *) joint_matrix)->z = 1.0f;
                ((vu0_v4 *) joint_matrix)->w = 5627.925f;
            }
            if (moby_start_hit_reaction(moby, pvars->knock, joint_matrix, 4, -1) != 0) {
                pvars->unk_1A4 = frame_counter;
                moby_set_state(moby, 0x16, 3);
                pvars->unk_17A = 0;
            }
        }
        if (moby->prev_seq == 0xC || moby->cur_seq == 0xC) {
            moby->anim_speed *= rand_range(D_001DD548_sda, D_001DD54C_sda);
        }
        moby_group_flag_pvar_2d8(moby);
        if (pvars->parent != 0 && moby->behavior == 3) {
            if (pvars->parent->oclass == 0x1F4) {
                crate_debris_spawn(pvars->parent, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                crate_debris_spawn(pvars->parent, 0x25, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            }
            moby_remove(pvars->parent);
            pvars->parent = 0;
        }
    }
    enemy_infection_update(moby, &pvars->unk_30, 0);
    if (pvars->unk_5F != 0) {
        if (pvars->unk_30 > 0.0f && moby->in_view != 0) enemy_roster_add(moby, 5);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale, 5.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale2, 5.0f, 1.0f);
    } else {
        if (pvars->unk_30 > 0.0f && moby->in_view != 0) enemy_roster_add(moby, 3);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 5.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale2, 5.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L24_00354948 */

/* localdecomp:start func_L24_00354F38 */
#include "vu0.h"
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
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


/* Initializes the walker: fills in its damage reaction, movement and animation settings in the
   pvars, snaps it to the ground, and picks the starting animation and state from its pvar
   options. Returns 0. */
s32 walker_thrower_init(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct WalkerThrowerVars *pvars = moby->pvar;

    pvars->unk_1A8 = 3;
    pvars->unk_170 = 0x16;
    pvars->unk_176 = 0xE;
    pvars->unk_1D3 = 0x10;
    pvars->unk_1D2 = 0xB;
    pvars->unk_1DA = 3;
    pvars->unk_171 = 0xC;
    pvars->unk_172 = 0xC;
    pvars->unk_1CC = 0;
    pvars->unk_1CD = 0;
    pvars->unk_1D8 = 3;
    pvars->unk_1D9 = 3;
    pvars->unk_190 = 0.8f;
    pvars->unk_194 = 1.2f;
    pvars->unk_19C = 0.15f;
    pvars->unk_1D7 = 1;
    pvars->unk_1DB = 0xFF;
    pvars->unk_17C = 0.40000004f;
    pvars->unk_184 = 0.010000001f;
    pvars->unk_180 = 0.020000001f;
    pvars->unk_188 = 0.014f;
    pvars->unk_18C = 0.002f;
    pvars->unk_1A0 = 5.0f;
    pvars->unk_208 = 0.5f;
    if (pvars->unk_2E4 == 0) {
        pvars->unk_1A9 = 1;
    }
    if (pvars->unk_350 != -1) {
        pvars->unk_1DC = pvars->unk_350;
    }
    if (pvars->unk_2E4 == 0) {
        moby->position.z = raycast_down_height_front(&moby->position, 0, moby, 0.5f);
    }
    pvars->position = moby->position;
    if (pvars->unk_350 != -1) {
        pvars->unk_AC = pvars->unk_350;
    }
    pvars->unk_15C = 0.8f;
    pvars->unk_78 = 1.2f;
    pvars->unk_70 = 1.1f;
    pvars->unk_74 = 0.4f;
    pvars->unk_7C = 1.5f;
    pvars->unk_80 = 1.5707964f;
    pvars->unk_A0 = 0.2443461f;
    pvars->unk_9C = 0.10000001f;
    walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 10;
        pvars->damage.health = 10.0f;
    }
    pvars->damage.aim_height = 1.2f;
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->unk_2DC = 0;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    if (pvars->unk_2F4 != -1) {
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 0);
        }
        moby_set_state(moby, 2, -1);
    } else if (pvars->unk_2E4 == 0 && pvars->unk_338 == 0) {
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, rand_below(3), rand_below(6));
        }
        moby_set_state(moby, 6, -1);
    }
    if (pvars->unk_2E4 != 0) {
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        if (pvars->unk_2E4 != 0 && pvars->unk_2EC != -1) {
            moby_set_state(moby, 7, 5);
        }
    }
    return 0;
}
/* localdecomp:end func_L24_00354F38 */
