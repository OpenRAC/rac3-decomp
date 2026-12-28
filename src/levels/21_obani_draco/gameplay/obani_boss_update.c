#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/gameplay/obani_boss_update.h"
#include "pvars/obani_draco.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"



/* localdecomp:start func_L21_003A8050 */
#include "vu0.h"

extern struct Hero hero;

extern struct PlayerBolts player_bolts;
extern s32 hero_health[];
extern struct Moby *hero_moby[];
extern vu0_v4 zero_vector_phoenix_attack;
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 16");
extern f32 obani_arena_center_y;
__asm__(".extern D_L21_001DCF44, 16");
extern s32 obani_boss_hit_mobys[];
extern s32 game_mode_current_splitters;
extern s32 obani_boss_last_hero_health;
__asm__(".extern D_L21_001E1030, 4");
extern s32 obani_boss_last_hero_health_valid;
__asm__(".extern D_L21_001E1034, 4");

extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed(f32, f32);
extern void moby_killed(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 lerp_int(s32, s32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(f32, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_weaving(f32, void *, void *);
extern void walker_move_by(void *, void *);
extern void walker_set_params(f32, f32, f32, f32, void *);
extern void particle_spawn_drift(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void obani_boss_keep_in_arena(void *, void *, s32);
extern s32 obani_boss_state_is_6(s32);
extern s32 boss_fight_line_start(s32, s32, s32);
extern void boss_fight_line_stop(s32);
extern s32 boss_fight_line_finished(s32);
extern s32 obani_boss_init(struct Moby *arg0);
extern void obani_boss_upkeep(void *o_);
extern void obani_boss_attack_square_draw(struct Moby *);
extern s32 obani_boss_is_defeated(void *);
extern void obani_bullet_spawn(void *, s32, void *, void *, f32, f32);
extern void obani_homing_shot_spawn(void *, s32, void *, void *, f32, f32);
extern void obani_shockwave_spawn(void *, void *, f32, f32);

#define FRAMES(x) (((x) * 5 + 2) / 6)

/* Per-frame update of the level's boss: reacts to the commanded mode (byte +0x95), runs the
   state machine (moves, shots, melee, hits and death), comments on the hero's health and keeps
   itself inside the arena. */
void obani_boss_update(struct Moby *moby) {
    vu0_v4 start_position;
    vu0_v4 point;
    vu0_v4 velocity;
    ObaniBossUpdateObaniBossVars *pvars;
    s32 hit_count;

    if (obani_boss_init(moby) != 0) {
        return;
    }
    if (moby->behavior != 9) {
        if (game_mode_current_splitters == 2) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            ObaniBossClass *c = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= c->unk_44 & 0x1000;
            moby->collision = c->collision;
        }
    }
    obani_boss_upkeep(moby);
    start_position = moby->position;
    pvars = moby->pvar;
    if (obani_boss_last_hero_health_valid == 0) {
        obani_boss_last_hero_health_valid = 1;
        obani_boss_last_hero_health = hero_health[0];
    }
    switch (moby->behavior) {
    case 0:
    case 1:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            if (rand_below(10) != 0) {
                moby_set_state(moby, 4, -1);
            } else {
                moby_set_state(moby, 5, -1);
            }
            if (moby->parent != 0 && obani_boss_state_is_6(moby->parent) == 0) {
                pvars->timer = 100;
            }
        }
        break;
    case 2:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->timer = 100;
            moby_set_state(moby, 0x13, -1);
        }
        if (moby->state == 0x13 && timer_tick_short(&pvars->timer) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 3:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->timer = 0x32;
            moby_set_state(moby, 0x12, -1);
        }
        if (moby->state == 0x12 && timer_tick_short(&pvars->timer) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 4:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->timer = 0x25;
            moby_set_state(moby, 0x11, -1);
        }
        if (moby->state == 0x11 && timer_tick_short(&pvars->timer) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 5:
        if (obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby->state == 0x18) {
            if (moby->prev_state == 0x15 || moby->prev_state == 0x16 || moby->prev_state == 0x10 || moby->prev_state == 0xB) {
                moby_set_substate(moby, 0);
            }
            break;
        }
        if (moby_substate_entered(moby) != 0) {
            pvars->unk_30C = 0;
            pvars->timer = 500;
            moby_set_state(moby, 0x14, -1);
        } else {
            if (moby->state == 1) {
                moby_set_state(moby, 0x14, -1);
            } else if (moby->state == 0xD) {
                if (timer_tick_short(&pvars->timer) != 0) {
                    moby_set_state(moby, 0x10, -1);
                }
                walker_step_facing_point(moby, &pvars->target_info.position);
                if (vec_distance_xy(&moby->position, &pvars->target_info.position) <= 5.0f) {
                    moby_set_state(moby, 0x14, -1);
                }
            } else if (moby->state == 0x14 && moby->cur_seq == 9 && (moby->anim_flags & 2)) {
                moby_set_state(moby, 0x10, -1);
            } else if (moby->state == 0x10 && (moby->anim_flags & 2)) {
                if (pvars->unk_30C != 0) {
                    moby_set_state(moby, 0xB, -1);
                } else {
                    moby_set_state(moby, 1, 0);
                }
            } else if (moby->state == 0xB && (moby->anim_flags & 2)) {
                moby_set_state(moby, 1, 0);
            } else if ((moby->prev_state == 0xE || moby->prev_state == 0xF) && moby->state == 1) {
                moby_set_state(moby, 0xD, -1);
            }
        }
        break;
    case 7:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->timer = 0x32;
            pvars->unk_308 = 0.02f;
            moby->mode_flags |= 0x808;
            pvars->light_hit_sequence = 0xFF;
            pvars->heavy_hit_sequence = 0xFF;
            moby_set_state(moby, 0x17, -1);
        }
        if (timer_tick_short(&pvars->timer) != 0) {
            s8 c;
            moby->opacity = 0;
            moby->scale = ((ObaniBossClass *)moby->pclass)->scale;
            pvars->light_hit_sequence = 0x15;
            pvars->heavy_hit_sequence = 0x17;
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby->mode_flags |= 2;
            c = pvars->unk_301;
            if (c == 0) {
                pvars->unk_300 = 0;
            } else if (c == 1) {
                pvars->unk_300 = c;
            }
            moby->hit = 0xFF;
            pvars->flags = 0;
            moby_set_state(moby, 1, 9);
            return;
        }
        moby->opacity = lerp_int(0, 0x80, pvars->timer * pvars->unk_308);
        break;
    case 8:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->timer = 100;
            pvars->unk_308 = 0.01f;
            moby->mode_flags |= 0x808;
            pvars->light_hit_sequence = 0xFF;
            pvars->heavy_hit_sequence = 0xFF;
            obani_boss_last_hero_health = hero_health[0];
            moby_set_state(moby, 0x17, -1);
        }
        {
            ObaniBossClass *c = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= c->unk_44 & 0x1000;
            moby->collision = c->collision;
        }
        if (timer_tick_short(&pvars->timer) != 0) {
            s8 c;
            moby->opacity = 0x80;
            pvars->light_hit_sequence = 0x15;
            pvars->heavy_hit_sequence = 0x17;
            c = pvars->unk_301;
            if (c == 2) {
                pvars->unk_300 = c;
            } else if (c == 3) {
                pvars->unk_300 = c;
            }
            moby->hit = 0xFF;
            pvars->flags = 0;
            moby_set_state(moby, 1, 0);
        } else {
            moby->opacity = lerp_int(0x80, 0, pvars->timer * pvars->unk_308);
        }
        break;
    }
    switch (moby->state) {
    case 3:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            boss_fight_line_start(moby->parent, rand_int(10, 0x10), 1);
            moby_anim_blend(moby, 1, 0, 8);
        }
        if (timer_tick_short(&pvars->timer) != 0 || (moby->anim_flags & 2)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            boss_fight_line_start(moby->parent, rand_int(10, 0x10), 1);
            moby_anim_blend(moby, 2, 0, 8);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(0.0036000002f, 0.060000002f, 0.010053097f, 1.0053097f, moby);
            moby_anim_blend(moby, 5, 0, 8);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(0.0108f, 0.18f, 0.010053097f, 1.0053097f, moby);
            moby_anim_blend(moby, 6, 0, 8);
        }
        break;
    case 14:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 0x19, 6, 8);
            }
            t = moby_anim_frame_number(moby);
            if (t >= 6.0f && t <= 10.0f) {
                vec_set_length(&point, &moby->matrix[1], 0.13333334f);
                walker_move_by(moby, &point);
            } else if (anim_frame_reached(11.0f, moby) != 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 15:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 0x1A, 6, 8);
            }
            t = moby_anim_frame_number(moby);
            if (t >= 6.0f && t <= 10.0f) {
                vec_set_length(&point, &moby->matrix[1], 0.13333334f);
                vec_neg(&point, &point);
                walker_move_by(moby, &point);
            } else if (anim_frame_reached(11.0f, moby) != 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 16:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 0x14, 0, 8);
                pvars->walker_velocity = zero_vector_phoenix_attack;
                pvars->unk_240 = 0;
            }
            t = moby_anim_frame_number(moby);
            if (9.0f < t && t < 19.0f) {
                vec_set_length(&point, &moby->matrix[0], 0.16f);
                vec_neg(&point, &point);
                walker_move_by(moby, &point);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 10, 0, 8);
        }
        angle_approach(&moby->rotation.z, fast_atan2(hero_moby[0]->position.x - moby->position.x, hero_moby[0]->position.y - moby->position.y),
                          &pvars->goal, pvars->turn_accel * 5.0f, pvars->turn_brake * 5.0f, pvars->max_turn_speed + pvars->max_turn_speed, 0);
        if (moby->cur_seq == 10 && anim_frame_reached(12.0f, moby) != 0) {
            moby_point_position(moby, 3, &point);
            if (pvars->target_info.valid == 1) {
                vec_sub_ab(&velocity, &pvars->target_info.position, &point);
                vec_set_length(&velocity, &velocity, 0.40000004f);
            } else {
                velocity.x = fast_cos(moby->rotation.z) * 0.40000004f;
                velocity.y = fast_sin(moby->rotation.z) * 0.40000004f;
                velocity.z = 0.0f;
            }
            obani_bullet_spawn(moby, pvars->target_info.target, &point, &velocity, 0.0f, pvars->damage_record.damage2);
        }
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 11, 0, 8);
        }
        angle_approach(&moby->rotation.z, fast_atan2(hero_moby[0]->position.x - moby->position.x, hero_moby[0]->position.y - moby->position.y),
                          &pvars->goal, pvars->turn_accel * 5.0f, pvars->turn_brake * 5.0f, pvars->max_turn_speed + pvars->max_turn_speed, 0);
        if (moby->cur_seq == 11 && anim_frame_reached(13.0f, moby) != 0) {
            moby_point_position(moby, 3, &point);
            point.z -= 0.5f;
            if (pvars->target_info.valid == 1) {
                velocity.x = fast_cos(fast_atan2(pvars->target_info.position.x - point.x, pvars->target_info.position.y - point.y)) * 0.40000004f;
                velocity.y = fast_sin(fast_atan2(pvars->target_info.position.x - point.x, pvars->target_info.position.y - point.y)) * 0.40000004f;
                velocity.z = 0.0f;
            } else {
                velocity.x = fast_cos(moby->rotation.z) * 0.40000004f;
                velocity.y = fast_sin(moby->rotation.z) * 0.40000004f;
                velocity.z = 0.0f;
            }
            obani_homing_shot_spawn(moby, pvars->target_info.target, &point, &velocity, 0.0f, pvars->damage_record.damage2);
        }
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 0x1B, 0, 8);
        }
        angle_approach(&moby->rotation.z, fast_atan2(hero_moby[0]->position.x - moby->position.x, hero_moby[0]->position.y - moby->position.y),
                          &pvars->goal, pvars->turn_accel * 5.0f, pvars->turn_brake * 5.0f, pvars->max_turn_speed + pvars->max_turn_speed, 0);
        if (moby->cur_seq == 0x1B && anim_frame_reached(15.0f, moby) != 0) {
            f32 ang;
            moby_point_position(moby, 3, &point);
            point.z -= 0.2f;
            if (pvars->target_info.valid != 1) {
                ang = fast_atan2(obani_arena_center - point.x, obani_arena_center_y - point.y);
            } else {
                ang = moby->rotation.z;
            }
            obani_shockwave_spawn(moby, &point, ang, pvars->damage_record.damage3);
        }
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            pvars->walker_flags &= ~0x10;
            walker_set_params(0.0108f, 0.18f, 0.010053097f, 1.0053097f, moby);
            pvars->moby = rand_range_signed(10.0f, 35.0f) * 0.017453292f;
            pvars->unk_30C = 0;
            pvars->timer = 0x96;
            moby_anim_blend(moby, 7, 0, 4);
        }
        if (moby->cur_seq == 7 && (moby->anim_flags & 2)) {
            moby_anim_blend(moby, 8, 0, 2);
        } else if (moby->cur_seq == 8) {
            s32 i;
            hit_count = ball_damage_pushed_at_joint(moby, 4, 0.3f, 1, pvars->damage_record.damage, 1.0f, 0, 1, 0);
            for (i = 0; i < hit_count; i++) {
                if (obani_boss_hit_mobys[i] == (s32)hero.body_moby) {
                    pvars->unk_30C = 1;
                }
            }
            walker_step_weaving(pvars->moby, moby, &pvars->target_info.position);
            draw_callback_add(obani_boss_attack_square_draw, moby);
            if ((timer_tick_short(&pvars->timer) != 0 || pvars->unk_30C != 0) && (moby->anim_flags & 2)) {
                moby_anim_blend(moby, 9, 0, 2);
            }
        }
        break;
    case 21:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                pvars->unk_30C = 0;
                moby_anim_blend(moby, 0xF, 0, 8);
            }
            t = moby_anim_frame_number(moby);
            if (12.0f < t && t < 18.0f) {
                s32 i;
                hit_count = ball_damage_pushed_at_joint(moby, 3, 0.3f, 1, pvars->damage_record.damage, 1.0f, 0, 1, 0);
                for (i = 0; i < hit_count; i++) {
                    if (obani_boss_hit_mobys[i] == (s32)hero.body_moby) {
                        pvars->unk_30C = 1;
                    }
                }
            }
        }
        break;
    case 22:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                pvars->unk_30C = 0;
                moby_anim_blend(moby, 0x10, 0, 8);
            }
            t = moby_anim_frame_number(moby);
            if (13.0f < t && t < 16.0f) {
                s32 i;
                hit_count = ball_damage_pushed_at_joint(moby, 1, 0.3f, 1, pvars->damage_record.damage, 1.0f, 0, 1, 0);
                for (i = 0; i < hit_count; i++) {
                    if (obani_boss_hit_mobys[i] == (s32)hero.body_moby) {
                        pvars->unk_30C = 1;
                    }
                }
            }
        }
        break;
    case 23:
        {
            s32 i;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            for (i = 0; i < 5; i++) {
                f32 ang;
                f32 r;
                f32 sz;
                s32 col;
                s32 life;
                qzero(&velocity);
                col = 0xFF4B2FFF;
                velocity.z = rand_range(3.0f, 4.0f) * 0.020000001f;
                ang = rand_angle();
                r = rand_range(0.25f, 0.5f);
                point.x = fast_cos(ang) * r;
                point.y = fast_sin(ang) * r;
                point.z = 0.0f;
                vec_add_ba(&point, &point, &moby->position);
                life = FRAMES(rand_int(0x1E, 0x3C));
                sz = rand_range(0.1f, 0.3f);
                if (rand_below(2) != 0) {
                    col = 0xFF4E2BFF;
                }
                particle_spawn_drift(&point, &velocity, col, life, sz, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
            }
        }
        break;
    case 24:
        {
            s32 r;
            if (moby_state_entered(moby) != 0) {
                moby->opacity = 0x80;
                if (pvars->damage_record.health <= 0.0f) {
                    boss_fight_line_stop(moby->parent);
                    boss_fight_line_start(moby->parent, 0, 1);
                } else if (pvars->damage_record.health < pvars->damage_record.max_health * 0.1f) {
                    boss_fight_line_start(moby->parent, 1, 0);
                } else if (rand_below(5) == 0) {
                    boss_fight_line_start(moby->parent, rand_int(5, 9), 1);
                }
            }
            r = enemy_knockback_update(moby, &pvars->hit_block);
            if (pvars->damage_record.health <= 0.0f) {
                angle_approach(&moby->rotation.z,
                                  angle_sub(fast_atan2(obani_arena_center - moby->position.x, obani_arena_center_y - moby->position.y), 0.5235988f),
                                  &pvars->goal, pvars->turn_accel * 3.0f, pvars->turn_brake * 3.0f, pvars->max_turn_speed * 3.0f, 0);
            }
            if (r & 1) {
                moby_killed(moby, 0, 3);
                if (moby->anim_flags & 2) {
                    moby->anim_speed = 0.0f;
                }
                moby_set_state(moby, 0x19, -1);
            } else if (r & 2) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 2);
                }
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 25:
        if (boss_fight_line_finished(moby->parent) != 0) {
            moby->collision = 0;
        }
        if (moby->anim_flags & 2) {
            moby->anim_speed = 0.0f;
        }
        break;
    }
    {
        if (moby->state != 0x18 && moby->state != 0x19) {
            if (player_bolts.max_health * 0.1f <= obani_boss_last_hero_health - hero.health && moby->prev_state != 0x17 && moby->state != 0x17) {
                boss_fight_line_start(moby->parent, rand_int(0x11, 0x12), 1);
                obani_boss_last_hero_health = hero.health;
            } else if (hero.health < player_bolts.max_health * 0.1f && moby->prev_state != 0x17 && moby->state != 0x17) {
                boss_fight_line_start(moby->parent, 4, 0);
            }
        }
    }
    if (pvars->unk_300 == 3) {
        obani_boss_keep_in_arena(moby, &start_position, moby->state == 0x18);
    }
}
/* localdecomp:end func_L21_003A8050 */

