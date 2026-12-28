#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `tyhrranoid_one_eyed_update` in
 * src/levels/shared/moby/moby_fade_effect_update.c: frame counts not scaled by 5/6; 8 -> 10, 250
 * -> 300.
 */
typedef struct S_351E18o {
    u8 pad0[0x10];
    s32 unk_10;
} S_351E18o;
typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u8 pad1c[4];
    u8 unk_20;
    u8 pad21[3];
    S_351E18o *unk_24;
    u8 pad28[8];
    u8 unk_30;
    u8 unk_31;
    u8 pad32[2];
    u8 unk_34;
    u8 pad35[0x33];
    struct S_351E18v *unk_68;
    u8 pad6c[3];
    u8 unk_6F;
    u8 pad70[0x25];
    u8 unk_95;
    u8 pad96[2];
    s32 unk_98;
    u8 pad9c[0x16];
    s16 unk_B2;
} S_351E18m;
typedef struct S_351E18v {
    u8 pad0[0x30];
    f32 unk_30;
    u8 pad34[0x0A];
    u8 unk_3E;
    u8 pad3f[0x1F];
    u8 unk_5E;
    u8 unk_5F;
    u8 pad60[0x1E0];
    s32 unk_240;
    u8 pad244[0x8C];
    s32 unk_2D0;
    f32 unk_2D4;
    s32 unk_2D8;
    f32 unk_2DC;
    u8 pad2e0[0x30];
    u8 unk_310[0x30];
    unsigned long unk_340;
    u8 pad348[0x9C];
    s32 unk_3E4;
    u8 pad3e8[8];
    S_351E18m *unk_3F0[8];
    u8 pad410[0x1D4];
    s32 unk_5E4;
} S_351E18v;


