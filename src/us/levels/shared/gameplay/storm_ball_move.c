#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern void vec_copy_unless_flag(void *out, void *pos);
extern void vec_scale_us(f32 *, f32 *, f32);
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 angle_add_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern u8 *hero_moby[];
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
extern f32 vec_length_us(void *);
extern void mat3_from_euler_vu0_us(void *matrix, void *rotation);


/* localdecomp:start func_L01_00309AA0 */
extern u8 *coll_hit_moby_us[];
extern StormCollisionContact coll_hit_point_us_l01[1];
extern struct LightSlots light_slots_us[];
/*
 * A storm ball's update: spins, moves, bounces off what it hits with sparks (returning the moby it
 * hit, if any), keeps its light flickering and dies outside the level's bounds. Moves the ball of
 * the Plasma Storm: turns it to its target and bounces it off walls. Returns the moby that it hit.
 */
u8 *storm_ball_move_us(struct Moby *ball) {
    extern f32 angle_sub_us(f32, f32);
    extern void projectile_curve_update(s32, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void carry_vector_if_platform(void *, void *);
    extern void dir_turn_towards(void *, void *, void *, s32, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_reflect(void *, void *, void *);
    extern f32 vec3_dot_us(void *, void *);
    extern void coil_arc_sparks_us(void *, void *, s32, u32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void storm_bolt_add(struct Moby *, s32);
    vu0_v4 old, normal, component, tangent;
    struct StormVars *v = ball->pvar;
    u8 *hit = 0;
    struct Moby *target;
    struct LightSlots *light;
    f32 jitter;
    ball->rotation.x = angle_add_us(ball->rotation.x, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
    ball->rotation.y = angle_sub_us(ball->rotation.y, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
    *(s32 *)&ball->rotation.w = 0;
    mat3_from_euler_vu0_us(ball->matrix, &ball->rotation);
    old = ball->position;
    projectile_curve_update(v->curve, v, 0);
    vec_add_ab(&ball->position, v, &ball->position);
    if (hero_ground_carry_check()) vec_copy_unless_flag(&ball->position, &ball->position);
    carry_vector_if_platform(v, v);
    if (level_custom_gravity_us == 0 && vec_length_us(v) != 0.0f && vec_length_us(&v->unk_20) != 0.0f) {
        dir_turn_towards(v, v, &v->unk_20, 0, 0.075f);
    }
    if (coll_sphere_push(&ball->position, 0, ball, v->radius)) {
        target = coll_hit_moby_us[0];
        if (target != 0 && target != hero_moby[0] && target->oclass != 0x5CA) {
            if (target->mode_flags & 0x1000) hit = target;
        }
        *(vu0_q *)&ball->position = *(vu0_q *)&coll_hit_point_us_l01[0].position;
        vec_scale_us((f32 *)&normal, (f32 *)&coll_hit_point_us_l01[0].normal, 0.0009765625f);
        vec_set_length_us(&normal, &normal, 1.0f);
        vec_reflect(v, v, &normal);
        { f32 dot = vec3_dot_us(v, &normal);
          vec_scale_us((f32 *)&component, (f32 *)&normal, dot); }
        vec_sub_ba(&tangent, v, &component);
        vec_scale_us((f32 *)v, (f32 *)&component, 0.85f);
        vec_add_ab(v, &tangent, v);
        vec_scale_us(&v->unk_20.x, &v->unk_20.x, 0.95f);
        coil_arc_sparks_us(&coll_hit_point_us_l01[0].other, &normal, 6, 0x72FF);
        coil_arc_sparks_us(&coll_hit_point_us_l01[0].other, &normal, 6, 0xFF0000);
        moby_play_sound_us(1, 0, ball);
    }
    if (v->light != -1) {
        light = light_slots_us + v->light;
        *(vu0_v4 *)&light->pos = ball->position;
        light->w = 4.0f;
        light->red = 0.25f;
        light->green = 0.14f;
        light->blue = 1.0f;
        light->x = 0;
        jitter = rand_range_us(-0.1f, 0.1f);
        light->red += jitter;
        light->green += jitter;
        light->blue += jitter;
    }
    if (ball->position.x < 2.0f || ball->position.x > 1021.0f ||
        ball->position.y < 2.0f || ball->position.y > 1021.0f ||
        ball->position.z < 2.0f || ball->position.z > 1021.0f) {
        ball->state = 3;
        ball->position = old;
    }
    if (v->bolt_count < 8) storm_bolt_add(ball, (rand_int_us(8, 20)));
    return hit;
}
/* localdecomp:end func_L01_00309AA0 */
