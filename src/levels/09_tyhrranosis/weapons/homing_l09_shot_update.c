#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L09_003E75B0 */
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void func_L01_0044C3C0(void *, void *, void *, void *, f32, f32, void *, f32, f32, s32);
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
extern void homing_shot_trail(u8 *);
extern u8 world_up_axis[] __attribute__((section(".sdata")));
extern s32 coll_query_mobys[];
typedef struct { u8 pad[0x1DC]; s16 f1DC; } HomingShotHeroFields;
extern HomingShotHeroFields hero;
extern vu0_v4 hero_position;

/* Update for a flying shot. Mode 0 turns slowly toward its aim point and explodes on the first
   collision; modes 1 and 2 steer with a spring, damage the target moby on contact and also
   explode against the world. Otherwise it leaves a jet puff trail. */
void homing_l09_shot_update(u8 *moby) {
    u8 *pvars;
    u8 *pos;
    s32 hit_count;
    s32 i;
    f32 turn;
    vu0_v4 old_position;
    vu0_v4 delta;
    u8 buf[32];
    vu0_v4 push;

    pos = moby + 0x10;
    pvars = *(u8 **)(moby + 0x68);
    old_position = *(vu0_v4 *)(moby + 0x10);
    if (pvars[0x2F] == 0) {
        vec_sub_ba(&delta, moby + 0x10, pvars + 0x10);
        if (pvars[0x2E] == 0 && vec3_dot(moby + 0xC0, &delta) < 0.0f) {
            turn = angle_sub(fast_atan2(*(f32 *)(pvars + 0x10) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(pvars + 0x14) - *(f32 *)(moby + 0x14)),
                              *(f32 *)(moby + 0xF8));
            if (turn > 0.0104719764f) {
                turn = 0.0104719764f;
            } else if (turn < -0.0104719764f) {
                turn = -0.0104719764f;
            }
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), turn);
        }
    } else {
        if (pvars[0x2F] == 1) {
            func_L01_0044C3C0(pos, moby + 0xC0, pvars + 0x10, pvars + 0x28, 0.003f, 0.003f, world_up_axis, 0.0f, 0.0f, 0);
            matrix_to_angles(moby + 0xC0, moby + 0xF0);
        } else {
            func_L01_0044C3C0(pos, moby + 0xC0, pvars + 0x10, pvars + 0x28, 0.003f, 0.003f, world_up_axis, 0.0f, 7.0f, 0);
            matrix_to_angles(moby + 0xC0, moby + 0xF0);
        }
    }
    vec_set_length(moby + 0xC0, moby + 0xC0, 1.0f);
    vec_scale(pvars, moby + 0xC0, *(f32 *)(pvars + 0x24));
    vec_add_ab(moby + 0x10, pvars, moby + 0x10);
    if (pvars[0x2F] == 0) {
        damage_info_fill_unpushed(buf, moby, pvars[0x2E] ? 0x1090001 : 0x1010001, (f32)*(s16 *)(pvars + 0x2C));
        if (coll_line(&old_position, moby + 0x10, 0, *(void **)(moby + 0xB8), buf) != 0
            || ball_damage(moby + 0x10, 0, 0.1f, *(void **)(moby + 0xB8), buf) != 0) {
            moby_play_sound(0, 0, moby);
            explosion_spawn(moby + 0x10, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
        } else {
            goto miss;
        }
    } else {
        hit_count = ball_damage(moby + 0x10, 1, 1.0f, moby, 0);
        if (hit_count != 0) {
            for (i = 0; i < hit_count; i++) {
                if (coll_query_mobys[i] == *(s32 *)(pvars + 0x20)) {
                    if (pvars[0x2F] == 2) {
                        vec_scale(&push, *(u8 **)(moby + 0xB8) + 0xC0, 10.0f);
                        push.w = 5627.9248f;
                    } else {
                        vec_scale(&push, *(u8 **)(moby + 0xB8) + 0xC0, 4.0f);
                        push.w = 5627.9248f;
                    }
                    damage_info_fill(&delta, moby, 1, (f32)*(s16 *)(pvars + 0x2C), &push);
                    if (pvars[0x2F] == 2) {
                        hero.f1DC = 0;
                    }
                    damage_queue((void *)coll_query_mobys[i], &delta);
                    moby_play_sound(0, 0, moby);
                    explosion_spawn(moby + 0x10, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                        0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                        0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    moby_remove(moby);
                    return;
                }
            }
        }
        if (coll_line(&old_position, moby + 0x10, 0, *(void **)(moby + 0xB8), 0) != 0
            || coll_sphere_push(moby + 0x10, 0, 0.1f, *(void **)(moby + 0xB8)) != 0) {
            damage_info_fill_unpushed(&delta, moby, 0x10000, (f32)*(s16 *)(pvars + 0x2C));
            ball_damage(moby + 0x10, 0, 1.7f, moby, &delta);
            moby_play_sound(0, 0, moby);
            explosion_spawn(moby + 0x10, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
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
    if (*(u8 **)(pvars + 0x20) != 0 && *(s16 *)(*(u8 **)(pvars + 0x20) + 0xAA) == 0 && pvars[0x2F] == 2) {
        *(vu0_v4 *)(pvars + 0x10) = hero_position;
    }
    homing_shot_trail(moby);
}
/* localdecomp:end func_L09_003E75B0 */

/* localdecomp:start func_L09_003E7BC0 */
extern vu0_v4 hero_beam_target_block;

extern void *moby_spawn(s32, s32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(void *);

/* Spawns a shot (class 0x1C0C) at position with the given velocity, owner, target moby and
   damage. homing and strong_homing pick mode 1 or 2; no_turn stops a mode 0 shot from steering.
   Returns the moby, or 0. */
u8 *homing_l09_shot_spawn(s32 owner, vu0_v4 *position, vu0_v4 *velocity, u8 *target, s16 damage, s32 no_turn, s32 homing, s32 strong_homing) {
    u8 *shot;
    u8 *pvars;
    u8 *target_moby;
    vu0_v4 forward;

    shot = moby_spawn(0x1C0C, 0x80);
    if (shot != 0) {
        shot[0x30] = 0xFF;
        *(s32 *)(shot + 0xB8) = owner;
        *(s16 *)(shot + 0x32) = 0xFF;
        shot[0x31] = 1;
        *(f32 *)(shot + 0x2C) = *(f32 *)(*(u8 **)(shot + 0x24) + 0x24) * 0.4f;
        pvars = *(u8 **)(shot + 0x68);
        *(vu0_v4 *)(shot + 0x10) = *position;
        *(vu0_v4 *)pvars = *velocity;
        *(u8 **)(pvars + 0x20) = target;
        *(f32 *)(pvars + 0x24) = vec_length(velocity);
        *(s16 *)(pvars + 0x2C) = damage;
        pvars[0x2E] = no_turn;
        if (strong_homing != 0) {
            pvars[0x2F] = 2;
        } else if (homing != 0) {
            pvars[0x2F] = 1;
        } else {
            pvars[0x2F] = 0;
        }
        target_moby = *(u8 **)(pvars + 0x20);
        if (target_moby != 0 && *(s16 *)(target_moby + 0xAA) == 0 && pvars[0x2F] != 2) {
            *(vu0_v4 *)(pvars + 0x10) = hero_beam_target_block;
        } else if (target_moby != 0) {
            *(vu0_v4 *)(pvars + 0x10) = *(vu0_v4 *)(target_moby + 0x10);
        }
        vec_set_length(&forward, velocity, 1.0f);
        *(vu0_v4 *)(shot + 0xC0) = forward;
        vec3_cross(shot + 0xD0, shot + 0xC0, world_up_axis);
        vec_set_length(shot + 0xD0, shot + 0xD0, 1.0f);
        vec3_cross(shot + 0xE0, shot + 0xD0, shot + 0xC0);
        *(f32 *)(shot + 0xCC) = *(f32 *)(shot + 0xDC) = *(f32 *)(shot + 0xEC) = 0.0f;
        matrix_to_angles(shot + 0xC0, shot + 0xF0);
        moby_update_bounds(shot);
    }
    return shot;
}
/* localdecomp:end func_L09_003E7BC0 */

/* localdecomp:start func_L09_003E7DA8 */
extern s32 D_L09_001DF2A8;
__asm__(".extern D_L09_001DF2A8, 4");
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern void particle_spawn_jet(u8 *, void *, f32 *, s32 *, s32);

/* Emits one jet puff behind a shot, drifting backwards at about the shot's speed with a little
   random sideways motion. */
void homing_shot_trail(u8 *moby) {
    u8 *pvars;
    f32 speed;
    f32 position[4];
    f32 velocity[4];
    pvars = *(u8 **)(moby + 0x68);
    speed = vec_length(pvars);
    velocity[0] = rand_range(-1.0f, -0.9f) * speed;
    velocity[1] = rand_range(-0.05f, 0.05f) * speed;
    velocity[2] = rand_range(-0.05f, 0.05f) * speed;
    vec_sub_ab(position, moby + 0x10, pvars);
    particle_spawn_jet(moby, position, velocity, &D_L09_001DF2A8, 1);
}
/* localdecomp:end func_L09_003E7DA8 */