/* localdecomp:start func_L21_003A97E8 */
extern u8 story_flags[];
extern void objectives_refresh_all(void);
void moby_set_state(void *, s32, s32);

/* On the first frame (state 0) sets up the boss's movement and combat pvars, scales its health
   by the percentage for the current fight phase and enters state 1. Returns 1 if it did so. */
s32 obani_boss_init(struct Moby *moby) {
    struct ObaniBossVars *pvars;
    s32 i;
    u8 *health_percent;

    if (moby->state != 0) {
        return 0;
    }
    pvars = moby->pvar;
    pvars->flags = 0;
    moby->collision = moby->pclass->collision;
    pvars->state = 0x18;
    pvars->behavior = 0xFF;
    pvars->light_hit_sequence = 0x15;
    pvars->heavy_hit_sequence = 0x17;
    pvars->death_sequence = 0x18;
    pvars->repel = 0.15f;
    pvars->no_flinch = 1;
    pvars->hit_speed = 0.3f;
    pvars->hit_up_speed = 0.0200000014f;
    pvars->hit_acceleration = 0.0100000007f;
    pvars->hit_fall_acceleration = 0.014f;
    pvars->damping = 0.00080000004f;
    pvars->finish_frame = 0xFF;
    pvars->probe_range = 0.5f;
    pvars->probe_offset = 0.5f;
    pvars->light_hit_key = 0;
    pvars->heavy_hit_key = 0;
    pvars->death_key = 0;
    pvars->death_stop_frame = 0;
    pvars->death_end_frame = 0;
    pvars->minimum_height = moby->position.z - 10.0f;
    pvars->ground_snap = 1.0f;
    pvars->walker_radius = 0.1f;
    pvars->heavy_hit_share = 0.2f;
    pvars->clearance = 0.2f;
    pvars->light_hit_share = 0.01f;
    pvars->special_scale = 0.5f;
    pvars->step_up = 2.0f;
    pvars->step_down = 2.0f;
    pvars->max_slope = 1.30899692f;
    pvars->turn_limit = 3.14159274f;
    pvars->gravity = 0.00392f;
    pvars->stop_distance = 0.5f;
    pvars->damage.aim_height = 1.2f;
    pvars->damage.life_state = 3;
    pvars->damage.hit_sound = 0;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;

    if (story_flags[0xD5] == 0) {
        story_flags[0xD5] |= 1;
        objectives_refresh_all();
    }
    i = 0;
    health_percent = (u8 *)pvars + 0x310;
    for (; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags[0xD5] >> i) & 1)) {
            pvars->damage.health = pvars->damage.health * ((f32)health_percent[i] * 0.01f);
            pvars->damage.max_health = pvars->damage.health;
            break;
        }
    }
    if (pvars->damage.max_health == 0 || pvars->damage.health <= 0.0f) {
        pvars->damage.max_health = 300;
        pvars->damage.health = 300.0f;
    }
    if (pvars->damage.damage == 0) {
        pvars->damage.damage = 2;
    }
    if (pvars->damage.damage2 == 0) {
        pvars->damage.damage2 = 3;
    }
    if (pvars->damage.damage3 == 0) {
        pvars->damage.damage3 = 5;
    }
    pvars->damage.look_distance = 0x28;
    pvars->damage.look_height = 0x60;
    pvars->unk_300 = 3;
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    moby_set_state(moby, 1, 0);
    return 1;
}
/* localdecomp:end func_L21_003A97E8 */

