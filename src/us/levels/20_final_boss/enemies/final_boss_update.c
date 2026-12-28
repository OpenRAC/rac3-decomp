#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/final_boss_records.h"
#include "structs/sound.h"
#include "structs/enemies_types.h"
#include "structs/stream.h"
#include "structs/globals_camera.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"


/* localdecomp:start func_L20_003CEE88 */
typedef struct {
    /* 0x00 */ f32 bounds[6];
} CameraVolume;
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_q angles;
} Spot;


extern s32 final_l20_boss_upkeep_us(struct Moby *);
extern s32 final_boss_first_arm_shot_frame(struct Moby *);
extern s32 final_boss_second_arm_shot_frame(struct Moby *);
extern void final_boss_finish(struct Moby *);
extern void final_boss_tick_common_us(struct Moby *);
extern u8 *boss_beam_spawn_us(struct Moby *, f32 *, f32 *, u8, s32);
extern struct Moby *shockwave_ring_spawn_us(struct Moby *, f32 *, void *);
extern u8 *energy_ball_spawn(struct Moby *, vu0_q *, vu0_q *, f32);
extern void final_boss_draw_charge_flare(struct Moby *);
extern void final_boss_draw_shield(struct Moby *);
extern void final_boss_draw_orbit_trails(struct Moby *);
extern void final_boss_draw_rings(struct Moby *);
extern CameraVolume *camera_volume_add_us(s32, s32);
extern void draw_callback2_add(void (*)(struct Moby *), struct Moby *);
extern void draw_callback_add(void (*)(struct Moby *), struct Moby *);
extern s32 timer_tick_us(s32 *);
extern s32 timer_tick_short_us(s16 *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_xy_us(vu0_q *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(vu0_q *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 popup_queue_push_us(u8 *, s32);
extern s32 popup_queue_show_next_us(u8 *);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void light_remove(u32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_remove_us(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern void moby_joint_matrix_us(struct Moby *, s32, void *);
extern void moby_point_position_us(struct Moby *, s32, vu0_q *);
extern void moby_update_bounds_us(struct Moby *);
extern s32 point_in_cuboid_us(void *, s32, void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_angle_us(void);
extern void rand_direction_us(void *, f32, f32);
extern void moby_anim_cut_us(struct Moby *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 raycast_down_height_us(u8 *, s32, s32, f32);
extern s32 ball_damage_pushed_at_joint(struct Moby *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, void *, f32, f32);
extern f32 approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern s32 anim_frame_reached_us(struct Moby *, f32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern void moby_set_triggered(struct Moby *, s32);
extern s32 walker_step_facing_point(struct Moby *, void *);
extern s32 walker_step_with_params(struct Moby *, void *, s32, f32, f32, f32, f32);
extern s32 walker_move_by(struct Moby *, vu0_q *);
extern s32 walker_turn_towards(struct Moby *, f32);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
/* PAL caller order, with the same inputs in each argument register bank. */
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern void sound_stop_us(u32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);

extern f32 final_boss_zero_vector[4] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D66B0, 16");
extern s32 game_mode_current_final_boss;
extern s32 final_boss_hero_death_count_us;
extern s32 D_L20_001D67A8_003CEE88;
extern s32 final_boss_phase_two_started_us;
extern s32 final_boss_defeated_us;
extern s32 final_boss_emitters_stopped_us;
extern f32 D_L20_001DEBFC_003CEE88;
extern f32 D_L20_001DEC00_003CEE88;
extern f32 D_L20_001DEC04_003CEE88;
extern f32 D_L20_001DEC08_003CEE88;
extern f32 D_L20_001DEC0C_003CEE88;
extern f32 D_L20_001DEC10_003CEE88;
extern f32 D_L20_001DEC14_003CEE88;
extern f32 D_L20_001DEC18_003CEE88;
extern f32 D_L20_001DEC1C_003CEE88;
extern f32 D_L20_001DEC20_003CEE88;
extern f32 D_L20_001DEC24_003CEE88;
extern f32 D_L20_001DEC28_003CEE88;
extern s32 frame_counter_final_boss_us;
extern s32 D_L20_001DFD40_003CEE88;
extern struct Moby *D_L20_001E029C_003CEE88;
extern Spot *cuboid_table_final_boss;
extern Spot *D_L20_001E0380_003CEE88;
extern s32 final_boss_death_count_snapshot_us;
extern s32 D_L20_001E2698_003CEE88;
extern Boss D_L20_001E2E80;
extern u8 D_L20_001E9980[];
extern Light final_boss_point_lights_us[];
extern void *map_path_table_final_boss[];
extern u8 *final_boss_particle_texture_lists_us[];
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern s32 D_00142C58[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} FinalBossUpdateData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x710];
    /* 0x710 */ s32 unk_710;
} FinalBossUpdateDataView;




__asm__(".extern D_L20_001D6694, 4");
__asm__(".extern D_L20_001D67A8, 4");
__asm__(".extern D_L20_001DEC2C, 4");
__asm__(".extern D_L20_001DEC30, 4");
__asm__(".extern D_L20_001DEC34, 4");
__asm__(".extern D_L20_001DEBFC_003CEE88, 4");
__asm__(".extern D_L20_001DEC00_003CEE88, 4");
__asm__(".extern D_L20_001DEC04_003CEE88, 4");
__asm__(".extern D_L20_001DEC08_003CEE88, 4");
__asm__(".extern D_L20_001DEC0C_003CEE88, 4");
__asm__(".extern D_L20_001DEC10_003CEE88, 4");
__asm__(".extern D_L20_001DEC14_003CEE88, 4");
__asm__(".extern D_L20_001DEC18_003CEE88, 4");
__asm__(".extern D_L20_001DEC1C_003CEE88, 4");
__asm__(".extern D_L20_001DEC20_003CEE88, 4");
__asm__(".extern D_L20_001DEC24_003CEE88, 4");
__asm__(".extern D_L20_001DEC28_003CEE88, 4");
__asm__(".extern D_L20_001E2698, 4");
__asm__(".extern D_L20_001DFD40, 4");
__asm__(".extern D_L20_001E0380, 4");

/*
 * Update of the final boss: picks its attacks, runs its phases and takes its hits. States 16, 23
 * and 29 are three copies of one charge/burst routine (light, 20-particle ring, sparks,
 * 300-particle blast) with their own bones and constants.
 */
void final_boss_update_us(struct Moby *m) {
    FinalBossOrbDrawGlowRecord *pv;
    f32 joint[4][4] __attribute__((aligned(16)));
    f32 sp40[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    f32 sp70[4] __attribute__((aligned(16)));
    f32 sp80[4] __attribute__((aligned(16)));
    f32 sp90[4] __attribute__((aligned(16)));
    f32 spA0[4] __attribute__((aligned(16)));

    pv = m->pvar;
    if ((((struct FinalBossVars *)pv)->unk_618 != 0) && (m->state != 0x1B)) {
        ((struct FinalBossVars *)pv)->unk_618->collision = ((struct FinalBossVars *)pv)->unk_618->pclass->collision;
        moby_update_bounds_us(((struct FinalBossVars *)pv)->unk_618);
    }
    if ((((struct FinalBossVars *)pv)->unk_67C != 0) && (m->state != 0x1B)) {
        ((struct FinalBossVars *)pv)->unk_67C->collision = ((struct FinalBossVars *)pv)->unk_67C->pclass->collision;
        moby_update_bounds_us(((struct FinalBossVars *)pv)->unk_67C);
    }
    if (final_l20_boss_upkeep_us(m) != 0) {
        moby_remove_us(m);
        return;
    }
    if (game_mode_current_final_boss == 2) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        if (((struct FinalBossVars *)pv)->right_arm != 0) {
            ((struct FinalBossVars *)pv)->right_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pv)->right_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pv)->right_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pv)->right_arm, 1);
        }
        if (((struct FinalBossVars *)pv)->left_arm != 0) {
            ((struct FinalBossVars *)pv)->left_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pv)->left_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pv)->left_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pv)->left_arm, 1);
        }
    } else {
        struct MobyClass *c = m->pclass;
        m->mode_flags &= 0xFFBE;
        m->mode_flags |= c->mode_flags & 0x1000;
        m->collision = c->collision;
    }
    switch (m->behavior) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            f32 *v = (f32 *)&joint[0];
            v[2] = 203.97f;
            v[1] = 152.22f;
            v[0] = 267.92f;
            hero_teleport(&joint[0], &hero_us.rot, 0, 1);
            {
            struct MobyClass *c = m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->mode_flags & 0x1000;
            m->collision = c->collision;
            }
            if (m->cur_seq != 9) {
                moby_anim_blend_us(m, 9, 0, 10);
            }
            moby_set_state(m, 7, 2);
        }
        break;
    case 7:
        if ((pv->unk_638 != 0) && (game_mode_in_cutscene() == 0)) {
            Spot *s;
            void **t;
            {
            struct MobyClass *c = m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->mode_flags & 0x1000;
            m->collision = c->collision;
            }
            s = &D_L20_001E0380_003CEE88[pv->unk_65C];
            hero_teleport(&s->pos, &s->angles, 0, 1);
            final_boss_emitters_stopped_us = 1;
            moby_set_state(m, 0x1B, 2);
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 2);
            }
            t = &map_path_table_final_boss[pv->path_index];
            *(vu0_q *)&m->position = *(vu0_q *)&((struct Moby *)*t)->position;
            moby_anim_cut_us(m, 0xB, 0);
        }
        break;
    case 6:
        if (game_mode_in_cutscene() == 0) {
            final_boss_finish(m);
            moby_remove_us(m);
            return;
        }
        break;
    case 0:
        if (moby_substate_entered(m) != 0) {
            pv->timer = 0;
        }
        if ((pv->target_valid == 1) && (timer_tick_short_us(&pv->timer) != 0)) {
            if (D_L20_001E2E80.moby == 0) {
                D_L20_001E2E80.moby = m;
                D_L20_001E2E80.unk_148 = 0;
            }
            moby_set_state(m, 7, 2);
            if (m->cur_seq != 9) {
                moby_anim_blend_us(m, 9, 0, 10);
            }
            if (!(D_00142C58[0] & 0x2000000)) {
                moby_set_state(m, 4, 2);
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
            }
        }
        if (point_in_cuboid_us(&hero_us.pos, pv->cuboid_index, 0) != 0) {
            final_boss_phase_two_started_us = 1;
            final_boss_defeated_us = 1;
            final_boss_emitters_stopped_us = 1;
            final_boss_finish(m);
            moby_remove_us(m);
            return;
        }
        break;
    case 1:
        if (pv->target_valid == 1) {
            moby_set_state(m, 7, 2);
        } else if (pv->give_up_timer == 0) {
            moby_set_state(m, 2, 0);
        }
        break;
    case 2:
        {
        s32 n;
        if (moby_substate_entered(m) != 0) {
            D_L20_001E2698_003CEE88 = final_boss_hero_death_count_us;
        }
        n = final_boss_death_count_snapshot_us;
        if (pv->unk_648 == 0) {
            f32 *p = camera_volume_add_us(0, 5)->bounds;
            pv->unk_644 = p;
            pv->unk_648 = 1;
            p[0] = 7.0f;
            pv->unk_644[1] = 3.0f;
            n = D_L20_001E2698_003CEE88;
        }
        if ((n == D_L20_001D67A8_003CEE88) && (hero_us.health <= 0)) {
            D_L20_001D67A8_003CEE88 = n + 1;
        }
        if ((pv->target_valid != 1) && (moby_substate_entered(m) == 0)) {
            pv->give_up_timer = rand_int_us(0x244, 0x258);
        }
        }
        break;
    case 3:
        {
        s32 r = enemy_knockback_update(m, pv->unk_160);
        if (r & 1) {
            if (D_L20_001E2E80.moby == m) {
                D_L20_001E2E80.moby = 0;
            }
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            moby_set_state(m, 2, 6);
            if (popup_queue_push_us(D_L20_001E9980, 0xBB) != 0) {
                m->collision = 0;
                m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(m, 1);
                moby_set_state(m, 2, 6);
                popup_queue_show_next_us(D_L20_001E9980);
            }
            return;
        }
        if (r & 2) {
            if (pv->target_valid == 1) {
                if (m->cur_seq != 9) {
                    moby_anim_blend_us(m, 9, 0, 10);
                }
                moby_set_state(m, 7, 2);
                if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) <= 18.0f) {
                    if (m->cur_seq != 0xE) {
                        moby_anim_blend_us(m, 0xE, 0, 6);
                    }
                    moby_set_state(m, 8, -1);
                }
            } else {
                moby_set_state(m, 3, 1);
                pv->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        }
        break;
    case 4:
        break;
    }
    switch (m->state) {
    case 2:
    case 3:
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC08_003CEE88 * 0.0002777777845f, D_L20_001DEC04_003CEE88 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(m, &hero_us.pos);
        if ((m->state_time >= 31) && (popup_queue_push_us(D_L20_001E9980, 0xB9) != 0)) {
            moby_set_state(m, 2, 5);
            popup_queue_show_next_us(D_L20_001E9980);
        }
        break;
    case 5:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (moby_state_entered(m) != 0) {
            pv->unk_5D0 = *(vu0_q *)&m->position;
        }
        if (m->prev_seq != 5) {
            break;
        }
        if (pv->unk_5C8 != 0) {
            if (final_boss_first_arm_shot_frame(m) != 0) {
                moby_point_position_us(((struct FinalBossVars *)pv)->right_arm, 0, joint[0]);
                vec_sub_ba(joint[1], &hero_us.body_center, joint[0]);
                boss_beam_spawn_us(m, joint[0], joint[1], pv->damage_record.damage2, 1);
            }
            if (final_boss_second_arm_shot_frame(m) != 0) {
                moby_point_position_us(((struct FinalBossVars *)pv)->left_arm, 0, joint[0]);
                vec_sub_ab(joint[1], &hero_us.body_center, joint[0]);
                boss_beam_spawn_us(m, joint[0], joint[1], pv->damage_record.damage2, 1);
            }
        }
        f = moby_anim_frame_number(m);
        *(vu0_q *)joint[0] = *(vu0_q *)&m->position;
        if ((f > 115.0f) && (f < 124.0f)) {
            approach_eased_us(joint[0] + 2, &pv->z_speed, ((vu0_v4 *) pv)[93].z + 10.0f, 0.02222222276f, 0.02500000037f, 0.1666666716f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            approach_eased_us(joint[0] + 2, &pv->z_speed, t5, 0.04166666791f, 0.04166666791f, 0.3333333433f);
        } else {
            pv->z_speed = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            vec_set_length_us(joint[1], (u8 *)&m->matrix[1], -(3.5f / den));
            vec_add_ba(joint[0], joint[0], joint[1]);
            vec_sub_ba(joint[1], joint[0], (u8 *)&m->position);
            walker_move_by(m, joint[1]);
        } else {
            f32 g = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            if (g < m->position.z) {
                m->position.z = m->position.z - 0.06666667014f;
                if (m->position.z < g) {
                    m->position.z = g;
                }
            }
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 0x15, -1);
            if (m->cur_seq != 0x23) {
                moby_anim_blend_us(m, 0x23, 0, 15);
            }
        }
        }
        break;
    case 32:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (moby_state_entered(m) != 0) {
            pv->unk_5D0 = *(vu0_q *)&m->position;
        }
        if (m->prev_seq != 5) {
            break;
        }
        if (pv->unk_5C8 != 0) {
            if (final_boss_first_arm_shot_frame(m) != 0) {
                moby_point_position_us(((struct FinalBossVars *)pv)->right_arm, 0, joint[0]);
                vec_sub_ba(joint[1], &hero_us.body_center, joint[0]);
                boss_beam_spawn_us(m, joint[0], joint[1], pv->damage_record.damage2, 1);
            }
            if (final_boss_second_arm_shot_frame(m) != 0) {
                moby_point_position_us(((struct FinalBossVars *)pv)->left_arm, 0, joint[0]);
                vec_sub_ab(joint[1], &hero_us.body_center, joint[0]);
                boss_beam_spawn_us(m, joint[0], joint[1], pv->damage_record.damage2, 1);
            }
        }
        f = moby_anim_frame_number(m);
        *(vu0_q *)joint[0] = *(vu0_q *)&m->position;
        if ((f > 115.0f) && (f < 124.0f)) {
            approach_eased_us(joint[0] + 2, &pv->z_speed, ((vu0_v4 *) pv)[93].z + 10.0f, 0.02222222276f, 0.02500000037f, 0.1666666716f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            approach_eased_us(joint[0] + 2, &pv->z_speed, t5, 0.02777777798f, 0.04166666791f, 0.25f);
        } else {
            pv->z_speed = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            vec_set_length_us(joint[1], (u8 *)&m->matrix[1], -(7.0f / den));
            vec_add_ba(joint[0], joint[0], joint[1]);
            vec_sub_ba(joint[1], joint[0], (u8 *)&m->position);
            walker_move_by(m, joint[1]);
        } else {
            f32 g = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            if (g < m->position.z) {
                m->position.z = m->position.z - 0.06666667014f;
                if (m->position.z < g) {
                    m->position.z = g;
                }
            }
        }
        if (m->anim_flags & 2) {
            if (pv->unk_670 == 0xA) {
                if (m->cur_seq != 0xE) {
                    moby_anim_blend_us(m, 0xE, 0, 8);
                }
                moby_set_state(m, 8, -1);
            } else {
                moby_set_state(m, 0x15, -1);
                if (m->cur_seq != 0x23) {
                    moby_anim_blend_us(m, 0x23, 0, 18);
                }
            }
        }
        }
        break;
    case 6:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (moby_state_entered(m) != 0) {
            pv->unk_5D0 = *(vu0_q *)&m->position;
        }
        if (m->prev_seq != 7) {
            break;
        }
        if (pv->unk_5C8 != 0) {
            if (final_boss_first_arm_shot_frame(m) != 0) {
                moby_point_position_us(((struct FinalBossVars *)pv)->right_arm, 0, joint[0]);
                vec_sub_ba(joint[1], &hero_us.body_center, joint[0]);
                boss_beam_spawn_us(m, joint[0], joint[1], pv->damage_record.damage2, 1);
            }
            if (final_boss_second_arm_shot_frame(m) != 0) {
                moby_point_position_us(((struct FinalBossVars *)pv)->left_arm, 0, joint[0]);
                vec_sub_ab(joint[1], &hero_us.body_center, joint[0]);
                boss_beam_spawn_us(m, joint[0], joint[1], pv->damage_record.damage2, 1);
            }
        }
        f = moby_anim_frame_number(m);
        *(vu0_q *)joint[0] = *(vu0_q *)&m->position;
        if ((f > 115.0f) && (f < 124.0f)) {
            approach_eased_us(joint[0] + 2, &pv->z_speed, ((vu0_v4 *) pv)[93].z + 10.0f, 0.02222222276f, 0.02500000037f, 0.1666666716f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            approach_eased_us(joint[0] + 2, &pv->z_speed, t5, 0.02777777798f, 0.04166666791f, 0.25f);
        } else {
            pv->z_speed = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            vec_set_length_us(joint[1], (u8 *)&m->matrix[1], 3.5f / den);
            vec_add_ba(joint[0], joint[0], joint[1]);
            vec_sub_ba(joint[1], joint[0], (u8 *)&m->position);
            walker_move_by(m, joint[1]);
        } else {
            f32 g = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            if (g < m->position.z) {
                m->position.z = m->position.z - 0.06666667014f;
                if (m->position.z < g) {
                    m->position.z = g;
                }
            }
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 0x15, -1);
            if (m->cur_seq != 0x23) {
                moby_anim_blend_us(m, 0x23, 0, 15);
            }
        }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC00_003CEE88 * 0.0002777777845f, D_L20_001DEBFC_003CEE88 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(m, &hero_us.pos);
        if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) <= 16.0f) {
            if (angle_between_us(m->rotation.z, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y)) < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
                if (m->cur_seq != 0xE) {
                    moby_anim_blend_us(m, 0xE, 0, 10);
                }
                moby_set_state(m, 8, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->unk_300 = 0;
            pv->unk_304 = 0;
            pv->unk_308 = 0;
        }
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0xF) {
                moby_anim_blend_us(m, 0xF, 0, 1);
            }
            moby_set_state(m, 9, -1);
        }
        if ((anim_frame_reached_us(m, 120.0f) != 0) && (m->prev_seq == 0xE) && (pv->unk_5CC >= 2)) {
            moby_play_sound_us(0xE, 0, m);
            vec_set_length_us(joint[0], (u8 *)&m->matrix[1], 2.0f);
            vec_add_ab(joint[0], joint[0], (u8 *)&m->position);
            ((struct FinalBossVars *)pv)->unk_300 = moby_spawn_us(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pv)->unk_300, m);
            *(vu0_q *)&((struct FinalBossVars *)pv)->unk_300->position = *(vu0_q *)joint[0];
            moby_anim_cut_us(((struct FinalBossVars *)pv)->unk_300, 0, m->prev_key);
        }
        if ((anim_frame_reached_us(m, 125.0f) != 0) && (m->prev_seq == 0xE) && (pv->unk_5CC >= 2)) {
            moby_play_sound_us(0xE, 0, m);
            vec_set_length_us(joint[0], (u8 *)&m->matrix[1], -2.0f);
            vec_add_ab(joint[0], joint[0], (u8 *)&m->position);
            ((struct FinalBossVars *)pv)->unk_304 = moby_spawn_us(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pv)->unk_304, m);
            *(vu0_q *)&((struct FinalBossVars *)pv)->unk_304->position = *(vu0_q *)joint[0];
            moby_anim_cut_us(((struct FinalBossVars *)pv)->unk_304, 0, m->prev_key);
        }
        if ((anim_frame_reached_us(m, 115.0f) != 0) && (m->prev_seq == 0xE) && (pv->unk_5CC != 2)) {
            moby_play_sound_us(0xE, 0, m);
            vec_set_length_us(joint[0], (u8 *)&m->matrix, 2.0f);
            vec_add_ab(joint[0], joint[0], (u8 *)&m->position);
            ((struct FinalBossVars *)pv)->unk_308 = moby_spawn_us(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pv)->unk_308, m);
            *(vu0_q *)&((struct FinalBossVars *)pv)->unk_308->position = *(vu0_q *)joint[0];
            moby_anim_cut_us(((struct FinalBossVars *)pv)->unk_308, 0, m->prev_key);
        }
        break;
    case 9:
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (m->state_time >= 6) {
            if (((struct FinalBossVars *)pv)->unk_300 != 0) {
                ((struct FinalBossVars *)pv)->unk_300->class_byte = 1;
            }
            if (((struct FinalBossVars *)pv)->unk_304 != 0) {
                ((struct FinalBossVars *)pv)->unk_304->class_byte = 1;
            }
            if (((struct FinalBossVars *)pv)->unk_308 != 0) {
                ((struct FinalBossVars *)pv)->unk_308->class_byte = 1;
            }
            if ((pv->unk_61C == 1) || (pv->unk_61C == 3)) {
                if (m->cur_seq != 0x11) {
                    moby_anim_blend_us(m, 0x11, 1, 5);
                }
            } else {
                if (m->cur_seq != 0x10) {
                    moby_anim_blend_us(m, 0x10, 1, 5);
                }
            }
            moby_set_state(m, 0xA, -1);
        }
        break;
    case 10:
        {
        f32 f;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.25f, 1.666666746f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if ((anim_frame_reached_us(m, 127.0f) != 0) && ((u32)(m->prev_seq - 0x10) < 2)) {
            if (pv->unk_5CC == 1) {
                pv->unk_61C++;
                if (pv->unk_61C >= 4) {
                    pv->unk_61C = 0;
                    if (m->cur_seq != 0x1C) {
                        moby_anim_blend_us(m, 0x1C, 2, 15);
                    }
                    moby_set_state(m, 0xB, -1);
                } else {
                    if (m->cur_seq != 0xE) {
                        moby_anim_blend_us(m, 0xE, 0, 8);
                    }
                    moby_set_state(m, 8, -1);
                }
            } else if (pv->unk_5CC == 2) {
                pv->unk_61C++;
                if (pv->unk_61C >= 2) {
                    pv->unk_61C = 0;
                    if (m->cur_seq != 0x1C) {
                        moby_anim_blend_us(m, 0x1C, 2, 15);
                    }
                    moby_set_state(m, 0xB, -1);
                } else {
                    if (m->cur_seq != 0xE) {
                        moby_anim_blend_us(m, 0xE, 0, 8);
                    }
                    moby_set_state(m, 8, -1);
                }
            } else {
                pv->unk_61C = 0;
                if (m->cur_seq != 0x1C) {
                    moby_anim_blend_us(m, 0x1C, 2, 15);
                }
                moby_set_state(m, 0xB, -1);
            }
            if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) < 5.0f) {
                pv->unk_670 = 0xA;
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, -1);
            }
            if ((pv->unk_638 != 0) && (popup_queue_push_us(D_L20_001E9980, 0xBA) != 0)) {
                moby_set_state(m, 2, 7);
                popup_queue_show_next_us(D_L20_001E9980);
            }
        }
        f = moby_anim_frame_number(m);
        if ((f > 112.0f) && (f < 118.0f) && ((u32)(m->prev_seq - 0x10) < 2)) {
            if (m->prev_seq == 0x10) {
                ball_damage_pushed_at_joint(m, 0, 0.5f, 1, pv->damage_record.damage, 3.0f, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(m, 1, 0.5f, 1, pv->damage_record.damage, 3.0f, 0, 1, 0);
            }
        }
        }
        break;
    case 11:
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, 0, 8);
            }
            moby_set_state(m, 0x13, -1);
        }
        break;
    case 13:
        {
        f32 f;
        if (m->anim_flags & 2) {
            m->anim_speed = 1.0f;
            if (m->cur_seq != 0xC) {
                moby_anim_blend_us(m, 0xC, 0, 3);
            }
            moby_set_state(m, 0x10, -1);
            if (pv->unk_638 != 0) {
                final_boss_emitters_stopped_us = 1;
                moby_set_state(m, 0x1B, -1);
                if (m->cur_seq != 0xB) {
                    moby_anim_blend_us(m, 0xB, 0, 2);
                }
            }
        }
        f = moby_anim_frame_number(m);
        if ((f > 112.0f) && (f < 117.0f) && (m->prev_seq == 0xA)) {
            m->anim_speed = 0.77f;
            walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
            m->position.z = m->position.z + 0.4166666865f;
        } else {
            m->anim_speed = 1.0f;
        }
        }
        break;
    case 14:
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (m->state_time >= 61) {
            if (m->cur_seq != 0xC) {
                moby_anim_blend_us(m, 0xC, 0, 6);
            }
            moby_set_state(m, 0x10, -1);
        }
        break;
    case 18:
        {
        f32 f;
        if (m->anim_flags & 2) {
            pv->unk_5EC = 0;
            m->position.z = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            if ((u32)(m->prev_state - 0x10) < 2) {
                moby_set_state(m, 0x22, -1);
                if (m->cur_seq != 0x1C) {
                    moby_anim_blend_us(m, 0x1C, 0, 15);
                }
            } else {
                if (m->cur_seq != 0x11) {
                    moby_anim_blend_us(m, 0x11, 0, 10);
                }
                moby_set_state(m, 0x17, -1);
            }
            if ((pv->damage_record.health < 400.0f) && (pv->unk_610 == 0)) {
                if (m->cur_seq != 9) {
                    moby_anim_blend_us(m, 9, 0, 8);
                }
                moby_set_state(m, 0x19, -1);
            }
        }
        f = moby_anim_frame_number(m);
        if ((f > 119.0f) && (f < 123.0f) && (m->prev_seq == 0xD)) {
            f32 g;
            f32 t;
            walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
            g = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
            t = m->position.z - 0.5333333611f;
            m->position.z = t;
            if (t < g) {
                m->position.z = g;
            }
        }
        }
        break;
    case 34:
        if (moby_state_entered(m) != 0) {
            m->anim_speed = 0.8f;
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0x11) {
                moby_anim_blend_us(m, 0x11, 0, 10);
            }
            moby_set_state(m, 0x17, -1);
        }
        break;
    case 16:
        {
        f32 f;
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (moby_state_entered(m) != 0) {
            pv->glow = 0.0f;
            pv->timer2 = 0;
            pv->unk_5E0 = rand_below_us(2);
            if (pv->unk_5CC == 2) {
                pv->unk_5E0 = 1;
            }
            pv->glow_light = -1;
        }
        if (pv->glow_light == -1) {
            if (moby_anim_frame_number(m) < 163.0f) {
                pv->glow_light = light_add_floats((u8 *)&m->position, pv->glow * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            moby_point_position_us(m, 3, joint[0]);
            l = &final_boss_point_lights_us[pv->glow_light];
            l->u.pos = *(vu0_q *)joint[0];
            l->u.v.w = pv->glow * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pv->unk_5E0 == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pv->damage_record.health < 400.0f) && (pv->unk_610 == 0)) {
            if (m->cur_seq != 0xD) {
                moby_anim_blend_us(m, 0xD, 0, 10);
            }
            moby_set_state(m, 0x12, -1);
        }
        if (timer_tick_us(&pv->timer2) == 0) {
            f32 ang;
            s32 k;
            timer_tick_us(&pv->timer3);
            draw_callback_add(final_boss_draw_charge_flare, m);
            moby_point_position_us(m, 3, joint[0]);
            *(vu0_q *)joint[3] = 0;
            *(vu0_q *)sp40 = *(vu0_q *)joint[0];
            joint[3][0] = 0.3f;
            joint[3][1] = -1.0f;
            joint[3][3] = 1.0f;
            *(vu0_q *)sp70 = *(vu0_q *)&m->matrix[0];
            *(vu0_q *)sp80 = *(vu0_q *)&m->matrix[1];
            vec_rotate_axis_us(joint[3], sp70, sp80, DEG_TO_RAD(20.0f));
            qzero(sp90);
            *(vu0_q *)joint[2] = *(vu0_q *)joint[3];
            vec_scale_us(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
                vec_scale_us(velocity, joint[2], rand_range_us(0.2000000179f, 0.2666666806f));
                vec_add_ab(velocity, velocity, sp90);
                position[0] = sp40[0] + rand_range_signed_us(0.0f, 0.3f);
                position[1] = sp40[1] + rand_range_signed_us(0.0f, 0.3f);
                position[2] = sp40[2] + rand_range_signed_us(0.0f, 0.3f);
                n = rand_range_signed_us(1.0f, 2.0f);
                p = particle_spawn_smoke_us(position, 0.0f, 1.0f, 1.01f, rand_range_us(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector, 0x7F000000, 0);
                if (p != 0) {
                    struct FinalBossRecord *q;
                    p[3] = 0x44;
                    ((FinalBossUpdateData *)p)->unk_0A = 60;
                    p[9] = 0x44;
                    q = (struct FinalBossRecord *)(p + 0x20);
                    q->unk_1C = 5.0f;
                    q->unk_04 = 3;
                    q->unk_08[2] = 0x30;
                    q->unk_08[3] = p[0xA];
                }
                position[0] = sp40[0] + rand_range_signed_us(0.0f, 0.6f);
                position[1] = sp40[1] + rand_range_signed_us(0.0f, 0.6f);
                position[2] = sp40[2] + rand_range_signed_us(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                r = rand_range_us(0.2f, 1.75f);
                vec_sub_ab(position, position, velocity);
                p = particle_spawn_ember_us(position, velocity, 6, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    quaternion_from_axis_angle_us(joint[1], sp70, ang);
                    quat_rotate_vec_us(joint[2], joint[3], joint[1]);
                }
            }
        }
        if (m->anim_flags & 2) {
            if (pv->unk_5EC < 3) {
                if (m->cur_seq != 0xB) {
                    moby_anim_blend_us(m, 0xB, 0, 3);
                }
                moby_set_state(m, 0x11, -1);
                pv->unk_5EC++;
            } else {
                if (m->cur_seq != 0xD) {
                    moby_anim_blend_us(m, 0xD, 0, 9);
                }
                moby_set_state(m, 0x12, -1);
            }
            if ((pv->unk_5CC == 2) && (pv->unk_5EC >= 2)) {
                if (m->cur_seq != 0xD) {
                    moby_anim_blend_us(m, 0xD, 0, 9);
                }
                moby_set_state(m, 0x12, -1);
            }
        }
        f = moby_anim_frame_number(m);
        if ((m->prev_seq != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pv->glow + 0.01333333459f;
            e = t * 262500.0f;
            pv->glow = t;
            moby_point_position_us(m, 3, joint[0]);
            if (rand_below_us(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed_us(1.0f, -1.0f);
                p = particle_spawn_ember_us(joint[0], final_boss_zero_vector, 15, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][1];
                }
            }
            joint[1][0] = joint[0][0] + rand_range_signed_us(0.0f, 0.04f);
            joint[1][1] = joint[0][1] + rand_range_signed_us(0.0f, 0.04f);
            joint[1][2] = joint[0][2] + rand_range_signed_us(0.0f, 0.04f);
            if (rand_below_us(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                q = joint[1];
                n = rand_range_signed_us(1.0f, -1.0f);
                p = particle_spawn_ember_us(q, final_boss_zero_vector, 15, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (rand_below_us(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                rand_direction_us(joint[2], pv->glow * 0.08333333582f, pv->glow * 0.1166666746f);
                p = particle_spawn_sprite_us(joint[0], joint[2], 15, 0, rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * pv->glow, pv->glow * 2100.0f, 0.00405555591f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
                n = rand_range_signed_us(2.0f, 5.0f);
                p = particle_spawn_sprite_us(joint[0], joint[2], 15, 0, n, 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f * pv->glow, pv->glow * 4200.0f, 0.00405555591f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (m->prev_seq != 0xC)) {
            m->anim_speed = 0.2f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (m->prev_seq == 0xC)) {
            m->anim_speed = 0.06f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (m->prev_seq == 0xC)) {
            m->anim_speed = 3.0f;
        }
        if ((f > 165.0f) && (m->prev_seq == 0xC)) {
            m->anim_speed = 0.8f;
        }
        if (anim_frame_reached_us(m, 165.0f) != 0) {
            struct Moby *o;
            s32 i;
            if (pv->glow_light != -1) {
                light_remove(pv->glow_light);
            }
            pv->glow_light = -1;
            if (pv->unk_5E0 == 0) {
                o = moby_spawn_us(0x1AF1, 0xD90);
            } else if (pv->unk_5E0 == 1) {
                o = moby_spawn_us(0x1CDA, 0xD50);
            } else if (pv->unk_5E0 == 2) {
                o = moby_spawn_us(0x1CDB, 0xD50);
            } else {
                o = moby_spawn_us(0x1AF1, 0xD90);
            }
            *(vu0_q *)joint[0] = *(vu0_q *)&m->position;
            joint[0][2] += 1.0f;
            shockwave_ring_spawn_us(m, final_boss_zero_vector, joint[0]);
            o->update_dist = 0xFF;
            *(u16 *)&o->draw_dist = 0xFF;
            o->in_view = 1;
            o->parent = m;
            *(vu0_q *)&o->position = *(vu0_q *)&m->position;
            *(vu0_q *)&o->rotation = *(vu0_q *)&m->rotation;
            o->light = m->light;
            o->position.z += 1.5f;
            vec_set_length_us(joint[1], (u8 *)&m->matrix, 2.0f);
            vec_add_ba((u8 *)&o->position, joint[1], (u8 *)&o->position);
            pv->timer2 = 25;
            pv->timer3 = 6;
            D_L20_001E2E80.unk_40 = 0.1f;
            D_L20_001E2E80.unk_48 = 90;
            D_L20_001E2E80.unk_20 = 0.2f;
            D_L20_001E2E80.unk_28 = 60;
            D_L20_001E2E80.unk_2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                moby_point_position_us(m, 3, joint[2]);
                rand_direction_us(joint[3], 0.5f, 0.5833333731f);
                n = rand_range_signed_us(2.0f, 3.0f);
                p = particle_spawn_sprite_us(joint[2], joint[3], 60, 0, n, 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * pv->glow, pv->glow * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed_us(2.0f, 3.0f);
                p = particle_spawn_sprite_us(joint[2], joint[3], 60, c, n2, 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 1.25f * pv->glow, pv->glow * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 19:
        if (anim_frame_reached_us(m, 125.0f) != 0) {
            pv->unk_5E4 = 0;
            moby_set_state(m, 0x15, -1);
            if (m->cur_seq != 0x23) {
                moby_anim_blend_us(m, 0x23, 0, 18);
            }
            if (angle_between_us(m->rotation.z, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y)) > DEG_TO_RAD(45.0f)) {
                moby_set_state(m, 5, -1);
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 8);
                }
            }
            if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) < 5.0f) {
                pv->unk_670 = 0x13;
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, -1);
            }
        }
        if ((anim_frame_reached_us(m, 120.0f) != 0) && (m->prev_seq == 0x12)) {
            ((struct FinalBossVars *)pv)->right_arm->mode_flags &= 0xFFBE;
            ((struct FinalBossVars *)pv)->right_arm->mode_flags |= ((struct FinalBossVars *)pv)->right_arm->pclass->mode_flags & 0x1000;
            ((struct FinalBossVars *)pv)->right_arm->collision = ((struct FinalBossVars *)pv)->right_arm->pclass->collision;
            ((struct FinalBossVars *)pv)->left_arm->mode_flags &= 0xFFBE;
            ((struct FinalBossVars *)pv)->left_arm->mode_flags |= ((struct FinalBossVars *)pv)->left_arm->pclass->mode_flags & 0x1000;
            ((struct FinalBossVars *)pv)->left_arm->collision = ((struct FinalBossVars *)pv)->left_arm->pclass->collision;
        }
        break;
    case 20:
        if (m->state_time >= 2) {
            moby_set_state(m, 0x15, -1);
            if (m->cur_seq != 0x23) {
                moby_anim_blend_us(m, 0x23, 0, 15);
            }
        }
        pv->unk_418 = D_L20_001DEC14_003CEE88 * DEG_TO_RAD(1.0f);
        pv->unk_498 = D_L20_001DEC18_003CEE88 * DEG_TO_RAD(1.0f);
        pv->unk_514 = D_L20_001DEC1C_003CEE88 * DEG_TO_RAD(1.0f);
        pv->unk_510 = D_L20_001DEC20_003CEE88 * DEG_TO_RAD(1.0f);
        pv->unk_518 = D_L20_001DEC28_003CEE88 * DEG_TO_RAD(1.0f);
        pv->unk_590 = D_L20_001DEC24_003CEE88 * DEG_TO_RAD(1.0f);
        break;
    case 21:
        {
        f32 g;
        if (moby_state_entered(m) != 0) {
            m->anim_speed = 1.5f;
            pv->unk_630 = 0.0f;
        }
        g = raycast_down_height_us((u8 *)&m->position, 0, 0, 0.5f);
        if (g < m->position.z) {
            m->position.z = m->position.z - 0.06666667014f;
            if (m->position.z < g) {
                m->position.z = g;
            }
        }
        if (m->prev_seq == 0x23) {
            s32 h;
            struct SoundSlot *s;
            s32 bit;
            angle_sub_us(fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y), m->rotation.z);
            angle_between_us(m->rotation.z, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
            h = pv->sound_slot;
            if ((h == -1) || (s = (struct SoundSlot *)(sound_slots_base_us + (h << 7)), s->owner != m) || (s->state == 0)) {
                pv->sound_slot = class_sound_play(0, 4, m, 0x1CB4);
            }
            if (m->state_time >= 181) {
                s32 h;
                if ((pv->sound_slot) != -1) {
                    s = (struct SoundSlot *)(sound_slots_base_us + ((pv->sound_slot) << 7));
                    if ((s->owner == m) && (s->state != 0)) {
                        sound_stop_us(pv->sound_slot);
                    }
                }
                pv->sound_slot = -1;
                pv->unk_5C8 = 0;
                if (pv->unk_5C4 == 0) {
                    moby_set_state(m, 5, -1);
                    if (m->cur_seq != 5) {
                        moby_anim_blend_us(m, 5, 0, 8);
                    }
                    if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) < 5.0f) {
                        pv->unk_670 = 0x15;
                        if (m->cur_seq != 5) {
                            moby_anim_blend_us(m, 5, 0, 10);
                        }
                        moby_set_state(m, 0x20, -1);
                    }
                    pv->unk_5C4++;
                } else if (pv->unk_5C4 == 1) {
                    if (m->cur_seq != 7) {
                        moby_anim_blend_us(m, 7, 0, 8);
                    }
                    moby_set_state(m, 6, -1);
                    if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) < 5.0f) {
                        pv->unk_670 = 0x13;
                        if (m->cur_seq != 5) {
                            moby_anim_blend_us(m, 5, 0, 10);
                        }
                        moby_set_state(m, 0x20, -1);
                    }
                    pv->unk_5C4++;
                } else {
                    moby_set_state(m, 0x16, -1);
                    if (m->cur_seq != 0x16) {
                        moby_anim_blend_us(m, 0x16, 0, 6);
                    }
                }
                if ((pv->unk_638 != 0) && (popup_queue_push_us(D_L20_001E9980, 0xBA) != 0)) {
                    m->collision = 0;
                    m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    moby_set_state(m, 2, 7);
                    popup_queue_show_next_us(D_L20_001E9980);
                }
            }
            if ((pv->damage_record.health < 400.0f) && (pv->unk_610 == 0)) {
                moby_set_state(m, 0x16, -1);
                if (m->cur_seq != 0x16) {
                    moby_anim_blend_us(m, 0x16, 0, 6);
                }
            }
            bit = D_L20_001DFD40_003CEE88 & 1;
            if (bit == (((s32)m >> 8) & 1)) {
                f32 d;
                f32 z;
                f32 f;
                f32 a;
                moby_joint_matrix_us(((struct FinalBossVars *)pv)->right_arm, 0, joint);
                *(vu0_q *)sp40 = *(vu0_q *)joint[3];
                vec_sub_ab(position, &hero_us.body_center, sp40);
                z = position[2];
                d = vec_length_xy_us(position);
                a = m->rotation.z;
                a = angle_add_us(a, fast_cos_us(pv->unk_630));
                position[0] = fast_cos_us(a) * d;
                position[1] = fast_sin_us(a) * d;
                position[2] = z;
                *(vu0_q *)velocity = *(vu0_q *)position;
                boss_beam_spawn_us(m, sp40, velocity, pv->damage_record.damage2, 1);
                if ((D_L20_001DFD40_003CEE88 & 1) == bit) {
                    f32 d;
                    f32 z;
                    f32 a;
                    moby_joint_matrix_us(((struct FinalBossVars *)pv)->left_arm, 0, joint);
                    *(vu0_q *)sp40 = *(vu0_q *)joint[3];
                    vec_sub_ab(position, &hero_us.body_center, sp40);
                    z = position[2];
                    d = vec_length_xy_us(position);
                    a = m->rotation.z;
                    a = angle_sub_us(a, fast_cos_us(pv->unk_630));
                    position[0] = fast_cos_us(a) * d;
                    position[1] = fast_sin_us(a) * d;
                    position[2] = z;
                    *(vu0_q *)velocity = *(vu0_q *)position;
                    boss_beam_spawn_us(m, sp40, velocity, pv->damage_record.damage2, 1);
                }
            }
            pv->unk_630 = pv->unk_630 + 0.035f;
            if (pv->unk_630 >= 6.0f) {
                pv->unk_630 = 0.0f;
            }
        }
        }
        break;
    case 22:
        if (moby_state_entered(m) != 0) {
            pv->unk_5C4 = 0;
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0x11) {
                moby_anim_blend_us(m, 0x11, 0, 10);
            }
            moby_set_state(m, 0x17, -1);
            if (pv->unk_5CC != 1) {
                if (m->cur_seq != 0xA) {
                    moby_anim_blend_us(m, 0xA, 0, 7);
                }
                moby_set_state(m, 0xD, -1);
            }
            if ((pv->damage_record.health < 400.0f) && (pv->unk_610 == 0)) {
                if (m->cur_seq != 9) {
                    moby_anim_blend_us(m, 9, 0, 8);
                }
                moby_set_state(m, 0x19, -1);
            }
        }
        if ((anim_frame_reached_us(m, 125.0f) != 0) && (m->prev_seq == 0x16)) {
            ((struct FinalBossVars *)pv)->right_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pv)->right_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pv)->right_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pv)->right_arm, 1);
            ((struct FinalBossVars *)pv)->left_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pv)->left_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pv)->left_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pv)->left_arm, 1);
        }
        break;
    case 23:
        {
        f32 f;
        if (moby_state_entered(m) != 0) {
            pv->glow = 0.0f;
            pv->glow_light = -1;
            pv->timer2 = 0;
            pv->unk_5E0 = 0;
        }
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (pv->glow_light == -1) {
            pv->glow_light = light_add_floats((u8 *)&m->position, pv->glow * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            Light *l;
            moby_point_position_us(m, 9, joint[0]);
            l = &final_boss_point_lights_us[pv->glow_light];
            l->u.pos = *(vu0_q *)joint[0];
            l->u.v.w = pv->glow * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
        }
        if (timer_tick_us(&pv->timer2) == 0) {
            f32 ang;
            s32 k;
            timer_tick_us(&pv->timer3);
            draw_callback_add(final_boss_draw_charge_flare, m);
            moby_point_position_us(m, 9, joint[0]);
            *(vu0_q *)joint[3] = 0;
            *(vu0_q *)sp40 = *(vu0_q *)joint[0];
            joint[3][0] = 0.3f;
            joint[3][1] = -1.0f;
            joint[3][3] = 1.0f;
            *(vu0_q *)sp70 = *(vu0_q *)&m->matrix[0];
            *(vu0_q *)sp80 = *(vu0_q *)&m->matrix[1];
            vec_rotate_axis_us(joint[3], sp70, sp80, DEG_TO_RAD(20.0f));
            qzero(sp90);
            *(vu0_q *)joint[2] = *(vu0_q *)joint[3];
            vec_scale_us(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
                vec_scale_us(velocity, joint[2], rand_range_us(0.2000000179f, 0.2666666806f));
                vec_add_ab(velocity, velocity, sp90);
                position[0] = sp40[0] + rand_range_signed_us(0.0f, 0.3f);
                position[1] = sp40[1] + rand_range_signed_us(0.0f, 0.3f);
                position[2] = sp40[2] + rand_range_signed_us(0.0f, 0.3f);
                n = rand_range_signed_us(1.0f, 2.0f);
                p = particle_spawn_smoke_us(position, 0.0f, 1.0f, 1.01f, rand_range_us(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector, 0x7F000000, 0);
                if (p != 0) {
                    struct FinalBossRecord *q;
                    p[3] = 0x44;
                    ((FinalBossUpdateData *)p)->unk_0A = 60;
                    p[9] = 0x44;
                    q = (struct FinalBossRecord *)(p + 0x20);
                    q->unk_1C = 5.0f;
                    q->unk_04 = 3;
                    q->unk_08[2] = 0x30;
                    q->unk_08[3] = p[0xA];
                }
                position[0] = sp40[0] + rand_range_signed_us(0.0f, 0.6f);
                position[1] = sp40[1] + rand_range_signed_us(0.0f, 0.6f);
                position[2] = sp40[2] + rand_range_signed_us(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                r = rand_range_us(0.2f, 1.75f);
                vec_sub_ab(position, position, velocity);
                p = particle_spawn_ember_us(position, velocity, 6, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    quaternion_from_axis_angle_us(joint[1], sp70, ang);
                    quat_rotate_vec_us(joint[2], joint[3], joint[1]);
                }
            }
        }
        if (anim_frame_reached_us(m, 127.0f) != 0) {
            if (pv->glow_light != -1) {
                light_remove(pv->glow_light);
            }
            pv->glow_light = -1;
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 25);
            }
            moby_set_state(m, 0x18, -1);
        }
        f = moby_anim_frame_number(m);
        if ((m->prev_seq != 0x11) || (f < 114.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pv->glow + 0.02500000224f;
            e = t * 262500.0f;
            pv->glow = t;
            moby_point_position_us(m, 1, joint[0]);
            if (rand_below_us(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                }
                n = rand_range_signed_us(1.0f, -1.0f);
                p = particle_spawn_ember_us(joint[0], final_boss_zero_vector, 15, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][1];
                }
            }
            joint[1][0] = joint[0][0] + rand_range_signed_us(0.0f, 0.04f);
            joint[1][1] = joint[0][1] + rand_range_signed_us(0.0f, 0.04f);
            joint[1][2] = joint[0][2] + rand_range_signed_us(0.0f, 0.04f);
            if (rand_below_us(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                }
                q = joint[1];
                n = rand_range_signed_us(1.0f, -1.0f);
                p = particle_spawn_ember_us(q, final_boss_zero_vector, 15, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (rand_below_us(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                rand_direction_us(joint[2], pv->glow * 0.08333333582f, pv->glow * 0.1166666746f);
                p = particle_spawn_sprite_us(joint[0], joint[2], 15, 0, rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * pv->glow, pv->glow * 2100.0f, 0.00405555591f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
                n = rand_range_signed_us(2.0f, 5.0f);
                p = particle_spawn_sprite_us(joint[0], joint[2], 15, 0, n, 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f * pv->glow, pv->glow * 4200.0f, 0.00405555591f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 112.0f) || (m->prev_seq != 0x11)) {
            m->anim_speed = 0.5f;
        } else {
            m->anim_speed = 1.0f;
        }
        if (anim_frame_reached_us(m, 114.0f) != 0) {
            s32 i; f32 rate = 0.1666666716f;
            moby_point_position_us(m, 1, joint[0]);
            for (i = 0; i < 1; i++) {
                f32 w;
                *(vu0_q *)joint[1] = *(vu0_q *)&hero_us.body_center;
                if (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) > 6.0f) {
                    vec_sub_ab(joint[2], (u8 *)&m->position, &hero_us.pos);
                    vec_set_length_us(joint[2], joint[2], 5.0f);
                    vec_add_ab(joint[1], joint[2], joint[1]);
                }
                w = vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) * 3.0f * 0.0002777777845f;
                if (w < 0.009722222574f) {
                    w = 0.009722222574f;
                }
                vec_sub_ab(joint[2], joint[1], joint[0]);
                joint[2][2] = 0.0f;
                vec_set_length_us(joint[2], joint[2], rate);
                joint[2][2] = ballistic_launch_vz(joint[0], joint[1], 0, rate, -w);
                moby_play_sound_us(0x13, 0, m);
                energy_ball_spawn(m, joint[2], joint[0], w);
            }
        }
        }
        break;
    case 24:
        if (m->state_time >= 11) {
            if (pv->unk_634 < 5) {
                pv->unk_634 = pv->unk_634 + 1;
                moby_set_state(m, 0x17, -1);
                if (m->cur_seq != 0x11) {
                    moby_anim_blend_us(m, 0x11, 0, 10);
                }
            } else {
                moby_set_state(m, 0x21, -1);
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 10);
                }
            }
        }
        break;
    case 33:
        if (m->anim_flags & 2) {
            pv->unk_634 = 0;
            if (m->cur_seq != 9) {
                moby_anim_blend_us(m, 9, 0, 10);
            }
            moby_set_state(m, 0x19, -1);
            if (pv->unk_5CC != 4) {
                moby_set_state(m, 7, -1);
            }
            if ((pv->unk_638 != 0) && (popup_queue_push_us(D_L20_001E9980, 0xBA) != 0)) {
                m->collision = 0;
                m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(m, 1);
                moby_set_state(m, 2, 7);
                popup_queue_show_next_us(D_L20_001E9980);
            }
        }
        break;
    case 17:
        {
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC10_003CEE88 * 0.0002777777845f, D_L20_001DEC0C_003CEE88 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            do {
                f32 a = rand_angle_us();
                f32 r = rand_range_us(13.0f, 15.0f);
                qzero(joint[0]);
                joint[0][0] = fast_cos_us(a) * r;
                joint[0][1] = fast_sin_us(a) * r;
                vec_add_ab(&pv->move_target, (u8 *)&m->position, joint[0]);
                if (pv->target_cuboid_index != -1) {
                    vec_add_ba(&pv->move_target, &((Spot *)((u8 *)cuboid_table_final_boss + (pv->target_cuboid_index << 7)))->pos, joint[0]);
                }
            } while (((vec_distance_xy_us((u8 *)&m->position, &pv->move_target) > 8.0f) == 0));
        }
        walker_step_with_params(m, &pv->move_target, 0x14, fast_atan2_us(pv->move_target - m->position.x, pv->unk_5F4 - m->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (vec_distance_xy_us((u8 *)&m->position, &pv->move_target) < 0.75f) {
            if (m->cur_seq != 0xC) {
                moby_anim_blend_us(m, 0xC, 0, 6);
            }
            moby_set_state(m, 0x10, -1);
        }
        if ((pv->damage_record.health < 400.0f) && (pv->unk_610 == 0)) {
            if (m->cur_seq != 0xD) {
                moby_anim_blend_us(m, 0xD, 0, 10);
            }
            moby_set_state(m, 0x12, -1);
        }
        }
        break;
    case 27:
        if (moby_state_entered(m) != 0) {
            if (D_L20_001E2E80.moby == m) {
                D_L20_001E2E80.moby = 0;
            }
            pv->unk_638 = 0;
            pv->walker.flags |= 5;
            walker_set_params(m, D_L20_001DEC10_003CEE88 * 0.0002777777845f, D_L20_001DEC0C_003CEE88 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        pv->damage_record.hit_delay = 10;
        draw_callback2_add(final_boss_draw_shield, m);
        draw_callback2_add(final_boss_draw_orbit_trails, m);
        draw_callback2_add(final_boss_draw_rings, m);
        if (walker_follow_path_by_index(m, pv->path_index) != 0) {
            pv->unk_5B0 = *(vu0_q *)&m->position;
            moby_set_state(m, 0x1C, -1);
        }
        break;
    case 28:
        {
        pv->damage_record.hit_delay = 10;
        draw_callback2_add(final_boss_draw_shield, m);
        draw_callback2_add(final_boss_draw_orbit_trails, m);
        draw_callback2_add(final_boss_draw_rings, m);
        walker_turn_towards(m, fast_atan2_us(hero_us.body_center.x - m->position.x, hero_us.body_center.y - m->position.y));
        if ((vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) < 20.0f) || ((pv->arena_area_index != -1) && (point_in_cuboid_us(&hero_us.pos, pv->cuboid_index2, 0) != 0))) {
            if (pv->arena_area_index != -1) {
                pv->path_index = pv->arena_area_index;
                pv->arena_area_index = -1;
                moby_set_state(m, 0x1B, -1);
            } else {
                moby_set_triggered(&D_L20_001E029C_003CEE88[pv->moby_index], 1);
                if (D_L20_001E2E80.moby == 0) {
                    D_L20_001E2E80.moby = m;
                    D_L20_001E2E80.unk_148 = 0;
                }
                if (m->cur_seq != 0xD) {
                    moby_anim_blend_us(m, 0xD, 0, 6);
                }
                moby_set_state(m, 0x12, -1);
            }
        } else if ((m->state_time >= 271) && (vec_distance_xy_us((u8 *)&m->position, &hero_us.pos) < 60.0f)) {
            moby_set_state(m, 0x1D, -1);
            if (m->cur_seq != 0xC) {
                moby_anim_blend_us(m, 0xC, 0, 6);
            }
        }
        }
        break;
    case 29:
        {
        f32 f;
        pv->damage_record.hit_delay = 10;
        draw_callback2_add(final_boss_draw_shield, m);
        draw_callback2_add(final_boss_draw_orbit_trails, m);
        draw_callback2_add(final_boss_draw_rings, m);
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (moby_state_entered(m) != 0) {
            pv->glow = 0.0f;
            pv->timer2 = 0;
            rand_below_us(2);
            pv->unk_5E0 = 0;
            if (pv->arena_area_index == -1) {
                pv->unk_5E0 = 1;
            }
            pv->glow_light = -1;
        }
        if (pv->glow_light == -1) {
            if (moby_anim_frame_number(m) < 163.0f) {
                pv->glow_light = light_add_floats((u8 *)&m->position, pv->glow * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            moby_point_position_us(m, 3, joint[0]);
            l = &final_boss_point_lights_us[pv->glow_light];
            l->u.pos = *(vu0_q *)joint[0];
            l->u.v.w = pv->glow * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pv->unk_5E0 == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pv->damage_record.health < 400.0f) && (pv->unk_610 == 0)) {
            if (m->cur_seq != 0xD) {
                moby_anim_blend_us(m, 0xD, 0, 10);
            }
            moby_set_state(m, 0x12, -1);
        }
        if (timer_tick_us(&pv->timer2) == 0) {
            f32 ang;
            s32 k;
            timer_tick_us(&pv->timer3);
            draw_callback_add(final_boss_draw_charge_flare, m);
            moby_point_position_us(m, 3, joint[0]);
            *(vu0_q *)joint[3] = 0;
            *(vu0_q *)sp40 = *(vu0_q *)joint[0];
            joint[3][0] = 0.3f;
            joint[3][1] = -1.0f;
            joint[3][3] = 1.0f;
            *(vu0_q *)sp70 = *(vu0_q *)&m->matrix[0];
            *(vu0_q *)sp80 = *(vu0_q *)&m->matrix[1];
            vec_rotate_axis_us(joint[3], sp70, sp80, DEG_TO_RAD(20.0f));
            qzero(sp90);
            *(vu0_q *)joint[2] = *(vu0_q *)joint[3];
            vec_scale_us(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
                vec_scale_us(velocity, joint[2], rand_range_us(0.2000000179f, 0.2666666806f));
                vec_add_ab(velocity, velocity, sp90);
                position[0] = sp40[0] + rand_range_signed_us(0.0f, 0.3f);
                position[1] = sp40[1] + rand_range_signed_us(0.0f, 0.3f);
                position[2] = sp40[2] + rand_range_signed_us(0.0f, 0.3f);
                n = rand_range_signed_us(1.0f, 2.0f);
                p = particle_spawn_smoke_us(position, 0.0f, 1.0f, 1.01f, rand_range_us(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector, 0x7F000000, 0);
                if (p != 0) {
                    struct FinalBossRecord *q;
                    p[3] = 0x44;
                    ((FinalBossUpdateData *)p)->unk_0A = 60;
                    p[9] = 0x44;
                    q = (struct FinalBossRecord *)(p + 0x20);
                    q->unk_1C = 5.0f;
                    q->unk_04 = 3;
                    q->unk_08[2] = 0x30;
                    q->unk_08[3] = p[0xA];
                }
                position[0] = sp40[0] + rand_range_signed_us(0.0f, 0.6f);
                position[1] = sp40[1] + rand_range_signed_us(0.0f, 0.6f);
                position[2] = sp40[2] + rand_range_signed_us(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                r = rand_range_us(0.2f, 1.75f);
                vec_sub_ab(position, position, velocity);
                p = particle_spawn_ember_us(position, velocity, 6, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    quaternion_from_axis_angle_us(joint[1], sp70, ang);
                    quat_rotate_vec_us(joint[2], joint[3], joint[1]);
                }
            }
        }
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 3);
            }
            moby_set_state(m, 0x1C, -1);
        }
        f = moby_anim_frame_number(m);
        if ((m->prev_seq != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            e = (pv->glow + 0.02500000224f) * 262500.0f;
            pv->glow = pv->glow + 0.02500000224f;
            moby_point_position_us(m, 3, joint[0]);
            if (rand_below_us(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed_us(1.0f, -1.0f);
                p = particle_spawn_ember_us(joint[0], final_boss_zero_vector, 15, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][1];
                }
            }
            joint[1][0] = joint[0][0] + rand_range_signed_us(0.0f, 0.04f);
            joint[1][1] = joint[0][1] + rand_range_signed_us(0.0f, 0.04f);
            joint[1][2] = joint[0][2] + rand_range_signed_us(0.0f, 0.04f);
            if (rand_below_us(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                q = joint[1];
                n = rand_range_signed_us(1.0f, -1.0f);
                p = particle_spawn_ember_us(q, final_boss_zero_vector, 15, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (rand_below_us(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                rand_direction_us(joint[2], pv->glow * 0.08333333582f, pv->glow * 0.1166666746f);
                p = particle_spawn_sprite_us(joint[0], joint[2], 15, 0, rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * pv->glow, pv->glow * 2100.0f, 0.00405555591f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
                n = rand_range_signed_us(2.0f, 5.0f);
                p = particle_spawn_sprite_us(joint[0], joint[2], 15, 0, n, 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f * pv->glow, pv->glow * 4200.0f, 0.00405555591f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (m->prev_seq != 0xC)) {
            m->anim_speed = 0.5f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (m->prev_seq == 0xC)) {
            m->anim_speed = 0.15f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (m->prev_seq == 0xC)) {
            m->anim_speed = 3.0f;
        }
        if ((f > 165.0f) && (m->prev_seq == 0xC)) {
            m->anim_speed = 1.0f;
        }
        if (anim_frame_reached_us(m, 165.0f) != 0) {
            struct Moby *o;
            s32 i;
            if (pv->glow_light != -1) {
                light_remove(pv->glow_light);
            }
            pv->glow_light = -1;
            if (pv->unk_5E0 == 0) {
                o = moby_spawn_us(0x1AF1, 0xD90);
            } else if (pv->unk_5E0 == 1) {
                o = moby_spawn_us(0x1CDA, 0xD50);
            } else if (pv->unk_5E0 == 2) {
                o = moby_spawn_us(0x1CDB, 0xD50);
            } else {
                o = moby_spawn_us(0x1AF1, 0xD90);
            }
            *(vu0_q *)joint[0] = *(vu0_q *)&m->position;
            joint[0][2] += 1.0f;
            shockwave_ring_spawn_us(m, final_boss_zero_vector, joint[0]);
            o->update_dist = 0xFF;
            *(u16 *)&o->draw_dist = 0xFF;
            o->in_view = 1;
            o->parent = m;
            *(vu0_q *)&o->position = *(vu0_q *)&m->position;
            *(vu0_q *)&o->rotation = *(vu0_q *)&m->rotation;
            o->light = m->light;
            o->position.z += 1.5f;
            vec_set_length_us(joint[1], (u8 *)&m->matrix, 2.0f);
            vec_add_ba((u8 *)&o->position, joint[1], (u8 *)&o->position);
            pv->timer2 = 25;
            pv->timer3 = 6;
            D_L20_001E2E80.unk_40 = 0.1f;
            D_L20_001E2E80.unk_48 = 90;
            D_L20_001E2E80.unk_20 = 0.2f;
            D_L20_001E2E80.unk_28 = 60;
            D_L20_001E2E80.unk_2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                moby_point_position_us(m, 3, joint[2]);
                rand_direction_us(joint[3], 0.5f, 0.5833333731f);
                p = particle_spawn_sprite_us(joint[2], joint[3], 60, 0, rand_range_signed_us(2.0f, 3.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * pv->glow, pv->glow * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pv->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pv->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pv->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                p = particle_spawn_sprite_us(joint[2], joint[3], 60, c, rand_range_signed_us(2.0f, 3.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 1.25f * pv->glow, pv->glow * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 30:
        if (m->anim_flags & 2) {
            if (m->cur_seq != 9) {
                moby_anim_blend_us(m, 9, 0, 8);
            }
            moby_set_state(m, 7, -1);
        }
        break;
    case 31:
        if (m->anim_flags & 2) {
            if (m->prev_seq == 3) {
                if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, 0, 8);
                }
            } else if (m->prev_seq == 4) {
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 8);
                }
            }
        }
        break;
    case 25:
        {
        u8 *dst;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC00_003CEE88 * 0.0002777777845f, D_L20_001DEBFC_003CEE88 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        dst = &pv->unk_5B0;
        walker_step_facing_point(m, dst);
        if (vec_distance_xy_us((u8 *)&m->position, dst) <= 0.75f) {
            if (m->cur_seq != 0xE) {
                moby_anim_blend_us(m, 0xE, 0, 10);
            }
            moby_set_state(m, 0x1A, -1);
        }
        }
        break;
    case 26:
        if (moby_state_entered(m) != 0) {
            pv->unk_610 = 1;
        }
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if ((m->anim_flags & 2) && (m->cur_seq != 0xF)) {
            moby_anim_blend_us(m, 0xF, 0, 1);
        }
        if ((anim_frame_reached_us(m, 125.0f) != 0) && (m->prev_seq == 0xE)) {
            Spot *s;
            moby_play_sound_us(0xE, 0, m);
            s = &D_L20_001E0380_003CEE88[pv->unk_71C];
            ((struct FinalBossVars *)pv)->unk_304 = moby_spawn_us(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pv)->unk_304, m);
            *(vu0_q *)&((struct FinalBossVars *)pv)->unk_304->position = s->pos;
            moby_anim_cut_us(((struct FinalBossVars *)pv)->unk_304, 0, m->prev_key);
        }
        if ((anim_frame_reached_us(m, 115.0f) != 0) && (m->prev_seq == 0xE)) {
            Spot *s;
            moby_play_sound_us(0xE, 0, m);
            s = &D_L20_001E0380_003CEE88[pv->unk_720];
            ((struct FinalBossVars *)pv)->unk_308 = moby_spawn_us(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pv)->unk_308, m);
            *(vu0_q *)&((struct FinalBossVars *)pv)->unk_308->position = s->pos;
            moby_anim_cut_us(((struct FinalBossVars *)pv)->unk_308, 0, m->prev_key);
        }
        if ((m->prev_seq == 0xF) && ((D_L20_001DFD40_003CEE88 & 0xF) == (((s32)m >> 8) & 0xF))) {
            Spot *s; s32 r;
            moby_play_sound_us(0xE, 0, m);
            s = &D_L20_001E0380_003CEE88[((FinalBossUpdateDataView *)((u8 *)pv + ((rand_below_us(0x10)) << 2)))->unk_710];
            *(struct Moby **)&pv->unk_308 = moby_spawn_us(0x1CAF, 0x130);
            moby_follow_parent(*(struct Moby **)&pv->unk_308, m);
            *(vu0_q *)&((struct FinalBossVars *)pv)->unk_308->position = s->pos;
            moby_anim_cut_us(*(struct Moby **)&pv->unk_308, 0, m->prev_key);
        }
        if (m->state_time >= 601) {
            if (rand_below_us(2) != 0) {
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 7);
                }
            } else {
                if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, 0, 7);
                }
            }
            moby_set_state(m, 0x1E, -1);
        }
        break;
    }
    final_boss_tick_common_us(m);
    if (*(struct Moby **)&pv->unk_618 != 0) {
        ((struct FinalBossVars *)pv)->unk_618->collision = 0;
        moby_update_bounds_us(*(struct Moby **)&pv->unk_618);
    }
    if (*(struct Moby **)&pv->unk_67C != 0) {
        ((struct FinalBossVars *)pv)->unk_67C->collision = 0;
        moby_update_bounds_us(*(struct Moby **)&pv->unk_67C);
    }
}
/* localdecomp:end func_L20_003CEE88 */
