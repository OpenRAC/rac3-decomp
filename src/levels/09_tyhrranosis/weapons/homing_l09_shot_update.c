#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L09_003E75B0 */
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void missile_spring_turn(void *, void *, void *, void *, f32, f32, void *, f32, f32, s32);
extern void matrix_to_angles(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void homing_shot_trail(struct Moby *);
extern u8 world_up_axis[] __attribute__((section(".sdata")));
extern s32 coll_query_mobys[];
extern struct Hero hero;
extern vu0_v4 hero_position;

/* Update for a flying shot. Mode 0 turns slowly toward its aim point and explodes on the first
   collision; modes 1 and 2 steer with a spring, damage the target moby on contact and also
   explode against the world. Otherwise it leaves a jet puff trail. */
void homing_l09_shot_update(struct Moby *moby) {
    struct HomingShotL09Vars *pvars;
    u8 *pos;
    s32 hit_count;
    s32 i;
    f32 turn;
    vu0_v4 old_position;
    vu0_v4 delta;
    u8 buf[32];
    vu0_v4 push;

    pos = &moby->position;
    pvars = moby->pvar;
    old_position = moby->position;
    if (pvars->unk_2F == 0) {
        vec_sub_ba(&delta, &moby->position, &pvars->position);
        if (pvars->no_turn == 0 && vec3_dot(moby->matrix, &delta) < 0.0f) {
            turn = angle_sub(fast_atan2(pvars->position.x - moby->position.x,
                                            pvars->position.y - moby->position.y),
                              moby->rotation.z);
            if (turn > 0.0104719764f) {
                turn = 0.0104719764f;
            } else if (turn < -0.0104719764f) {
                turn = -0.0104719764f;
            }
            moby->rotation.z = angle_add(moby->rotation.z, turn);
        }
    } else {
        if (pvars->unk_2F == 1) {
            missile_spring_turn(pos, moby->matrix, &pvars->position, pvars->unk_28, 0.003f, 0.003f, world_up_axis, 0.0f, 0.0f, 0);
            matrix_to_angles(moby->matrix, &moby->rotation);
        } else {
            missile_spring_turn(pos, moby->matrix, &pvars->position, pvars->unk_28, 0.003f, 0.003f, world_up_axis, 0.0f, 7.0f, 0);
            matrix_to_angles(moby->matrix, &moby->rotation);
        }
    }
    vec_set_length(moby->matrix, moby->matrix, 1.0f);
    vec_scale(pvars, moby->matrix, pvars->unk_24);
    vec_add_ab(&moby->position, pvars, &moby->position);
    if (pvars->unk_2F == 0) {
        damage_info_fill_unpushed(buf, moby, pvars->no_turn ? 0x1090001 : 0x1010001, (f32)pvars->damage);
        if (coll_line(&old_position, &moby->position, 0, moby->parent, buf) != 0
            || ball_damage(&moby->position, 0, 0.1f, moby->parent, buf) != 0) {
            moby_play_sound(0, 0, moby);
            explosion_spawn(&moby->position, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
        } else {
            goto miss;
        }
    } else {
        hit_count = ball_damage(&moby->position, 1, 1.0f, moby, 0);
        if (hit_count != 0) {
            for (i = 0; i < hit_count; i++) {
                if (coll_query_mobys[i] == (s32)pvars->target) {
                    if (pvars->unk_2F == 2) {
                        vec_scale(&push, moby->parent->matrix, 10.0f);
                        push.w = 5627.9248f;
                    } else {
                        vec_scale(&push, moby->parent->matrix, 4.0f);
                        push.w = 5627.9248f;
                    }
                    damage_info_fill(&delta, moby, 1, (f32)pvars->damage, &push);
                    if (pvars->unk_2F == 2) {
                        hero.invulnerable_frames = 0;
                    }
                    damage_queue((void *)coll_query_mobys[i], &delta);
                    moby_play_sound(0, 0, moby);
                    explosion_spawn(&moby->position, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                        0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                        0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    moby_remove(moby);
                    return;
                }
            }
        }
        if (coll_line(&old_position, &moby->position, 0, moby->parent, 0) != 0
            || coll_sphere_push(&moby->position, 0, 0.1f, moby->parent) != 0) {
            damage_info_fill_unpushed(&delta, moby, 0x10000, (f32)pvars->damage);
            ball_damage(&moby->position, 0, 1.7f, moby, &delta);
            moby_play_sound(0, 0, moby);
            explosion_spawn(&moby->position, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
        } else {
            goto miss;
        }
    }
    return;
miss:
    /* A mode 2 shot aimed at a class 0 moby (probably the hero) keeps following the hero's
       position. */
    if (pvars->target != 0 && ((struct Moby *)pvars->target)->oclass == 0 && pvars->unk_2F == 2) {
        pvars->position = hero_position;
    }
    homing_shot_trail(moby);
}
/* localdecomp:end func_L09_003E75B0 */

/* localdecomp:start func_L09_003E7BC0 */
extern vu0_v4 hero_beam_target_block;

extern struct Moby *moby_spawn(s32, s32);
extern f32 vec_length(void *);
extern void vec3_cross(void *, void *, void *);
extern void moby_update_bounds(void *);

/* Spawns a shot (class 0x1C0C) at position with the given velocity, owner, target moby and
   damage. homing and strong_homing pick mode 1 or 2; no_turn stops a mode 0 shot from steering.
   Returns the moby, or 0. */
struct Moby *homing_l09_shot_spawn(s32 owner, vu0_v4 *position, vu0_v4 *velocity, u8 *target, s16 damage, s32 no_turn, s32 homing, s32 strong_homing) {
    struct Moby *shot;
    struct HomingShotL09Vars *pvars;
    struct Moby *target_moby;
    vu0_v4 forward;

    shot = moby_spawn(0x1C0C, 0x80);
    if (shot != 0) {
        shot->update_dist = 0xFF;
        *(s32 *)&shot->parent = owner;
        shot->draw_dist = 0xFF;
        shot->in_view = 1;
        shot->scale = shot->pclass->scale * 0.4f;
        pvars = shot->pvar;
        shot->position = *position;
        pvars->unk_00 = *velocity;
        pvars->target = target;
        pvars->unk_24 = vec_length(velocity);
        pvars->damage = damage;
        pvars->no_turn = no_turn;
        if (strong_homing != 0) {
            pvars->unk_2F = 2;
        } else if (homing != 0) {
            pvars->unk_2F = 1;
        } else {
            pvars->unk_2F = 0;
        }
        target_moby = pvars->target;
        if (target_moby != 0 && target_moby->oclass == 0 && pvars->unk_2F != 2) {
            pvars->position = hero_beam_target_block;
        } else if (target_moby != 0) {
            pvars->position = target_moby->position;
        }
        vec_set_length(&forward, velocity, 1.0f);
        shot->matrix[0] = forward;
        vec3_cross(&shot->matrix[1], shot->matrix, world_up_axis);
        vec_set_length(&shot->matrix[1], &shot->matrix[1], 1.0f);
        vec3_cross(&shot->matrix[2], &shot->matrix[1], shot->matrix);
        shot->matrix[0].w = shot->matrix[1].w = shot->matrix[2].w = 0.0f;
        matrix_to_angles(shot->matrix, &shot->rotation);
        moby_update_bounds(shot);
    }
    return shot;
}
/* localdecomp:end func_L09_003E7BC0 */

/* localdecomp:start func_L09_003E7DA8 */
extern s32 D_L09_001DF2A8;
__asm__(".extern D_L09_001DF2A8, 4");
extern f32 rand_range(f32, f32);
extern void particle_spawn_jet(struct Moby *, void *, f32 *, s32 *, s32);

/* Emits one jet puff behind a shot, drifting backwards at about the shot's speed with a little
   random sideways motion. */
void homing_shot_trail(struct Moby *moby) {
    struct HomingShotL09Vars *pvars;
    f32 speed;
    f32 position[4];
    f32 velocity[4];
    pvars = moby->pvar;
    speed = vec_length(pvars);
    velocity[0] = rand_range(-1.0f, -0.9f) * speed;
    velocity[1] = rand_range(-0.05f, 0.05f) * speed;
    velocity[2] = rand_range(-0.05f, 0.05f) * speed;
    vec_sub_ab(position, &moby->position, pvars);
    particle_spawn_jet(moby, position, velocity, &D_L09_001DF2A8, 1);
}
/* localdecomp:end func_L09_003E7DA8 */