/* localdecomp:start func_L21_003A9B20 */
extern u8 story_flags_short[];
extern u8 camera_position[];
extern f32 D_L21_001DCF50;

extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);

/* Boss upkeep: advances the fight phase flags on a fresh start, limits incoming damage so health
   cannot fall far below the phase floor, may switch to state 14 or 15 when hit in state 13
   (probably a dodge), and looks for a target. */
void obani_boss_upkeep(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct ObaniBossUpkeepVars *pvars;
    struct MobyHit *damage;
    s32 i;
    f32 d;
    f32 k;

    pvars = moby->pvar;
    if ((*(unsigned long *)&moby->guber & 0xFFFF00FF00000000UL) == 0) {
        for (i = 0; i < 7; i++) {
            if ((u32)i < 8 && ((story_flags_short[0xD5] >> i) & 1)) {
                u32 j;
                story_flags_short[0xD5] &= ~(1 << i);
                objectives_refresh_all();
                j = i + 1;
                if (j < 8) {
                    story_flags_short[0xD5] |= 1 << j;
                }
                objectives_refresh_all();
                break;
            }
        }
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    damage = damage_queue_get(moby, -1, 0);
    if (damage != 0) {
        f32 health = pvars->health;
        f32 health_left = health - damage->damage;
        f32 health_floor = (f32)(pvars->max_health * pvars->unk_304) * 0.01f;
        if (health_left < health_floor) {
            damage->damage = (health - health_floor) + 1.0f;
        }
    }
    if (moby->state == 0xD && damage != 0) {
        if (rand_below(4) == 0) {
            moby->hit = 0xFF;
            moby_set_state(moby, rand_int(14, 15), -1);
        }
    }
    if (moby->state != 0x17) {
        if (pvars->timer != 0) {
            pvars->light_hit_sequence = 0xFF;
            pvars->heavy_hit_sequence = 0xFF;
        } else {
            pvars->light_hit_sequence = 0x15;
            pvars->heavy_hit_sequence = 0x17;
        }
    }
    if (pvars->health <= 0.0f) {
        pvars->light_hit_sequence = 0x15;
        pvars->heavy_hit_sequence = 0x17;
    }
    if (moby->state != 0x17 || pvars->health <= 0.0f) {
        enemy_take_hit(moby, &pvars->unk_36[154], 0, 0, 0);
    }
    if (damage != 0 && (s32)damage->attacker != 0 && pvars->timer == 0) {
        pvars->timer = 75;
    } else {
        timer_tick_short(&pvars->timer);
    }
    if ((*(unsigned long *)&moby->update_dist & 0x104100000000UL) == 0x4100000000UL && moby->collision == 0) {
    } else {
        if (0.0f < pvars->health) {
            enemy_roster_add(moby, 3);
        }
    }
    enemy_find_target(moby, -1, &obani_arena_center, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time += 1;
    }
    joint_layer_target_scale_by_flag(moby, &pvars->unk_E3[413], 5, 1, 2.5f);
}
/* localdecomp:end func_L21_003A9B20 */

/* localdecomp:start func_L21_003A9E88 */
#include "vu0.h"


typedef struct {
    vu0_q m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    s32 unk_50, unk_54;
    f32 unk_58;
    s32 unk_5C, unk_60;
    f32 unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} ObaniBossSquareQuad;

extern long fx_tex0(s32);
extern f32 angle_add(f32, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback: draws a textured square 1.8 units from the moby's position in each direction,
   at the height of joint 0 and turned toward it. */
void obani_boss_attack_square_draw(struct Moby *moby) {
    ObaniBossSquareQuad quad;
    f32 joint_position[4] __attribute__((aligned(16)));
    f32 center[4] __attribute__((aligned(16)));
    f32 corners[4][4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    s32 i;
    s32 degrees;
    f32 *corner;

    quad.tex0 = fx_tex0(0x65);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0xFF00000048L;
    quad.unk_70 = 0;
    quad.unk_58 = 1.0f;
    quad.unk_64 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.unk_4C = 0xFFFF20FF;
    quad.unk_48 = 0xFFFF20FF;
    quad.unk_44 = 0xFFFF20FF;
    quad.unk_40 = 0xFFFF20FF;
    quad.unk_50 = 0;
    quad.unk_54 = 0;
    quad.unk_5C = 0;
    quad.unk_60 = 0;
    moby_point_position(moby, 0, joint_position);
    *(vu0_q *)center = *(vu0_q *)&moby->position;
    center[2] = joint_position[2];
    corner = corners[0];
    degrees = 0;
    for (i = 0; i < 4; i++) {
        offset[0] = fast_cos(angle_add(fast_atan2(joint_position[0] - moby->position.x, joint_position[1] - moby->position.y), (f32)degrees * DEG_TO_RAD(1.0f))) * 1.8f;
        offset[1] = fast_sin(angle_add(fast_atan2(joint_position[0] - moby->position.x, joint_position[1] - moby->position.y), (f32)degrees * DEG_TO_RAD(1.0f))) * 1.8f;
        offset[2] = 0.0f;
        vec_add_ab(corner, center, offset);
        corner += 4;
        degrees += 90;
    }
    quad.m[0] = *(vu0_q *)corners[0];
    quad.m[2] = *(vu0_q *)corners[1];
    quad.m[3] = *(vu0_q *)corners[2];
    quad.m[1] = *(vu0_q *)corners[3];
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L21_003A9E88 */
