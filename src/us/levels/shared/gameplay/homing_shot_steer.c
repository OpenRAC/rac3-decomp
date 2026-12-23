#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003DAB88 */
/* NTSC-U counterpart of func_L01_003DC780. The 60 Hz gravity term is smaller. */
extern s32 hero_moby[];
typedef struct {
    u8 pad[0xD0];
    vu0_v4 aim_point;
    u8 padE0[0x25C0 - 0xE0];
    u8 *moby;
    u8 pad25C4[0x2850 - 0x25C4];
    s32 health;
} Hero_003DAB88;
extern Hero_003DAB88 D_001A4BE0_003DAB88;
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
} Vars_003DAB88;
void homing_shot_steer(void *object, void *data) {
    u8 *obj = object;
    Vars_003DAB88 *vars = data;
    extern f32 StepAngleTowardTarget(void *, s32, f32, f32);
    extern void func_00388BD0(void *, void *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00388730(void *, void *);
    extern s32 func_0037E0B8(u8 *);
    extern s32 func_0037E208(s32, s32);
    vu0_v4 gravity, delta, target, copy, half;
    vu0_v4 origin, origin_copy, aim_direction, hero_direction;
    u8 *state;
    f32 rate;
    u8 *tracked = vars->target;

    if (tracked == 0) {
        rate = hero_moby[0] ? homing_shot_turn_rate_us : homing_shot_turn_rate_hero_us;
        StepAngleTowardTarget(obj + 0xF4, 0, -1.5707964f, rate * 0.5f);
        func_00388BD0(obj + 0xC0, obj + 0xF0);
        func_003886E8(vars, obj + 0xC0, vars->speed);
        return;
    }
    if (tracked == D_001A4BE0_003DAB88.moby) {
        if (D_001A4BE0_003DAB88.health <= 0) {
            vars->target = 0;
            return;
        }
        qzero(&gravity);
        gravity.z = -0.10000001f;
        {
            f32 distance = func_003887C8(&D_001A4BE0_003DAB88.aim_point, obj + 0x10);
            func_003886E8(&delta, &gravity, distance / vars->speed);
        }
        vec_add_ba(&target, &D_001A4BE0_003DAB88.aim_point, &delta);
        func_003886E8(&half, D_001A4BE0_003DAB88.moby + 0xC0, 0.5f);
        {
            vu0_q aim, half_velocity, position;

            __asm__("lqc2 %0, %1" : "=j"(aim) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(half_velocity) : "m"(half));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(half_velocity) : "j"(aim));
            __asm__("lqc2 %0, %1" : "=j"(position) : "m"(*(vu0_v4 *)(obj + 0x10)));
            __asm__("sqc2 %2, %0\n\tsqc2 %3, %1"
                : "=m"(origin), "=m"(target)
                : "j"(position), "j"(half_velocity));
        }
        /* Compare headings from the projectile to the predicted and current hero positions. */
        vec_copy(&hero_direction, &D_001A4BE0_003DAB88.aim_point);
        __asm__(
            "lqc2 $vf1, %3\n\t"
            "lqc2 $vf2, %4\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf2, %2\n\t"
            "vsub.xyz $vf2, $vf1, $vf2\n\t"
            "sqc2 $vf2, %1"
            : "=m"(origin_copy), "=m"(aim_direction)
            : "m"(origin), "m"(target), "m"(*(vu0_v4 *)(obj + 0x10))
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
        if (func_00388730(&delta, &gravity) < 0.3f) {
            *(vu0_q *)&target = *(vu0_q *)&D_001A4BE0_003DAB88.aim_point;
        }
    } else {
        state = (u8 *)func_0037E0B8(tracked);
        if (state && *(f32 *)state <= 0.0f) {
            vars->target = 0;
            return;
        }
        if (vars->target == 0 || vars->target[0x20] == 0xFE || vars->target[0x20] == 0xFD) {
            vars->target = 0;
            return;
        }
        *(vu0_q *)&target = *(vu0_q *)(vars->target + 0x10);
        if (state) {
            target.z += *(f32 *)(state + 0x10);
        }
        qzero(&gravity);
        gravity.z = -0.10000001f;
        {
            f32 distance = func_003887C8(&target, obj + 0x10);
            func_003886E8(&delta, &gravity, distance / vars->speed);
        }
        vec_add_ab(&target, &target, &delta);
    }
    vec_sub_ab(&delta, &target, obj + 0x10);
    if (*(f32 *)(vars->target + 0x18) - 10.0f < *(f32 *)(obj + 0x18)) {
        if (vars->ticks > D_L01_001DF550_003DA0B0) {
            vars->ticks = func_0037E208(homing_shot_near_life_min_us, D_L01_001DF550_003DA0B0);
        }
    } else if (target.z < *(f32 *)(obj + 0x18)) {
        vars->target = 0;
    }
    *(vu0_q *)&copy = *(vu0_q *)&target;
    if (vars->target == D_001A4BE0_003DAB88.moby) {
        rate = homing_shot_turn_rate_hero_us;
    } else {
        rate = homing_shot_turn_rate_us;
    }
    turn_toward_point(obj, (u8 *)vars, (vu0_q *)&copy, rate);
}
/* localdecomp:end func_L01_003DAB88 */
