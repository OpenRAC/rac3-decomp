#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L21_003A6610 */
#include "vu0.h"

extern struct Hero hero_us;

extern struct PlayerBolts player_bolts_us;
extern s32 hero_health_us[];
extern struct Moby *hero_moby[];
extern vu0_v4 D_L21_001D66B0_003A6610;
extern f32 obani_arena_center_us;
__asm__(".extern D_L21_001DCF70, 16");
extern f32 obani_arena_center_y_us;
__asm__(".extern D_L21_001DCF74, 16");
extern s32 D_L21_001EC540[];
extern s32 D_L21_001D6694_003A6610;
extern s32 obani_boss_last_hero_health_us;
__asm__(".extern D_L21_001E10B0, 4");
extern s32 obani_boss_last_hero_health_valid_us;
__asm__(".extern D_L21_001E10B4, 4");

extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_killed_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern s32 ball_damage_pushed_at_joint(f32, f32, f32, void *, s32, s32, s32, s32, s32);
extern s32 func_L01_00444F38_003A6610(s32, s32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(f32, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_weaving(f32, void *, void *);
extern void walker_move_by(void *, void *);
extern void walker_set_params(f32, f32, f32, f32, void *);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void obani_boss_keep_in_arena(void *, void *, s32);
extern s32 obani_boss_state_is_6(s32);
extern s32 boss_fight_line_start(s32, s32, s32);
extern void boss_fight_line_stop(s32);
extern s32 boss_fight_line_finished(s32);
extern s32 obani_boss_init_us(u8 *arg0);
extern void obani_boss_upkeep_us(void *o_);
extern void obani_boss_attack_square_draw(u8 *);
extern s32 obani_boss_is_defeated(void *);
extern void obani_bullet_spawn(void *, s32, void *, void *, f32, f32);
extern void obani_homing_shot_spawn(void *, s32, void *, void *, f32, f32);
extern void obani_shockwave_spawn_us(void *, void *, f32, f32);

/*
 * Per-frame update of the level's boss: reacts to the commanded mode (byte +0x95), runs the state
 * machine (moves, shots, melee, hits and death), comments on the hero's health and keeps itself
 * inside the arena.
 */
void obani_boss_update_us(struct Moby *m) {
    vu0_v4 pos0;
    vu0_v4 a;
    vu0_v4 b;
    ObaniBossUpdateObaniBossVars *p;
    s32 n;

    if (obani_boss_init_us(m) != 0) {
        return;
    }
    if (m->behavior != 9) {
        if (D_L21_001D6694_003A6610 == 2) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            ObaniBossClass *c = (ObaniBossClass *)m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->unk_44 & 0x1000;
            m->collision = c->collision;
        }
    }
    obani_boss_upkeep_us(m);
    pos0 = m->position;
    p = m->pvar;
    if (obani_boss_last_hero_health_valid_us == 0) {
        obani_boss_last_hero_health_valid_us = 1;
        obani_boss_last_hero_health_us = hero_health_us[0];
    }
    switch (m->behavior) {
    case 0:
    case 1:
        if (m->state == 0x18 || obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (moby_substate_entered(m) != 0 || m->state == 1) {
            if (rand_below_us(10) != 0) {
                moby_set_state(m, 4, -1);
            } else {
                moby_set_state(m, 5, -1);
            }
            if (m->parent != 0 && obani_boss_state_is_6((s32)m->parent) == 0) {
                p->timer = 120;
            }
        }
        break;
    case 2:
        if (m->state == 0x18 || obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (moby_substate_entered(m) != 0 || m->state == 1) {
            p->timer = 120;
            moby_set_state(m, 0x13, -1);
        }
        if (m->state == 0x13 && timer_tick_short_us(&p->timer) != 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 3:
        if (m->state == 0x18 || obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (moby_substate_entered(m) != 0 || m->state == 1) {
            p->timer = 60;
            moby_set_state(m, 0x12, -1);
        }
        if (m->state == 0x12 && timer_tick_short_us(&p->timer) != 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 4:
        if (m->state == 0x18 || obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (moby_substate_entered(m) != 0 || m->state == 1) {
            p->timer = 45;
            moby_set_state(m, 0x11, -1);
        }
        if (m->state == 0x11 && timer_tick_short_us(&p->timer) != 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 5:
        if (obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (m->state == 0x18) {
            if (m->prev_state == 0x15 || m->prev_state == 0x16 || m->prev_state == 0x10 || m->prev_state == 0xB) {
                moby_set_substate(m, 0);
            }
            break;
        }
        if (moby_substate_entered(m) != 0) {
            p->unk_30C = 0;
            p->timer = 600;
            moby_set_state(m, 0x14, -1);
        } else {
            if (m->state == 1) {
                moby_set_state(m, 0x14, -1);
            } else if (m->state == 0xD) {
                if (timer_tick_short_us(&p->timer) != 0) {
                    moby_set_state(m, 0x10, -1);
                }
                walker_step_facing_point(m, &p->target_info.position);
                if (vec_distance_xy_us(&m->position, &p->target_info.position) <= 5.0f) {
                    moby_set_state(m, 0x14, -1);
                }
            } else if (m->state == 0x14 && m->cur_seq == 9 && (m->anim_flags & 2)) {
                moby_set_state(m, 0x10, -1);
            } else if (m->state == 0x10 && (m->anim_flags & 2)) {
                if (p->unk_30C != 0) {
                    moby_set_state(m, 0xB, -1);
                } else {
                    moby_set_state(m, 1, 0);
                }
            } else if (m->state == 0xB && (m->anim_flags & 2)) {
                moby_set_state(m, 1, 0);
            } else if ((m->prev_state == 0xE || m->prev_state == 0xF) && m->state == 1) {
                moby_set_state(m, 0xD, -1);
            }
        }
        break;
    case 7:
        if (m->state == 0x18 || obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (moby_substate_entered(m) != 0 || m->state == 1) {
            p->timer = 60;
            p->unk_308 = NTSC_FRAME_TIME;
            m->mode_flags |= 0x808;
            p->light_hit_sequence = 0xFF;
            p->heavy_hit_sequence = 0xFF;
            moby_set_state(m, 0x17, -1);
        }
        if (timer_tick_short_us(&p->timer) != 0) {
            s8 c;
            m->opacity = 0;
            m->scale = ((ObaniBossClass *)m->pclass)->scale;
            p->light_hit_sequence = 0x15;
            p->heavy_hit_sequence = 0x17;
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            m->mode_flags |= 2;
            c = p->unk_301;
            if (c == 0) {
                p->unk_300 = 0;
            } else if (c == 1) {
                p->unk_300 = c;
            }
            m->hit = 0xFF;
            p->flags = 0;
            moby_set_state(m, 1, 9);
            return;
        }
        m->opacity = func_L01_00444F38_003A6610(0, 0x80, p->timer * p->unk_308);
        break;
    case 8:
        if (m->state == 0x18 || obani_boss_is_defeated(m) != 0) {
            break;
        }
        if (moby_substate_entered(m) != 0 || m->state == 1) {
            p->timer = 120;
            p->unk_308 = 0.008333334f;
            m->mode_flags |= 0x808;
            p->light_hit_sequence = 0xFF;
            p->heavy_hit_sequence = 0xFF;
            obani_boss_last_hero_health_us = hero_health_us[0];
            moby_set_state(m, 0x17, -1);
        }
        {
            ObaniBossClass *c = (ObaniBossClass *)m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->unk_44 & 0x1000;
            m->collision = c->collision;
        }
        if (timer_tick_short_us(&p->timer) != 0) {
            s8 c;
            m->opacity = 0x80;
            p->light_hit_sequence = 0x15;
            p->heavy_hit_sequence = 0x17;
            c = p->unk_301;
            if (c == 2) {
                p->unk_300 = c;
            } else if (c == 3) {
                p->unk_300 = c;
            }
            m->hit = 0xFF;
            p->flags = 0;
            moby_set_state(m, 1, 0);
        } else {
            m->opacity = func_L01_00444F38_003A6610(0x80, 0, p->timer * p->unk_308);
        }
        break;
    }
    switch (m->state) {
    case 3:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            boss_fight_line_start((s32)m->parent, rand_int_us(10, 0x10), 1);
            moby_anim_blend_us(m, 1, 0, 10);
        }
        if (timer_tick_short_us(&p->timer) != 0 || (m->anim_flags & 2)) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            boss_fight_line_start((s32)m->parent, rand_int_us(10, 0x10), 1);
            moby_anim_blend_us(m, 2, 0, 10);
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 3, 0, 10);
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 3, 0, 10);
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 3, 0, 10);
        }
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            walker_set_params(0.0025f, 0.050000004f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2880.0f) * NTSC_FRAME_TIME, m);
            moby_anim_blend_us(m, 5, 0, 10);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            walker_set_params(0.007500000298023224f, 0.15f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2880.0f) * NTSC_FRAME_TIME, m);
            moby_anim_blend_us(m, 6, 0, 10);
        }
        break;
    case 14:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                moby_anim_blend_us(m, 0x19, 6, 10);
            }
            t = moby_anim_frame_number(m);
            if (t >= 6.0f && t <= 10.0f) {
                vec_set_length_us(&a, &m->matrix[1], 0.13333334f);
                walker_move_by(m, &a);
            } else if (anim_frame_reached_us(11.0f, m) != 0) {
                moby_set_state(m, 1, -1);
            }
        }
        break;
    case 15:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                moby_anim_blend_us(m, 0x1A, 6, 10);
            }
            t = moby_anim_frame_number(m);
            if (t >= 6.0f && t <= 10.0f) {
                vec_set_length_us(&a, &m->matrix[1], 0.13333334f);
                vec_neg(&a, &a);
                walker_move_by(m, &a);
            } else if (anim_frame_reached_us(11.0f, m) != 0) {
                moby_set_state(m, 1, -1);
            }
        }
        break;
    case 16:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                moby_anim_blend_us(m, 0x14, 0, 10);
                p->walker_velocity = D_L21_001D66B0_003A6610;
                p->unk_240 = 0;
            }
            t = moby_anim_frame_number(m);
            if (9.0f < t && t < 19.0f) {
                vec_set_length_us(&a, &m->matrix[0], 0.16f);
                vec_neg(&a, &a);
                walker_move_by(m, &a);
            }
        }
        break;
    case 17:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 10, 0, 10);
        }
        angle_approach(&m->rotation.z, fast_atan2_us(hero_moby[0]->position.x - m->position.x, hero_moby[0]->position.y - m->position.y),
                          &p->goal, p->turn_accel * 5.0f, p->turn_brake * 5.0f, p->max_turn_speed + p->max_turn_speed, 0);
        if (m->cur_seq == 10 && anim_frame_reached_us(12.0f, m) != 0) {
            moby_point_position_us(m, 3, &a);
            if (p->target_info.valid == 1) {
                vec_sub_ab(&b, &p->target_info.position, &a);
                vec_set_length_us(&b, &b, 0.33333334f);
            } else {
                b.x = fast_cos_us(m->rotation.z) * 0.33333334f;
                b.y = fast_sin_us(m->rotation.z) * 0.33333334f;
                b.z = 0.0f;
            }
            obani_bullet_spawn(m, p->target_info.target, &a, &b, 0.0f, p->damage_record.damage2);
        }
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        break;
    case 18:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 11, 0, 10);
        }
        angle_approach(&m->rotation.z, fast_atan2_us(hero_moby[0]->position.x - m->position.x, hero_moby[0]->position.y - m->position.y),
                          &p->goal, p->turn_accel * 5.0f, p->turn_brake * 5.0f, p->max_turn_speed + p->max_turn_speed, 0);
        if (m->cur_seq == 11 && anim_frame_reached_us(13.0f, m) != 0) {
            moby_point_position_us(m, 3, &a);
            a.z -= 0.5f;
            if (p->target_info.valid == 1) {
                b.x = fast_cos_us(fast_atan2_us(p->target_info.position.x - a.x, p->target_info.position.y - a.y)) * 0.33333334f;
                b.y = fast_sin_us(fast_atan2_us(p->target_info.position.x - a.x, p->target_info.position.y - a.y)) * 0.33333334f;
                b.z = 0.0f;
            } else {
                b.x = fast_cos_us(m->rotation.z) * 0.33333334f;
                b.y = fast_sin_us(m->rotation.z) * 0.33333334f;
                b.z = 0.0f;
            }
            obani_homing_shot_spawn(m, p->target_info.target, &a, &b, 0.0f, p->damage_record.damage2);
        }
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 0x1B, 0, 10);
        }
        angle_approach(&m->rotation.z, fast_atan2_us(hero_moby[0]->position.x - m->position.x, hero_moby[0]->position.y - m->position.y),
                          &p->goal, p->turn_accel * 5.0f, p->turn_brake * 5.0f, p->max_turn_speed + p->max_turn_speed, 0);
        if (m->cur_seq == 0x1B && anim_frame_reached_us(15.0f, m) != 0) {
            f32 ang;
            moby_point_position_us(m, 3, &a);
            a.z -= 0.2f;
            if (p->target_info.valid != 1) {
                ang = fast_atan2_us(obani_arena_center_us - a.x, obani_arena_center_y_us - a.y);
            } else {
                ang = m->rotation.z;
            }
            obani_shockwave_spawn_us(m, &a, ang, p->damage_record.damage3);
        }
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        break;
    case 20:
        if (moby_state_entered(m) != 0) {
            p->walker_flags &= ~0x10;
            walker_set_params(0.007500000298023224f, 0.15f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2880.0f) * NTSC_FRAME_TIME, m);
            p->moby = rand_range_signed_us(10.0f, 35.0f) * DEG_TO_RAD(1.0f);
            p->unk_30C = 0;
            p->timer = 180;
            moby_anim_blend_us(m, 7, 0, 5);
        }
        if (m->cur_seq == 7 && (m->anim_flags & 2)) {
            moby_anim_blend_us(m, 8, 0, 3);
        } else if (m->cur_seq == 8) {
            s32 i;
            n = ball_damage_pushed_at_joint(0.3f, p->damage_record.damage, 1.0f, m, 4, 1, 0, 1, 0);
            for (i = 0; i < n; i++) {
                if (D_L21_001EC540[i] == (s32)(struct Moby *)hero_us.body_moby) {
                    p->unk_30C = 1;
                }
            }
            walker_step_weaving(p->moby, m, &p->target_info.position);
            draw_callback_add(obani_boss_attack_square_draw, m);
            if ((timer_tick_short_us(&p->timer) != 0 || p->unk_30C != 0) && (m->anim_flags & 2)) {
                moby_anim_blend_us(m, 9, 0, 3);
            }
        }
        break;
    case 21:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                p->unk_30C = 0;
                moby_anim_blend_us(m, 0xF, 0, 10);
            }
            t = moby_anim_frame_number(m);
            if (12.0f < t && t < 18.0f) {
                s32 i;
                n = ball_damage_pushed_at_joint(0.3f, p->damage_record.damage, 1.0f, m, 3, 1, 0, 1, 0);
                for (i = 0; i < n; i++) {
                    if (D_L21_001EC540[i] == (s32)(struct Moby *)hero_us.body_moby) {
                        p->unk_30C = 1;
                    }
                }
            }
        }
        break;
    case 22:
        {
            f32 t;
            if (moby_state_entered(m) != 0) {
                p->unk_30C = 0;
                moby_anim_blend_us(m, 0x10, 0, 10);
            }
            t = moby_anim_frame_number(m);
            if (13.0f < t && t < 16.0f) {
                s32 i;
                n = ball_damage_pushed_at_joint(0.3f, p->damage_record.damage, 1.0f, m, 1, 1, 0, 1, 0);
                for (i = 0; i < n; i++) {
                    if (D_L21_001EC540[i] == (s32)(struct Moby *)hero_us.body_moby) {
                        p->unk_30C = 1;
                    }
                }
            }
        }
        break;
    case 23:
        {
            s32 i;
            if (moby_state_entered(m) != 0) {
                moby_anim_blend_us(m, 4, 0, 10);
            }
            for (i = 0; i < 5; i++) {
                f32 ang;
                f32 r;
                f32 sz;
                s32 col;
                s32 life;
                qzero(&b);
                col = 0xFF4B2FFF;
                b.z = rand_range_us(3.0f, 4.0f) * NTSC_FRAME_TIME;
                ang = rand_angle_us();
                r = rand_range_us(0.25f, 0.5f);
                a.x = fast_cos_us(ang) * r;
                a.y = fast_sin_us(ang) * r;
                a.z = 0.0f;
                vec_add_ba(&a, &a, &m->position);
                life = rand_int_us(0x1E, 0x3C);
                sz = rand_range_us(0.1f, 0.3f);
                if (rand_below_us(2) != 0) {
                    col = 0xFF4E2BFF;
                }
                particle_spawn_drift(&a, &b, col, sz, life, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
            }
        }
        break;
    case 24:
        {
            s32 r;
            if (moby_state_entered(m) != 0) {
                m->opacity = 0x80;
                if (p->damage_record.health <= 0.0f) {
                    boss_fight_line_stop((s32)m->parent);
                    boss_fight_line_start((s32)m->parent, 0, 1);
                } else if (p->damage_record.health < p->damage_record.max_health * 0.1f) {
                    boss_fight_line_start((s32)m->parent, 1, 0);
                } else if (rand_below_us(5) == 0) {
                    boss_fight_line_start((s32)m->parent, rand_int_us(5, 9), 1);
                }
            }
            r = enemy_knockback_update(m, &p->hit_block);
            if (p->damage_record.health <= 0.0f) {
                angle_approach(&m->rotation.z,
                                  angle_sub_us(fast_atan2_us(obani_arena_center_us - m->position.x, obani_arena_center_y_us - m->position.y), DEG_TO_RAD(30.0f)),
                                  &p->goal, p->turn_accel * 3.0f, p->turn_brake * 3.0f, p->max_turn_speed * 3.0f, 0);
            }
            if (r & 1) {
                moby_killed_us(m, 0, 3);
                if (m->anim_flags & 2) {
                    m->anim_speed = 0.0f;
                }
                moby_set_state(m, 0x19, -1);
            } else if (r & 2) {
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 3);
                }
                moby_set_state(m, 1, -1);
            }
        }
        break;
    case 25:
        if (boss_fight_line_finished((s32)m->parent) != 0) {
            m->collision = 0;
        }
        if (m->anim_flags & 2) {
            m->anim_speed = 0.0f;
        }
        break;
    }
    {
        if (m->state != 0x18 && m->state != 0x19) {
            if (player_bolts_us.max_health * 0.1f <= obani_boss_last_hero_health_us - hero_us.health && m->prev_state != 0x17 && m->state != 0x17) {
                boss_fight_line_start((s32)m->parent, rand_int_us(0x11, 0x12), 1);
                obani_boss_last_hero_health_us = hero_us.health;
            } else if (hero_us.health < player_bolts_us.max_health * 0.1f && m->prev_state != 0x17 && m->state != 0x17) {
                boss_fight_line_start((s32)m->parent, 4, 0);
            }
        }
    }
    if (p->unk_300 == 3) {
        obani_boss_keep_in_arena(m, &pos0, m->state == 0x18);
    }
}
/* localdecomp:end func_L21_003A6610 */