#include "vu0.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "pvars/shared_moby.h"
extern s32 fe_func_00382468(s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L01_0034FC70 */
#include "vu0.h"

extern struct Hero D_001A4BE0_00350750;
extern u8 progress_flags_us[];
extern u8 annihilation_alt_scale_flag_us[];
extern u8 D_0014275C[];
extern s32 level_current_us;
extern s32 D_L01_001D6694_00350750;
extern u8 zero_vector_us_l01[8];
extern u8 D_L01_001E2A40_0034FC70[];
extern u8 *moby_array_base_veldin_us;
extern struct Moby *coll_hit_moby_us[];
extern f32 challenge_health_scales_us[];
extern f32 challenge_damage_scales_us[];
extern f32 challenge_health_scale_alt_us;
extern f32 challenge_damage_scale_alt_us;
extern s32 D_L01_001DD5E4_0034FC70;
__asm__(".extern D_L01_001DD5E4_0034FC70, 4");
extern f32 tyhrranoid_leap_grow_rate_us;
__asm__(".extern D_L01_001DD504, 4");
extern f32 tyhrranoid_warp_fall_speed_limit_us;
__asm__(".extern D_L01_001DD50C, 4");
extern f32 tyhrranoid_warp_fall_acceleration_us;
__asm__(".extern D_L01_001DD510, 4");
extern f32 D_L01_001DD514;
__asm__(".extern D_L01_001DD514, 4");
extern s32 D_L01_001DD518;
__asm__(".extern D_L01_001DD518, 4");
extern void func_L01_00353880_00350750(s32);

extern s32 fe_func_00382498(s32, s32);
extern f32 rand_angle_us(void);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 fe_func_0038CAD0_00350750(void *);
extern s32 fe_func_0038CB00_00350750(void *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void fe_func_003C2880_00350750(struct Moby *);
extern void moby_joint_matrix_us(struct Moby *, s32, void *);
extern void fe_func_003C3A10_00350750(struct Moby *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void approach_eased_us(void *, f32, f32, f32, f32, void *);
extern void fe_func_003C7C38_00350750(struct Moby *);
extern void func_L01_00315900_00350750(struct Moby *, s32, void *);
extern s32 func_L01_00352950_00350750(struct Moby *);
extern void func_L01_003534C0_00350750(struct Moby *);
extern void func_L01_003535F0_00350750(struct Moby *);
extern void func_L01_003537A0_00350750(struct Moby *, s32);
extern void func_L01_00353A88_00350750(struct Moby *, void *, f32);
extern s32 func_L01_00353DC8_00350750(struct Moby *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void teleport_fade_start(struct Moby *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(struct Moby *);
extern f32 rand_range_signed_us(f32, f32);
extern void func_L01_004450F0_00350750(struct Moby *, s32, s32);
extern s32 moby_class_change(struct Moby *, s32, s32);
extern s32 ball_damage_pushed(struct Moby *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed_at_joint(struct Moby *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void initialize_moby_transform_history(struct Moby *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void update_moby_transform_history(void *, s32);
extern void clear_moby_transform_history(void *);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern void func_L01_00456230_00350750(struct Moby *, s32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update_us(struct Moby *, void *, s32, s32);
extern void nav_goal_set_moby(struct Moby *, void *, void *);
extern void nav_goal_set_point(struct Moby *, void *, void *);
extern u8 *path_node_nearest(struct Moby *, void *, s32, void *);
extern u8 *path_node_next(struct Moby *, void *, void *, void *, void *);
extern void walker_step_facing_point(struct Moby *, void *);
extern void walker_step(void *, void *, f32);
extern s32 walker_step_in_place(struct Moby *);
extern s32 walker_step_in_place_yaw(struct Moby *, f32);
extern s32 walker_move_by(struct Moby *, void *);
extern void func_L01_0045BD78_00350750(struct Moby *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern void func_L01_004AA7E8_00350750(struct Moby *, s32);
extern void level_l01_sound_play(s32, s32, struct Moby *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TyhrranoidOneEyedUpdateData;


/* Per-frame update of the One-Eyed Tyhrranoid (class 0x16BD): handles removal, hiding, its
   changes of class and damage, then runs its behavior and state switches (wander, follow, attack,
   leap, death). pvars +0x3A0 counts frames on which it barely moved. */
void tyhrranoid_one_eyed_update_us(struct Moby *m) {
    vu0_v4 s10, s20, s30, s40, s50, s60, s70, s80;
    struct TyhrranoidOneEyedVars *pv;

    pv = m->pvar;
    if (pv->unk_5D8 != 0 && (progress_flags_us[m->mission + level_current_us * 0x10] & 0x80) && m->in_view == 0) {
        fe_func_003C2880_00350750(m);
        return;
    }
    if (pv->area_index2 != -1 && m->behavior != 7 && m->state != 0) {
        if (point_in_shape_group(D_L01_001E2A40_0034FC70, pv->area_index2) == 0) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            func_L01_004AA7E8_00350750(m, 1);
            return;
        } else {
            struct MobyClass *c = m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->mode_flags & 0x1000;
            m->collision = c->collision;
        }
    }
    if ((D_L01_001DD5E4_0034FC70 != 0 || D_0014275C[0] != 0) && pv->unk_5E0 == 0) {
        if (moby_class_change(m, 0x1BA0, 0x16BD) != 0) {
            if (level_current_us == 0x10 || level_current_us == 4 || level_current_us == 9) {
                pv->damage.max_health = 6;
                pv->damage.damage = 0x19;
                if (challenge_mode_active() != 0) {
                    ((TwoEyedMobyView *)pv)->h[0x34 / 2] = (f32)pv->damage.max_health * (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0 ? challenge_health_scale_alt_us : challenge_health_scales_us[level_current_us]);
                    pv->damage.damage = (f32)pv->damage.damage * (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0 ? challenge_damage_scale_alt_us : challenge_damage_scales_us[level_current_us]);
                }
                pv->damage.damage2 = pv->damage.damage;
                pv->damage.damage3 = pv->damage.damage;
                pv->damage.health = pv->damage.max_health;
            }
            m->oclass = 0x16BD;
            pv->unk_5E0 = 1;
            m->mode_flags |= 0x1000;
            m->pclass->kind = 5;
        }
    } else if ((level_current_us == 0xD || level_current_us == 0x10 || level_current_us == 0x1D || level_current_us == 0xC)
               && pv->unk_5EC == 0 && D_0014275C[0] == 0) {
        pv->unk_5EC = 1;
        moby_class_change(m, 0x1ED8, 0x16BD);
        m->oclass = 0x16BD;
        m->mode_flags |= 0x1000;
        m->pclass->kind = 5;
    }
    if (m->behavior != 4 && pv->damage.health <= 0.0f) {
        m->collision = m->pclass->collision;
        fe_func_003C7C38_00350750(m);
        *(vu0_q *)&s10 = *(vu0_q *)zero_vector_us_l01;
        damage_queue_add(m, m, 0x10000, &*(vu0_q *)&m->position, zero_vector_us_l01, 100.0f);
    }
    if (m->state != 0x13) {
        m->scale = m->pclass->scale * pv->unk_5D4;
    }
    if (func_L01_00352950_00350750(m) != 0) {
        func_L01_003537A0_00350750(m, 1);
        return;
    }
    *(vu0_q *)&s10 = *(vu0_q *)&m->position;
    if (pv->target_info.valid == 1 && ((struct Moby *)pv->target_info.target)->oclass == 0x173B) {
        pv->target_info.valid = 0;
    }
    if (D_L01_001D6694_00350750 == 2) {
        if ((*(u8 *)&m->mode_flags ^ 1) & 1) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            func_L01_004AA7E8_00350750(m, 1);
            pv->unk_5E8 = 1;
        }
        return;
    }
    if (pv->unk_5E8 != 0) {
        struct MobyClass *c = m->pclass;
        m->mode_flags &= 0xFFBE;
        m->mode_flags |= c->mode_flags & 0x1000;
        m->collision = c->collision;
        pv->unk_5E8 = 0;
    }

    switch (m->behavior) {
    case 0: {
        struct Moby *e = moby_array_base_veldin_us + (pv->moby_index << 8);
        if (pv->unk_346 == 0 && pv->unk_2E8 != 0) {
            m->collision = m->pclass->collision;
            func_L01_00353A88_00350750(m, &*(vu0_q *)&m->position, pv->unk_350);
        } else if (moby_is_triggered(e) != 0) {
            func_L01_004450F0_00350750(m, 4, 1);
            if (m->cur_seq != 3) {
                fe_func_003C3A10_00350750(m, 3, fe_func_00382498(0, 0xA), 0);
            }
        }
        break;
    }
    case 1: {
        s32 found;

        if (moby_substate_entered(m) != 0 && pv->react_delay == 0) {
            pv->react_delay = fe_func_00382498(0, 0x28);
        }
        found = 0;
        if (pv->moby_index2 == -1) {
            found = 1;
        } else {
            struct Moby *e = moby_array_base_veldin_us + (pv->moby_index2 << 8);
            struct DamageRecord *q = moby_damage_record_us(e);
            if (e == 0 || e->state == 0xFE) {
                found = 1;
            } else if (e->state == 0xFD) {
                found = 1;
            } else if (q != 0 && q->health <= 0.0f) {
                found = 1;
            }
        }
        if (pv->target_info.valid == 1 && fe_func_0038CB00_00350750(&pv->react_delay) != 0 && found) {
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 8, 3);
            if (pv->path_index != -1) {
                func_L01_004450F0_00350750(m, 6, -1);
            }
        } else if (pv->unk_2E8 != 0 && fe_func_0038CB00_00350750(&pv->react_delay) != 0) {
            func_L01_004450F0_00350750(m, m->state, 2);
            pv->unk_2E8 = 0;
            if (pv->timer_2E0 < 0x12C) {
                pv->timer_2E0 = fe_func_00382498(0x1E0, 0x258);
            }
        }
        if (func_L01_00353DC8_00350750(m, pv->target_info.target) != 0) {
            func_L01_004450F0_00350750(m, 0x15, 8);
        }
        break;
    }
    case 2:
        if (pv->target_info.valid == 1) {
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 8, 3);
        } else if (pv->timer_2E0 == 0) {
            func_L01_004450F0_00350750(m, m->state, 1);
        }
        if (func_L01_00353DC8_00350750(m, pv->target_info.target) != 0) {
            func_L01_004450F0_00350750(m, 0x15, 8);
        }
        break;
    case 3:
        if (pv->target_info.valid != 1 && moby_substate_entered(m) == 0 && fe_func_00382468(0x1E) == 0) {
            func_L01_004450F0_00350750(m, 4, 2);
            if (m->cur_seq != 3) {
                fe_func_003C3A10_00350750(m, 3, fe_func_00382468(3), fe_func_00382498(8, 0xC));
            }
            pv->timer_2E0 = fe_func_00382498(0x30C, 0x384);
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(m, &pv->unk_124[60]);
        if (r & 1) {
            func_L01_003534C0_00350750(m);
            func_L01_00315900_00350750(m, 0, func_L01_00353880_00350750);
            return;
        }
        if (r & 2) {
            if (pv->target_info.valid == 1) {
                if (m->cur_seq != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 0xA);
                }
                func_L01_004450F0_00350750(m, 8, 3);
            } else {
                if (m->cur_seq != 0) {
                    fe_func_003C3A10_00350750(m, 0, 0, 0xA);
                }
                func_L01_004450F0_00350750(m, 7, 2);
                pv->timer_2E0 = fe_func_00382498(0x244, 0x258);
            }
        }
        break;
    }
    case 7:
        if (pv->unk_346 != 0
            && ((pv->moby_index != -1 && moby_is_triggered(moby_array_base_veldin_us + (pv->moby_index << 8)) != 0 && fe_func_0038CB00_00350750(&pv->react_delay) != 0)
                || (pv->target_info.valid == 1 && fe_func_0038CB00_00350750(&pv->react_delay) != 0))) {
            struct MobyClass *c;
            if (m->cur_seq != 0) {
                fe_func_003C3A10_00350750(m, 0, fe_func_00382498(0, 0xA), 0);
            }
            func_L01_00456230_00350750(m, 1);
            m->position.z = raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f);
            if (m->behavior == 9) {
                func_L01_004450F0_00350750(m, 0x18, -1);
            } else {
                func_L01_004450F0_00350750(m, 2, 1);
            }
            c = m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->mode_flags & 0x1000;
            m->collision = c->collision;
            m->in_view = 0;
            m->mode_flags |= 1;
            teleport_fade_start(m, &*(vu0_q *)&m->position, &*(u8 *)&m->rotation.x, 0, 2, 3, 0x2D, 0x2D, 0x80FF40, 0x108F10);
        }
        break;
    case 8:
        if (pv->target_info.valid == 1) {
            func_L01_004450F0_00350750(m, 2, 1);
        }
        break;
    }

    switch (m->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place_yaw(m, m->rotation.z);
        if ((m->anim_flags & 2) && pv->unk_340 == 0) {
            func_L01_004450F0_00350750(m, 4, -1);
            if (m->cur_seq != 3) {
                fe_func_003C3A10_00350750(m, 3, 0, 0xA);
            }
        }
        break;
    case 3:
        if (m->anim_flags & 2) {
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 8, 3);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            f32 a = rand_angle_us();
            f32 r = rand_range_us(2.0f, 6.0f);
            qzero(&*(u8 *)&pv->wander_point);
            pv->wander_point.x = fast_cos_us(a) * r;
            pv->wander_point.y = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->wander_point, &*(u8 *)&pv->wander_point, &*(u8 *)&pv->position2);
            if (pv->area_index != -1 && point_in_shape_group(&*(u8 *)&pv->wander_point, pv->area_index) == 0) {
                *(vu0_q *)&pv->wander_point = *(vu0_q *)&pv->position2;
            }
            pv->unk_330 = fe_func_00382498(0x12C, 0x212);
            func_L01_0045BD78_00350750(m, 0.00152777787f, 0.0250000022f, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        walker_step(m, &*(u8 *)&pv->wander_point, m->rotation.z);
        angle_approach(&m->rotation.z, fe_func_0038D160(pv->wander_point.x - m->position.x, pv->wander_point.y - m->position.y),
                          (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, &pv->unk_30C[0], 0);
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->wander_point) < 0.75f) {
            f32 a = rand_angle_us();
            f32 r = rand_range_us(2.0f, 6.0f);
            qzero(&*(u8 *)&pv->wander_point);
            pv->wander_point.x = fast_cos_us(a) * r;
            pv->wander_point.y = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->wander_point, &*(u8 *)&pv->wander_point, &*(u8 *)&pv->position2);
            if (pv->area_index != -1 && point_in_shape_group(&*(u8 *)&pv->wander_point, pv->area_index) == 0) {
                *(vu0_q *)&pv->wander_point = *(vu0_q *)&pv->position2;
            }
        }
        if (fe_func_0038CAD0_00350750(&*(u8 *)&pv->unk_330) != 0) {
            if (m->cur_seq != fe_func_00382468(2) + 1) {
                fe_func_003C3A10_00350750(m, fe_func_00382468(2) + 1, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            f32 a = angle_add_us(m->rotation.z, rand_range_signed_us(60.0f, 80.0f) * DEG_TO_RAD(1.0f));
            f32 r = rand_range_us(3.0f, 4.0f);
            qzero(&*(u8 *)&pv->position);
            pv->position.x = fast_cos_us(a) * r;
            pv->position.y = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->position, &*(vu0_q *)&m->position, &*(u8 *)&pv->position);
            func_L01_0045BD78_00350750(m, 0.00152777787f, 0.0250000022f, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        walker_step(m, &*(u8 *)&pv->position, m->rotation.z);
        angle_approach(&m->rotation.z, fe_func_0038D160(pv->position.x - m->position.x, pv->position.y - m->position.y),
                          (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, &pv->unk_30C[0], 0);
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->position) < 0.75f) {
            f32 a = angle_add_us(m->rotation.z, rand_range_signed_us(60.0f, 80.0f) * DEG_TO_RAD(1.0f));
            f32 r = rand_range_us(3.0f, 4.0f);
            qzero(&*(u8 *)&pv->position);
            pv->position.x = fast_cos_us(a) * r;
            pv->position.y = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->position, &*(vu0_q *)&m->position, &*(u8 *)&pv->position);
        }
        if (pv->target_info.valid == 1
            && (angle_between_us(m->rotation.z, fe_func_0038D160(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(110.0f)
                || D_001A4BE0_00350750.speed_own_b > 0.0250000022f)) {
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 6);
            }
            func_L01_004450F0_00350750(m, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (walker_follow_path_by_index(m, pv->path_index) != 0 || vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 6.0f) {
            func_L01_004450F0_00350750(m, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->unk_308 = rand_range_signed_us(0.0f, 15.0f) * DEG_TO_RAD(1.0f);
            nav_goal_set_moby(m, pv->target_info.target, &pv->unk_354[12]);
            func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (pv->target_info.target != pv->unk_3B0) {
            nav_goal_set_moby(m, pv->target_info.target, &pv->unk_354[12]);
        }
        nav_goal_update_us(m, &pv->unk_354[12], 0, 0);
        walker_step_facing_point(m, &pv->unk_354[12]);
        if (pv->walker_speed < pv->max_speed * 0.8f) {
            pv->unk_3A0++;
        }
        *(vu0_q *)&s20 = *(vu0_q *)&m->position;
        s20.z += 0.600000024f;
        if (D_001A4BE0_00350750.state_type != 0x12 && vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 1.0f
            && angle_between_us(m->rotation.z, fe_func_0038D160(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(25.0f)) {
            func_L01_004450F0_00350750(m, 0xA, -1);
            if (m->cur_seq != 0xC) {
                fe_func_003C3A10_00350750(m, 0xC, 0, 0xA);
            }
        }
        if (coll_sphere_push(&s20, 1, m, 0.600000024f) != 0 && coll_hit_moby_us[0] != 0
            && coll_hit_moby_us[0] == (struct Moby *)pv->target_info.target && (u8 *)coll_hit_moby_us[0] != (u8 *)D_001A4BE0_00350750.body_moby) {
            func_L01_004450F0_00350750(m, 0xA, -1);
            if (m->cur_seq != 0xC) {
                fe_func_003C3A10_00350750(m, 0xC, 0, 0xA);
            }
        }
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 2.5f) {
            pv->unk_308 = 0.0f;
        }
        if (fabs_asm(m->position.z - pv->target_info.position.z) > 4.0f && D_001A4BE0_00350750.ground_frames != 0 && pv->unk_478 != 0) {
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 0xF, -1);
        }
        break;
    case 15:
        if (moby_state_entered(m) != 0) {
            TyhrranoidOneEyedUpdateData *n;
            pv->unk_474 = 0;
            pv->unk_470 = 0;
            n = path_node_nearest(m, &pv->unk_3F0[32], pv->path_slot, &pv->unk_3F0[80]);
            pv->path_node = n;
            *(vu0_q *)&s20 = n->unk_10;
            nav_goal_set_point(m, &s20, &pv->unk_354[12]);
            func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (pv->unk_474 == 0) {
            nav_goal_update_us(m, &pv->unk_354[12], 0, 0);
            walker_step_facing_point(m, &pv->unk_354[12]);
        } else {
            if (pv->unk_3A0 >= 0xB) {
                func_L01_004450F0_00350750(m, 8, -1);
                if (m->cur_seq != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 0xA);
                }
            }
            walker_step_facing_point(m, pv->path_node + 0x10);
        }
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, pv->path_node + 0x10) <= 1.5f) {
            pv->unk_474 = 1;
            *(vu0_q *)&s20 = *(vu0_q *)&pv->target_info.position.x;
            pv->path_node = path_node_next(m, pv->path_node, &pv->unk_3F0[80], &*(u8 *)&pv->unk_470, &s20);
            if (pv->path_node == 0) {
                func_L01_004450F0_00350750(m, 8, -1);
                if (m->cur_seq != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 0xA);
                }
            }
        }
        break;
    case 10: {
        f32 t = moby_anim_frame_number(m);
        if (t > 6.0f && t < 10.0f && m->prev_seq == 0xC) {
            *(vu0_q *)&s20 = *(vu0_q *)&m->position;
            if (pv->damage.infected != 0) {
                ball_damage_pushed_at_joint(m, 0.5f, (f32)pv->damage.damage, 0.75f, 1, 0x10000, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(m, 0.5f, (f32)pv->damage.damage, 0.75f, 1, 1, 0, 1, 0);
            }
        }
        if (m->anim_flags & 2) {
            func_L01_004450F0_00350750(m, 0xC, -1);
            if (m->cur_seq != 6) {
                fe_func_003C3A10_00350750(m, 6, 1, 4);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(m) != 0) {
            pv->position.z = m->position.z;
        }
        if (m->prev_seq == 6) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 18.0f) {
                vec_set_length_us(&s40, &*(u8 *)&m->matrix[0].x, -0.0843750015f);
                vec_add_ba(&s20, &*(vu0_q *)&m->position, &s40);
            }
            if (t > 2.0f && t < 12.0f) {
                approach_eased_us(&s20.z, pv->position.z + 1.0f, 0.1f, 0.2f, 0.1f, &*(u8 *)&pv->z_speed);
            }
            if (t == 12.0f) {
                pv->z_speed = 0.0f;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased_us(&s20.z, raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f), (100.0f / 60.0f / 60.0f), 0.333333343f, 0.25f, &*(u8 *)&pv->z_speed);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&s30, &s20, &*(vu0_q *)&m->position);
                walker_move_by(m, &s30);
            } else {
                walker_step_in_place_yaw(m, m->rotation.z);
            }
            if (m->anim_flags & 2) {
                if (fe_func_00382468(0xA) == 0) {
                    if (m->cur_seq != 9) {
                        fe_func_003C3A10_00350750(m, 9, 0, 8);
                    }
                    func_L01_004450F0_00350750(m, 0xD, -1);
                } else {
                    func_L01_004450F0_00350750(m, 8, -1);
                    if (m->cur_seq != 4) {
                        fe_func_003C3A10_00350750(m, 4, 0, 6);
                    }
                }
            }
        }
        break;
    case 13:
        walker_step_in_place_yaw(m, m->rotation.z);
        if (m->anim_flags & 2) {
            func_L01_004450F0_00350750(m, 8, -1);
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 6);
            }
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            pv->react_delay = 0;
        }
        walker_step_in_place_yaw(m, m->rotation.z);
        if (m->prev_seq == 1) {
            f32 a;
            moby_joint_matrix_us(m, 0, &s50);
            a = fe_func_0038D160(s70.x, s70.y);
            if (angle_between_us(a, fe_func_0038D160(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(25.0f)) {
                pv->react_delay = m->state_time + 5;
            }
            if ((pv->react_delay != 0 && m->state_time == pv->react_delay) || D_001A4BE0_00350750.speed_own_b > 0.0333333351f) {
                if (m->cur_seq != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 6);
                }
                func_L01_004450F0_00350750(m, 8, -1);
            }
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 2) {
                fe_func_003C3A10_00350750(m, 2, 0, 6);
            }
            func_L01_004450F0_00350750(m, 0xE, -1);
        }
        /* falls through: no break in the original */
    case 14:
        if (moby_state_entered(m) != 0) {
            pv->react_delay = 0;
        }
        walker_step_in_place_yaw(m, m->rotation.z);
        if (m->prev_seq == 2) {
            f32 a;
            moby_joint_matrix_us(m, 0, &s20);
            a = fe_func_0038D160(s40.x, s40.y);
            if (angle_between_us(a, fe_func_0038D160(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(25.0f)) {
                pv->react_delay = m->state_time + 5;
            }
            if (pv->target_info.valid == 1
                && ((pv->react_delay != 0 && m->state_time == pv->react_delay) || D_001A4BE0_00350750.speed_own_b > 0.0333333351f)) {
                if (m->cur_seq != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 6);
                }
                func_L01_004450F0_00350750(m, 8, -1);
            }
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 3) {
                fe_func_003C3A10_00350750(m, 3, 0, 4);
            }
            func_L01_004450F0_00350750(m, 5, -1);
        }
        break;
    case 21:
        if (moby_state_entered(m) != 0 && m->cur_seq != 0) {
            fe_func_003C3A10_00350750(m, 0, 0, 0xA);
        }
        walker_step_in_place_yaw(m, fe_func_0038D160(((struct Moby *)pv->target_info.target)->position.x - m->position.x, ((struct Moby *)pv->target_info.target)->position.y - m->position.y));
        if (func_L01_00353DC8_00350750(m, pv->target_info.target) == 0) {
            func_L01_004450F0_00350750(m, 0x16, -1);
        }
        break;
    case 22: {
        struct Moby *t;
        if (m->cur_seq != 9) {
            fe_func_003C3A10_00350750(m, 9, 0, 0xA);
        }
        t = (struct Moby *)pv->target_info.target;
        walker_step_in_place_yaw(m, fe_func_0038D160(t->position.x - m->position.x, t->position.y - m->position.y));
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0) {
                fe_func_003C3A10_00350750(m, 0, 0, 6);
            }
            func_L01_004450F0_00350750(m, 0x17, -1);
        }
        break;
    }
    case 23:
        func_L01_004450F0_00350750(m, 2, 1);
        break;
    case 19: {
        struct Moby *o;
        if (moby_state_entered(m) != 0) {
            pv->walker_flags |= 0x400;
        }
        if (pv->leap_progress < 1.0f) {
            pv->leap_progress += tyhrranoid_leap_grow_rate_us;
            if (pv->leap_progress > 1.0f) {
                pv->leap_progress = 1.0f;
            }
            m->scale = m->pclass->scale * pv->leap_progress * pv->unk_5D4;
        }
        pv->unk_118 -= 0.00272222236f;
        pv->unk_110 *= 0.99000001f;
        pv->unk_114 *= 0.99000001f;
        if (pv->unk_118 < -0.450000018f) {
            pv->unk_118 = -0.450000018f;
        }
        if (pv->unk_348 != 0) {
            ((struct Moby *)pv->unk_348)->collision = 0;
        }
        walker_move_by(m, &*(u8 *)&pv->unk_110);
        if ((o = (struct Moby *)pv->unk_348) != 0) {
            o->collision = o->pclass->collision;
        }
        if (m->position.z - raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f) < 0.25f) {
            walker_step_in_place(m);
            func_L01_004450F0_00350750(m, 0x14, -1);
        }
        break;
    }
    case 20:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 5) {
                fe_func_003C3A10_00350750(m, 5, 0, 0xA);
            }
            pv->walker_flags &= ~0x400;
        }
        walker_step_in_place(m);
        if (m->anim_flags & 2) {
            func_L01_004450F0_00350750(m, 8, 3);
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, fe_func_00382498(0, 0xA), 0);
            }
        }
        break;
    case 24: {
        f32 t;
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 6);
            }
            pv->z_speed = 0.0666666701f;
        }
        pv->z_speed += tyhrranoid_warp_fall_acceleration_us;
        t = 1.0f - (pv->z_speed + 0.0666666701f) / 0.13333334f;
        *(vu0_q *)&s30 = *(vu0_q *)&pv->position;
        *(vu0_q *)&s40 = *(vu0_q *)&pv->wander_point;
        math_lerp_vec4_us(&s20, &s30, &s40, t);
        s20.z = m->position.z + pv->z_speed;
        m->rotation.y = t * DEG_TO_RAD(90.0f);
        vec_sub_ab(&s30, &s20, &*(vu0_q *)&m->position);
        walker_move_by(m, &s30);
        if (t >= 1.0f) {
            func_L01_004450F0_00350750(m, 0x19, -1);
        }
        break;
    }
    case 25:
        if (moby_state_entered(m) != 0) {
            *(vu0_q *)&m->position.x = *(vu0_q *)&pv->wander_point;
            m->rotation.y = DEG_TO_RAD(90.0f);
            if (fe_func_00382468(0xA) == 0) {
                if (m->cur_seq != 9) {
                    fe_func_003C3A10_00350750(m, 9, 0, 6);
                }
            } else if (m->cur_seq != 0xB) {
                fe_func_003C3A10_00350750(m, 0xB, 0, 6);
            }
            pv->wander_point.z = raycast_down_height_us(&*(u8 *)&pv->wander_point, 0, 0, 0.5f);
            initialize_moby_transform_history(m, &pv->transform_history[0]);
            moby_trail_add(&pv->transform_history[0], 0x20, 1, D_L01_001DD514);
            moby_trail_add(&pv->transform_history[0], 0x18, 2, D_L01_001DD514);
            moby_trail_add(&pv->transform_history[0], 0x10, 3, D_L01_001DD514);
            moby_trail_add(&pv->transform_history[0], 8, 4, D_L01_001DD514);
            if (level_current_us == 0xD) {
                level_l01_sound_play(0x13, 0, m, 0);
            }
        }
        ((TwoEyedMobyView *)pv)->f[0x300 / 4] += tyhrranoid_warp_fall_acceleration_us;
        if (pv->z_speed < tyhrranoid_warp_fall_speed_limit_us) {
            pv->z_speed = tyhrranoid_warp_fall_speed_limit_us;
        }
        qzero(&s20);
        s20.z = pv->z_speed;
        walker_move_by(m, &s20);
        update_moby_transform_history(&pv->transform_history[0], D_L01_001DD518);
        s30.x = fast_cos_us(m->rotation.z) * 0.5f;
        s30.y = fast_sin_us(m->rotation.z) * 0.5f;
        s30.z = 0.0f;
        vec_add_ba(&s30, &s30, &*(vu0_q *)&m->position);
        if (ball_damage_pushed(m, 0.5f, &s30, 0x2000001, 1.0f, 1.0f, 0, 1, 0) != 0
            && (u8 *)coll_hit_moby_us[0] == (u8 *)D_001A4BE0_00350750.body_moby) {
            D_001A4BE0_00350750.unk_1DE = 0x3C;
        }
        if (m->position.z <= pv->wander_point.z) {
            func_L01_004450F0_00350750(m, 0x1A, -1);
        }
        break;
    case 26:
        if (moby_state_entered(m) != 0) {
            clear_moby_transform_history(&pv->transform_history[0]);
            func_L01_00315900_00350750(m, 0, func_L01_00353880_00350750);
        }
        break;
    }
    vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
    if (vec_length_us(&s20) < pv->max_speed * 0.5f) {
        pv->unk_3A0++;
    } else {
        pv->unk_3A0--;
    }
    func_L01_003535F0_00350750(m);
}
/* localdecomp:end func_L01_0034FC70 */
