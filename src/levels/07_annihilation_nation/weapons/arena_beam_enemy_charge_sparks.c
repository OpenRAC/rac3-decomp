#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

extern void moby_point_position(struct Moby *, s32, f32 *);

/* localdecomp:start func_L07_003AB4B8 */
/* Spawns two charge-up sparks per frame at the firing arm: each starts a short way off in a
   random direction and streaks back into the muzzle before the attack timer runs out. */
void arena_beam_enemy_charge_sparks(struct Moby *moby) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void particle_spawn_moving_ray(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    vu0_q muzzle, velocity, origin;
    struct ArenaBeamEnemyVars *pvars = moby->pvar;
    s32 i;
    moby_point_position(moby, pvars->unk_533, (f32 *)&muzzle);
    for (i = 1; i >= 0; i--) {
        f32 speed, angle, pitch;
        s32 life;
        speed = rand_range(3.0f, 5.0f);
        angle = rand_range(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        angle = angle_wrap_front(moby->rotation.z + pvars->layer_260.rotation.z + angle);
        pitch = rand_range(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        dir_from_angles(&velocity, speed, angle, pitch);
        life = rand_int(20, 30);
        if (pvars->timer < life) life = pvars->timer;
        origin = muzzle;
        vec_add_ab(&origin, &muzzle, &velocity);
        vec_scale(&velocity, &velocity, -1.0f / life);
        particle_spawn_moving_ray(&origin, &velocity, life, 0x80808020, 0x30FF8020, 4, 0, 0.04f, 3.0f, 1.5f, 0.5f);
    }
}
/* localdecomp:end func_L07_003AB4B8 */

/* localdecomp:start func_L07_003AB678 */
extern struct ParticleTextureLists particle_texture_lists_l07;
extern void moby_point_position(struct Moby *a, s32 b, f32 *out);

/* Spawns up to one or two flame particles at the tip of the beam, each as a colored flame with a
   smaller white core. */
void arena_beam_enemy_tip_flames(struct Moby *moby) {
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void vec_jitter(void *, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, f32, f32, s32, f32);
    vu0_v4 tip;
    vu0_v4 position;
    vu0_v4 velocity;
    struct ArenaBeamEnemy2Vars *pvars = moby->pvar;
    f32 speed;
    f32 angle;
    f32 size;
    s32 count;
    s32 i;
    s32 duration;
    u8 kind;
    u8 frame;
    struct Particle *particle;

    if (pvars->fraction == 1.0f) {
        tip = pvars->unk_520;
    } else {
        moby_point_position(moby, pvars->unk_533, (f32 *)&position);
        vec_sub_ba(&tip, &pvars->unk_520, &position);
        vec_scale(&tip, &tip, pvars->fraction);
        vec_add_ab(&tip, &position, &tip);
    }
    count = rand_int(0, 2);
    for (i = 0; i < count; i++) {
        position = tip;
        vec_jitter(&position, 0.3f);
        speed = rand_range(3.0f, 5.5f) * 0.020000001f;
        angle = rand_angle();
        dir_from_angles(&velocity, speed, angle, rand_range(1.0471976f, 3.1415927f));
        kind = 253;
        if (rand_below(2) == 0) {
            kind = 3;
        }
        frame = rand_below(256);
        duration = (rand_int(20, 40) * 5 + 2) / 6;
        size = rand_range(0.25f, 0.75f) * 210000.0f;
        particle = particle_spawn_flame(&position, &velocity, duration, 0x806020, kind, 127, 0, size, size, 0, 0.00392f);
        if (particle) {
            particle->texture = *particle_texture_lists_l07.texture;
            frame = particle->spin + 32;
        }
        size *= 0.3f;
        particle = particle_spawn_flame(&position, &velocity, duration, 0xFFFFFF, kind, 127, 64, size, size, 0, 0.00392f);
        if (particle) {
            particle->spin = frame;
            particle->texture = *particle_texture_lists_l07.texture;
        }
    }
}
/* localdecomp:end func_L07_003AB678 */

/* localdecomp:start func_L07_003AB918 */
typedef struct {
    vu0_v4 vertex[4];
    s32 color[4];
    f32 uv[8];
    u8 rest[0x20];
} ArenaBeamQuad;
extern vu0_v4 annihilation_camera;
/* Draw callback for the beam: two camera-facing quads from the firing arm to the beam's tip (the
   second scrolls its texture), plus glow sprites at both ends. The width shrinks over the last
   10 frames of the attack timer. */
void arena_beam_enemy_beam_draw(struct Moby *moby) {
    extern void moby_point_position(struct Moby *, s32, f32 *);
    extern void vec_scale(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 rand_angle(void);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    vu0_v4 start;
    vu0_v4 direction;
    vu0_v4 end;
    vu0_v4 start_side;
    vu0_v4 end_side;
    ArenaBeamQuad quad;
    struct ArenaBeamEnemy2Vars *pvars = moby->pvar;
    f32 fraction = (f32)pvars->unk_530 / 10.0f;
    f32 width;
    f32 core_width;
    f32 length;
    f32 roll;
    if (fraction > 1.0f) fraction = 1.0f;
    moby_point_position(moby, pvars->unk_533, (f32 *)&start);
    vec_sub_ab(&direction, &pvars->unk_520, &start);
    if (pvars->fraction == 1.0f) {
        end = *(vu0_v4 *)&pvars->unk_520;
    } else {
        vec_scale(&end, &direction, pvars->fraction);
        vec_add_ab(&end, &start, &end);
    }
    vec_sub_ab(&start_side, &start, &annihilation_camera);
    width = fraction * 0.25f;
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length(&start_side, &start_side, width);
    vec_sub_ab(&end_side, &end, &annihilation_camera);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length(&end_side, &end_side, width);
    fx_quad_setup(&quad, 0x2B, 1, 0x80);
    quad.color[3] = 0x40802020;
    quad.color[2] = 0x40802020;
    quad.color[1] = 0x40802020;
    quad.color[0] = 0x40802020;
    vec_add_ba(&quad.vertex[0], &start, &start_side);
    vec_sub_ab(&quad.vertex[1], &start, &start_side);
    vec_add_ba(&quad.vertex[2], &end, &end_side);
    vec_sub_ab(&quad.vertex[3], &end, &end_side);
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, 0x27, 1, 0x80);
    core_width = fraction * 0.35f;
    quad.color[1] = -256;
    quad.color[3] = 0x80FF0000;
    quad.color[0] = -256;
    quad.color[2] = 0x80FF0000;
    vec_set_length(&start_side, &start_side, core_width);
    vec_set_length(&end_side, &end_side, core_width);
    vec_add_ba(&quad.vertex[0], &start, &start_side);
    vec_sub_ab(&quad.vertex[1], &start, &start_side);
    vec_add_ba(&quad.vertex[2], &end, &end_side);
    vec_sub_ab(&quad.vertex[3], &end, &end_side);
    length = pvars->fraction * 4.0f;
    quad.uv[0] = 0.0f - pvars->unk_534;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f - pvars->unk_534;
    quad.uv[3] = 1.0f;
    quad.uv[4] = length - pvars->unk_534;
    quad.uv[5] = 0.0f;
    quad.uv[6] = length - pvars->unk_534;
    quad.uv[7] = 1.0f;
    fx_quad_draw(&quad, 0, 0);
    roll = rand_angle();
    fx_billboard(&start, 0x47, 0x60606020, 1, 0.9f, 0.4f, roll);
    roll = rand_angle();
    fx_billboard(&start, 0x47, 0x80FFFFFF, 1, 0.25f, 0.4f, roll);
    roll = rand_angle();
    fx_billboard(&end, 0x47, 0x60604020, 0, 0.75f, 0.0f, roll);
    roll = rand_angle();
    fx_billboard(&end, 0x47, 0x80FFFFFF, 0, 0.5f, 0.0f, roll);
}
/* localdecomp:end func_L07_003AB918 */

/* localdecomp:start func_L07_003ABD18 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void arena_trail_enemy_init(void *);
extern void arena_trail_enemy_common(void *);
void arena_trail_enemy_set_state(void *, s32);
extern void arena_trail_enemy_approach(void *, f32);
extern void arena_trail_enemy_trail_hit(struct Moby *);
extern void arena_trail_enemy_record_trails(void *);
extern void arena_trail_enemy_draw_trails(void *);
extern void walker_step_in_place(void *);
extern s32 timer_tick_short(void *);
extern void walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 enemy_group_token_take(u8 *, void *);
extern s32 arena_group_attack_order_next(struct Moby *);
extern s32 arena_group_may_attack(struct Moby *);
extern void arena_group_attack_order_release(struct Moby *);
extern f32 vec_distance_xy(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void draw_callback2_add(void *, void *);

/* Update of the arena's trail-swinging melee enemy. It runs the state machine: walk into the
   arena, wait for the group's attack token, close in, then swing with glowing trails that damage
   the hero, and recover. */
void arena_trail_enemy_update(struct Moby *moby) {
    struct ArenaTrailEnemyVars *pvars;
    f32 anim_frame;

    if (moby->state == 0) arena_trail_enemy_init(moby);
    arena_trail_enemy_common(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(pvars->unk_24E)) arena_trail_enemy_set_state(moby, 3);
        break;
    case 3:
        walker_step_in_place(moby);
        arena_trail_enemy_set_state(moby, 4);
        break;
    case 4:
        walker_step_facing_point(moby, (u8 *)pvars->controller + 0x10);
        if (dist2_xy((u8 *)pvars->controller + 0x10, &moby->position) < 484.0f) {
            pvars->unk_25E = 1;
            arena_trail_enemy_set_state(moby, 6);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, &pvars->reaction) & 2) {
            if (pvars->unk_25E == 0) {
                arena_trail_enemy_set_state(moby, 4);
            } else {
                arena_trail_enemy_set_state(moby, 6);
            }
        }
        break;
    case 6:
        walker_step_in_place(moby);
        if (enemy_group_token_take(pvars->controller, moby)) {
            if (dist2_xy(&moby->position, &pvars->target_info.position) < 121.0f) {
                arena_trail_enemy_set_state(moby, 8);
            } else {
                arena_trail_enemy_set_state(moby, 7);
            }
        } else {
            arena_trail_enemy_set_state(moby, 13);
        }
        break;
    case 7:
        arena_trail_enemy_approach(moby, 5.0f);
        if (enemy_group_token_take(pvars->controller, moby)) {
            if (dist2_xy(&moby->position, &pvars->target_info.position) < 64.0f) {
                arena_trail_enemy_set_state(moby, 8);
            }
        } else {
            arena_trail_enemy_set_state(moby, 6);
        }
        break;
    case 8:
        arena_trail_enemy_approach(moby, 1.5f);
        if (enemy_group_token_take(pvars->controller, moby)) {
            if (121.0f < dist2_xy(&moby->position, &pvars->target_info.position)) {
                pvars->walker_flags &= ~0x10;
                arena_trail_enemy_set_state(moby, 7);
            } else if (timer_tick_short(&pvars->timer)) {
                if (dist2_xy(&moby->position, &pvars->target_info.position) < 6.25f) {
                    pvars->unk_24C = arena_group_attack_order_next(moby);
                    if (arena_group_may_attack(moby)) arena_trail_enemy_set_state(moby, 10);
                }
            }
        } else {
            pvars->walker_flags &= ~0x10;
            arena_group_attack_order_release(moby);
            arena_trail_enemy_set_state(moby, 6);
        }
        break;
    case 9:
        arena_trail_enemy_approach(moby, 1.5f);
        if (enemy_group_token_take(pvars->controller, moby)) {
            f32 dist = vec_distance_xy(&moby->position, &pvars->target_info.position);
            if (11.0f < dist) {
                pvars->walker_flags &= ~0x10;
                arena_group_attack_order_release(moby);
                arena_trail_enemy_set_state(moby, 7);
            } else if (dist < 2.5f) {
                arena_trail_enemy_set_state(moby, 10);
            }
        } else {
            pvars->walker_flags &= ~0x10;
            arena_group_attack_order_release(moby);
            arena_trail_enemy_set_state(moby, 6);
        }
        break;
    case 10:
        anim_frame = moby_anim_frame_number(moby);
        walker_step_in_place(moby);
        if (10.0f < anim_frame) {
            (pvars->timer)++;
            if (!(pvars->timer % 2)) arena_trail_enemy_record_trails(moby);
            draw_callback2_add(arena_trail_enemy_draw_trails, moby);
        }
        if (13.0f < anim_frame && anim_frame < 16.0f) arena_trail_enemy_trail_hit(moby);
        if (moby->anim_flags & 2) {
            arena_group_attack_order_release(moby);
            if (pvars->unk_566 == 0) {
                pvars->timer = 50;
                arena_trail_enemy_set_state(moby, 6);
            } else {
                arena_trail_enemy_set_state(moby, 12);
            }
        }
        break;
    case 11:
        (pvars->timer)++;
        if (!(pvars->timer % 2)) arena_trail_enemy_record_trails(moby);
        draw_callback2_add(arena_trail_enemy_draw_trails, moby);
        walker_step_in_place(moby);
        arena_trail_enemy_trail_hit(moby);
        if (moby->anim_flags & 2) {
            arena_group_attack_order_release(moby);
            if (pvars->unk_566 != 0) {
                if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 10);
                arena_trail_enemy_set_state(moby, 12);
            } else {
                pvars->timer = 50;
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 10);
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 12:
        arena_trail_enemy_approach(moby, 4.0f);
        if (moby->anim_flags & 2) {
            pvars->walker_flags &= ~0x10;
            arena_trail_enemy_set_state(moby, 6);
        }
        break;
    case 13:
        arena_trail_enemy_approach(moby, 8.0f);
        if (enemy_group_token_take(pvars->controller, moby)) arena_trail_enemy_set_state(moby, 6);
        break;
    }
}
/* localdecomp:end func_L07_003ABD18 */
