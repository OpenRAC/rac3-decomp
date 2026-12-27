#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L34_0034F718 */

extern struct Hero hero;
extern f32 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern u8 zero_vector_phoenix_attack;
extern u8 *vidcomic_particle_type_textures_l34[];
extern u8 *D_L34_0021F228[];
extern u8 *D_L34_0021F2EC[];
extern u8 *D_L34_0021F384[];
extern f32 vidcomic_gunner_stance_shot_frame;
extern s32 vidcomic_gunner_wake_aim_frames;
extern f32 vidcomic_gunner_side_scale;
extern s32 vidcomic_gunner_aim_frames;
extern f32 vidcomic_gunner_shot_frame;
extern f32 vidcomic_gunner_turn_accel_degrees;
extern f32 vidcomic_gunner_turn_speed_degrees;
extern f32 vidcomic_gunner_spline_speed;
extern f32 vidcomic_gunner_walk_speed;
extern f32 vidcomic_gunner_acceleration;
extern f32 vidcomic_gunner_view_margin;
__asm__(".extern D_L34_001DD724, 4");
__asm__(".extern D_L34_001DD728, 4");
__asm__(".extern D_L34_001DD72C, 4");
__asm__(".extern D_L34_001DD730, 4");
__asm__(".extern D_L34_001DD734, 4");
__asm__(".extern D_L34_001DD738, 4");
__asm__(".extern D_L34_001DD73C, 4");
__asm__(".extern D_L34_001DD740, 4");
__asm__(".extern D_L34_001DD744, 4");
__asm__(".extern D_L34_001DD748, 4");
__asm__(".extern D_L34_001DD74C, 4");

