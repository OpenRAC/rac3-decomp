#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00309D28 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
extern void vec_copy_unless_flag(void *out, void *pos);
extern void func_003886E8(f32 *, f32 *, f32);
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_00389380(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(f32 *, f32 *, f32);
#include "vu0.h"
extern f32 func_00389380(f32, f32);
#include "vu0.h"
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_003886E8(f32 *, f32 *, f32);
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern u8 *hero_moby[];
#include "vu0.h"
typedef int s128_00309B80 __attribute__((mode(TI)));
typedef struct {
    s128_00309B80 velocity;
    u8 pad10[0x10];
    s128_00309B80 start_velocity;
    u8 pad30[4];
    s32 fly_ticks;
    u8 pad38[8];
    s32 level;
    s32 gun_class;
    u8 pad48[4];
    f32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 light;
} StormBallVars;
extern f32 func_00388770(void *);
extern void func_00388BD0(void *matrix, void *rotation);


/* localdecomp:start func_L01_00309AA0 */
/* `storm_ball_move_us`: a storm ball's update: spins, moves, bounces off what it hits with sparks (returning
   the moby it hit, if any), keeps its light flickering and dies outside the level's bounds. */
extern s32 level_custom_gravity_us;
extern u8 *coll_hit_moby_us[];
typedef struct { vu0_v4 other, position, normal; } StormCollisionContact;
extern StormCollisionContact coll_hit_point_us_l01[1];
typedef struct { f32 r, g, b; s32 flags; vu0_v4 position; } StormBallLight;
extern StormBallLight light_slots_us[];
u8 *storm_ball_move_us(u8 *ball) {
    extern f32 func_003893C8(f32, f32);
    extern void projectile_curve_update(s32, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void carry_vector_if_platform(void *, void *);
    extern void dir_turn_towards(void *, void *, void *, s32, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void func_00388830(void *, void *, f32);
    extern void vec_reflect(void *, void *, void *);
    extern f32 func_00388730(void *, void *);
    extern void coil_arc_sparks_us(void *, void *, s32, u32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void storm_bolt_add(u8 *, s32);
    vu0_v4 old, normal, component, tangent;
    StormBallVars *v = *(StormBallVars **)(ball + 0x68);
    u8 *hit = 0, *target;
    StormBallLight *light;
    f32 jitter;
    *(f32 *)(ball + 0xF0) = func_00389380(*(f32 *)(ball + 0xF0), 0.0523598827f);
    *(f32 *)(ball + 0xF4) = func_003893C8(*(f32 *)(ball + 0xF4), 0.0130899707f);
    *(s32 *)(ball + 0xFC) = 0;
    func_00388BD0(ball + 0xC0, ball + 0xF0);
    *(vu0_q *)&old = *(vu0_q *)(ball + 0x10);
    projectile_curve_update(v->x50, v, 0);
    vec_add_ab(ball + 0x10, v, ball + 0x10);
    if (hero_ground_carry_check()) vec_copy_unless_flag(ball + 0x10, ball + 0x10);
    carry_vector_if_platform(v, v);
    if (level_custom_gravity_us == 0 && func_00388770(v) != 0.0f && func_00388770(&v->start_velocity) != 0.0f) {
        dir_turn_towards(v, v, &v->start_velocity, 0, 0.075f);
    }
    if (coll_sphere_push(ball + 0x10, 0, ball, v->x4C)) {
        target = coll_hit_moby_us[0];
        if (target != 0 && target != hero_moby[0] && *(s16 *)(target + 0xAA) != 0x5CA) {
            if (*(u16 *)(target + 0x34) & 0x1000) hit = target;
        }
        *(vu0_q *)(ball + 0x10) = *(vu0_q *)&coll_hit_point_us_l01[0].position;
        func_003886E8((f32 *)&normal, (f32 *)&coll_hit_point_us_l01[0].normal, 0.0009765625f);
        func_00388830((void *)&normal, (void *)&normal, 1.0f);
        vec_reflect(v, v, &normal);
        { f32 dot = func_00388730(v, &normal);
          func_003886E8((f32 *)&component, (f32 *)&normal, dot); }
        vec_sub_ba(&tangent, v, &component);
        func_003886E8((f32 *)v, (f32 *)&component, 0.85f);
        vec_add_ab(v, &tangent, v);
        func_003886E8((f32 *)&v->start_velocity, (f32 *)&v->start_velocity, 0.95f);
        coil_arc_sparks_us(&coll_hit_point_us_l01[0].other, &normal, 6, 0x72FF);
        coil_arc_sparks_us(&coll_hit_point_us_l01[0].other, &normal, 6, 0xFF0000);
        func_0039FE80(1, 0, ball);
    }
    if (v->light != -1) {
        light = light_slots_us + v->light;
        *(vu0_q *)&light->position = *(vu0_q *)(ball + 0x10);
        light->position.w = 4.0f;
        light->r = 0.25f;
        light->g = 0.14f;
        light->b = 1.0f;
        light->flags = 0;
        jitter = func_0037E250(-0.1f, 0.1f);
        light->r += jitter;
        light->g += jitter;
        light->b += jitter;
    }
    if (*(f32 *)(ball + 0x10) < 2.0f || *(f32 *)(ball + 0x10) > 1021.0f ||
        *(f32 *)(ball + 0x14) < 2.0f || *(f32 *)(ball + 0x14) > 1021.0f ||
        *(f32 *)(ball + 0x18) < 2.0f || *(f32 *)(ball + 0x18) > 1021.0f) {
        ball[0x20] = 3;
        *(vu0_q *)(ball + 0x10) = *(vu0_q *)&old;
    }
    if (v->x58 < 8) storm_bolt_add(ball, (func_0037E208(8, 20)));
    return hit;
}
/* localdecomp:end func_L01_00309AA0 */
