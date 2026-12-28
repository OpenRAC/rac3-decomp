#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/hero.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003DAB88 */
extern s32 hero_moby[];
extern struct Hero D_001A4BE0_003DAB88;
extern f32 homing_shot_turn_rate_hero_us;
extern f32 homing_shot_turn_rate_us;
extern s32 D_L01_001DF550_003DA0B0;
extern s32 homing_shot_near_life_min_us;
__asm__(".extern D_L01_001DF560, 4");
__asm__(".extern D_L01_001DF564, 4");
__asm__(".extern D_L01_001DF550_003DA0B0, 4");
__asm__(".extern D_L01_001DF54C, 4");
extern void turn_toward_point(u8 *, u8 *, vu0_q *, f32);
typedef struct {
    vu0_v4 direction;
    f32 life;
    s32 ticks;
    u8 *target;
    s32 state;
    f32 speed;
} Vars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} VarsTarget;

/* Steers the homing shot. With no target it pitches up and flies along its nose. With one it
   leads the aim with a gravity-style drop, drops a dead or removed target, and turns toward the
   aim point; the hero and other targets use different turn rates. */
void homing_shot_steer_us(void *object, struct HomingShotVars *data) {
    struct Moby *obj = object;
    Vars *vars = data;
    extern f32 StepAngleTowardTarget(void *, s32, f32, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 vec3_dot_us(void *, void *);
    extern struct DamageRecord *moby_damage_record_us(u8 *);
    extern s32 rand_int_us(s32, s32);
    vu0_v4 gravity, delta, target, copy, half;
    vu0_v4 origin, origin_copy, aim_direction, hero_direction;
    struct DamageRecord *state;
    f32 rate;
    u8 *tracked = vars->target;

    if (tracked == 0) {
        rate = hero_moby[0] ? homing_shot_turn_rate_us : homing_shot_turn_rate_hero_us;
        StepAngleTowardTarget(&obj->rotation.y, 0, -DEG_TO_RAD(90.0f), rate * 0.5f);
        mat3_from_euler_vu0_us(&obj->matrix[0], &obj->rotation);
        vec_scale_us(vars, &obj->matrix[0], vars->speed);
        return;
    }
    if (tracked == (u8 *)D_001A4BE0_003DAB88.body_moby) {
        if (D_001A4BE0_003DAB88.health <= 0) {
            vars->target = 0;
            return;
        }
        qzero(&gravity);
        gravity.z = -0.10000001f;
        {
            f32 distance = vec_distance_us(&D_001A4BE0_003DAB88.body_center, &obj->position);
            vec_scale_us(&delta, &gravity, distance / vars->speed);
        }
        vec_add_ba(&target, &D_001A4BE0_003DAB88.body_center, &delta);
        vec_scale_us(&half, D_001A4BE0_003DAB88.body_moby->matrix, 0.5f);
        {
            vu0_q aim, half_velocity, position;

            __asm__("lqc2 %0, %1" : "=j"(aim) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(half_velocity) : "m"(half));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(half_velocity) : "j"(aim));
            __asm__("lqc2 %0, %1" : "=j"(position) : "m"(obj->position));
            __asm__("sqc2 %2, %0\n\tsqc2 %3, %1"
                : "=m"(origin), "=m"(target)
                : "j"(position), "j"(half_velocity));
        }
        /* Compare headings from the projectile to the predicted and current hero positions. */
        vec_copy(&hero_direction, &D_001A4BE0_003DAB88.body_center);
        __asm__(
            "lqc2 $vf1, %3\n\t"
            "lqc2 $vf2, %4\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf2, %2\n\t"
            "vsub.xyz $vf2, $vf1, $vf2\n\t"
            "sqc2 $vf2, %1"
            : "=m"(origin_copy), "=m"(aim_direction)
            : "m"(origin), "m"(target), "m"(obj->position)
            : "vf1", "vf2");
        __asm__(
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %4\n\t"
            "vsub.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0\n\t"
            "lqc2 $vf1, %5\n\t"
            "sqc2 $vf1, %1\n\t"
            "lqc2 $vf2, %0\n\t"
            "sqc2 $vf2, %2"
            : "=m"(hero_direction), "=m"(delta), "=m"(gravity)
            : "m"(hero_direction), "m"(origin_copy), "m"(aim_direction)
            : "vf1", "vf2");
        if (vec3_dot_us(&delta, &gravity) < 0.3f) {
            target = D_001A4BE0_003DAB88.body_center;
        }
    } else {
        state = moby_damage_record_us(tracked);
        if (state && *(f32 *)state <= 0.0f) {
            vars->target = 0;
            return;
        }
        if (vars->target == 0 || vars->target[0x20] == 0xFE || vars->target[0x20] == 0xFD) {
            vars->target = 0;
            return;
        }
        *(vu0_q *)&target = ((VarsTarget *)vars->target)->unk_10;
        if (state) {
            target.z += state->aim_height;
        }
        qzero(&gravity);
        gravity.z = -0.10000001f;
        {
            f32 distance = vec_distance_us(&target, &obj->position);
            vec_scale_us(&delta, &gravity, distance / vars->speed);
        }
        vec_add_ab(&target, &target, &delta);
    }
    vec_sub_ab(&delta, &target, &obj->position);
    if (((struct BallTouchedMoby *)vars->target)->position.z - 10.0f < obj->position.z) {
        if (vars->ticks > D_L01_001DF550_003DA0B0) {
            vars->ticks = rand_int_us(homing_shot_near_life_min_us, D_L01_001DF550_003DA0B0);
        }
    } else if (target.z < obj->position.z) {
        vars->target = 0;
    }
    copy = target;
    if (vars->target == (u8 *)D_001A4BE0_003DAB88.body_moby) {
        rate = homing_shot_turn_rate_hero_us;
    } else {
        rate = homing_shot_turn_rate_us;
    }
    turn_toward_point(obj, (u8 *)vars, (vu0_q *)&copy, rate);
}
/* localdecomp:end func_L01_003DAB88 */