extern f32 vec_distance_xy(void *, void *);
extern void vidcomic_gunner_take_hit(u8 *);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_gunner_init(u8 *);
extern s32 timer_tick(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 vidcomic_gunner_turn_to_hero(u8 *);
extern s32 vidcomic_gunner_should_wake(struct Moby *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_follow_spline_index(void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void walker_step_facing_point(void *, void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern s32 colour_lerp(s32, s32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 anim_frame_reached(void *, f32);
extern void vidcomic_gunner_fire(u8 *);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_remove(void *);
extern f32 fabsf(f32);

/* Update of an armed vid-comic enemy: it waits for its trigger or the hero (states 1 and 2), may
   follow a spline (3), walks toward the hero (4), takes aim (6) and fires (7), turns to the hero
   once (9), flinches (8) and is removed once dead (0x42). State 10 is a reaction to hero state
   0x9E. */
void vidcomic_gunner_update(struct Moby *moby) {
    struct VidcomicGunnerVars *pvars;
    struct Hero *g;
    f32 hero_distance;
    f32 walk_speed;
    u8 fade;
    s32 color;
    s32 end_color;
    s32 i;
    struct Particle *particle;
    vu0_v4 joint_pos;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    s32 lifetime;

    pvars = moby->pvar;
    hero_distance = vec_distance_xy(&moby->position, hero_position);
    vidcomic_gunner_take_hit(moby);
    mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
    vec_set_length(&moby->matrix[1], &moby->matrix[1], vidcomic_gunner_side_scale);
    switch (moby->state) {
    case 0:
        vidcomic_gunner_init(moby);
        break;
    case 1:
        if (pvars->unk_270 != 0 && timer_tick(pvars->unk_274)) {
            moby->mode_flags &= ~0x41;
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (pvars->spline_index != -1) {
            moby_set_state(moby, 3, -1);
            return;
        }
        if (moby_state_entered(moby)) {
            pvars->unk_250 = vidcomic_gunner_wake_aim_frames;
            if (pvars->unk_254 != 0) {
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 9);
                }
            } else {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 9);
                }
            }
        }
        vidcomic_gunner_turn_to_hero(moby);
        if (vidcomic_gunner_should_wake(moby)) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 3:
        walker_set_params(moby, vidcomic_gunner_acceleration * 0.00040000002f, vidcomic_gunner_spline_speed * 0.020000001f,
                          vidcomic_gunner_turn_accel_degrees * 0.017453292f * 0.00040000002f,
                          vidcomic_gunner_turn_speed_degrees * 0.017453292f * 0.020000001f);
        walker_follow_spline_index(moby, pvars->spline_index);
        if (moby->cur_seq != 0xC) {
            moby_anim_blend(moby, 0xC, 0, 7);
        }
        moby->anim_speed = 0.92f;
        if (vidcomic_gunner_should_wake(moby)) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 10:
        if (moby->cur_seq != 0xE) {
            moby_anim_blend(moby, 0xE, 2, 6);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 5:
        if (pvars->unk_268 + 1.5f < hero_distance) {
            moby_set_state(moby, 4, -1);
            break;
        }
        if (pvars->unk_27C != 0) {
            struct Hero *g = &hero;
            if (angle_between(moby->rotation.z,
                              fast_atan2(g->pos.x - moby->position.x,
                                            g->pos.y - moby->position.y)) < 0.17453292f) {
                if (moby->cur_seq != 0xF) {
                    moby_anim_blend(moby, 0xF, 8, 9);
                }
                moby_set_state(moby, 9, -1);
                pvars->unk_27C = 0;
                break;
            }
        }
        pvars->unk_254 = 1;
        if (moby->cur_seq != 9) {
            moby_anim_blend(moby, 9, 0, 7);
        }
        {
            s32 prev = pvars->unk_278;
            pvars->unk_278 = vidcomic_gunner_aim_frames;
            pvars->unk_250 = prev;
        }
        moby_set_state(moby, 6, -1);
        break;
    case 4:
        walk_speed = vidcomic_gunner_walk_speed;
        if (pvars->walk_speed != 0.0f) {
            walk_speed = pvars->walk_speed;
        }
        walker_set_params(moby, vidcomic_gunner_acceleration * 0.00040000002f, walk_speed * 0.020000001f,
                          vidcomic_gunner_turn_accel_degrees * 0.017453292f * 0.00040000002f,
                          vidcomic_gunner_turn_speed_degrees * 0.017453292f * 0.020000001f);
        walker_step_facing_point(moby, hero_position);
        if (hero_distance < pvars->unk_268) {
            moby_set_state(moby, 5, -1);
        }
        if (moby->cur_seq != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 6);
        }
        break;
    case 6:
        vidcomic_gunner_turn_to_hero(moby);
        if (moby_state_entered(moby) && vidcomic_point_in_view(&moby->position, vidcomic_gunner_view_margin)) {
            moby_play_sound(6, 0, moby);
        }
        moby_point_position(moby, 0, &joint_pos);
        muzzle_pos = joint_pos;
        muzzle_pos.x += -moby->matrix[0].x * 0.6f;
        muzzle_pos.y -= 0.24f;
        muzzle_pos.z += 0.15f;
        fade = 0x7F - pvars->unk_250 * 4;
        color = colour_lerp(0x95227E, 0xFF45DA, (f32)fade / 127.0f) | (fade << 24);
        particle = particle_spawn_spinning_sprite(&muzzle_pos, &zero_vector_phoenix_attack, 2, 1, color, color, 315000.0f, 315000.0f, 0.0f, 0);
        if (particle != 0) {
            particle->texture = *D_L34_0021F2EC[0];
            particle->blend = rand_below(2) ? 0x44 : 0x48;
        }
        muzzle_pos = joint_pos;
        muzzle_pos.x += moby->matrix[0].x * 0.2f;
        vec_scale(&velocity, &moby->matrix[0], 0.060000002f);
        particle = particle_spawn_spinning_sprite(&muzzle_pos, &velocity, 0xE, 1, 0x7F00B4FF, 0xB4FF, 147000.0f, 42000.0f, -5.0f, 0);
        if (particle != 0) {
            particle->texture = *D_L34_0021F228[0];
            particle->blend = rand_below(2) ? 0x44 : 0x48;
        }
        particle = particle_spawn_spinning_sprite(&muzzle_pos, &velocity, 7, 1, 0x50007EFF, 0x7EFF, 63000.004f, 21000.0f, 0.0f, 0);
        if (particle != 0) {
            particle->texture = *D_L34_0021F384[0];
            particle->blend = 0x48;
        }
        for (i = 0; i < 2; i++) {
            color = rand_below(4) ? 0x504A5053 : 0x40111111;
            end_color = color & 0xFFFFFF;
            vec_scale(&velocity, &moby->matrix[0], rand_range(0.6f, 3.0f) * 0.020000001f);
            lifetime = rand_int(0x19, 0x23);
            particle = particle_spawn_spinning_sprite(&muzzle_pos, &velocity, lifetime, 1, color, end_color, 105000.0f, 262500.0f, rand_range(-5.0f, -10.0f), 0);
            if (particle != 0) {
                particle->texture = *vidcomic_particle_type_textures_l34[4];
                particle->blend = rand_below(2) ? 0x44 : 0x48;
            }
        }
        if (timer_tick(&pvars->unk_250)) {
            struct Hero *g = &hero;
            if (angle_between(moby->rotation.z,
                              fast_atan2(g->pos.x - moby->position.x,
                                            g->pos.y - moby->position.y)) < 0.17453292f) {
                if (pvars->unk_254 != 0) {
                    if (moby->cur_seq != 0xA) {
                        moby_anim_blend(moby, 0xA, 1, 3);
                    }
                } else {
                    if (moby->cur_seq != 6) {
                        moby_anim_blend(moby, 6, 1, 3);
                    }
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 7:
        vidcomic_gunner_turn_to_hero(moby);
        moby->anim_speed = 0.57f;
        if (anim_frame_reached(moby, pvars->unk_254 != 0 ? vidcomic_gunner_stance_shot_frame : vidcomic_gunner_shot_frame)) {
            if (vidcomic_point_in_view(&moby->position, vidcomic_gunner_view_margin)) {
                vidcomic_gunner_fire(moby);
            }
            g = &hero;
            if (angle_between(moby->rotation.z,
                              fast_atan2(g->pos.x - moby->position.x,
                                            g->pos.y - moby->position.y)) > 1.5707964f
                || fabsf(g->pos.z - moby->position.z) > 2.0f) {
                pvars->unk_250 = 0x2A;
                if (pvars->unk_254 != 0) {
                    if (moby->cur_seq != 9) {
                        moby_anim_blend(moby, 9, 0, 7);
                    }
                } else {
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 7);
                    }
                }
                moby_set_state(moby, 6, -1);
                break;
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 9);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 9:
        moby->anim_speed = 0.8f;
        if (anim_frame_reached(moby, 28.0f) || (moby->anim_flags & 2)) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 7);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    case 8:
        enemy_knockback_update(moby, &pvars->reaction);
        if (anim_frame_reached(moby, 13.0f)) {
            if (pvars->unk_254 != 0) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 7);
                }
            } else {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 7);
                }
            }
            pvars->unk_250 = 0xC;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            moby_remove(moby);
            return;
        }
        break;
    }
    {
        struct Hero *h = &hero;
        if (h->state == 0x9E && h->state_timer < 0x1F
            && vec_distance_xy(&moby->position, &h->pos) < 10.0f) {
            u8 st = moby->state;
            if (st != 0x42 && st != 1 && st != 10 && !rand_below(9)) {
                moby_set_state(moby, 10, -1);
            }
        }
    }
}
/* localdecomp:end func_L34_0034F718 */

/* localdecomp:start func_L34_003502C8 */
extern void tyhrranoid_saucer_alert_group(void *);

/* Returns 1 once the enemy should wake: it has been triggered, or the hero is level with it and
   within the range at pvars+0x264 along x. It then alerts its group and waits out the delay at
   pvars+0x274. */
s32 vidcomic_gunner_should_wake(struct Moby *moby) {
    struct VidcomicGunnerVars *pvars;
    struct Hero *ratchet;

    pvars = moby->pvar;
    if (pvars->unk_270 != 0
        || ((ratchet = &hero),
            fabsf(ratchet->ground_z - moby->position.z) < 1.0f
            && fabsf(ratchet->pos.x - moby->position.x) < pvars->unk_264)) {
        tyhrranoid_saucer_alert_group(moby);
        return timer_tick(pvars->unk_274) != 0;
    }
    return 0;
}
/* localdecomp:end func_L34_003502C8 */
