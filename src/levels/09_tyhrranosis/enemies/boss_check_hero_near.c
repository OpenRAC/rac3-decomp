#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BD8A8 */
extern u8 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern f32 vec_distance_xy(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern void boss_plan_route(u8 *, s32, s32, s32, s32);

/* Checks whether the hero is within 16 units and in a lane about 5 units either side of the
   boss. If he is ahead, switches to state 0x15; if he is behind, runs the mirrored side tests
   and replans the route. */
void boss_check_hero_near(u8 *boss, s32 path_ids, s32 path_count, s32 links) {
    vu0_v4 to_hero;
    vu0_v4 side_a;
    vu0_v4 side_b;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 reverse_axis;
    vu0_q q;

    if (vec_distance_xy(boss + 0x10, hero_position) > 16.0f) {
        return;
    }
    vec_sub_ba(&to_hero, hero_position, boss + 0x10);
    to_hero.z = 0.0f;
    if (vec3_dot(boss + 0xC0, &to_hero) > 0.0f) {
        side_a.x = fast_cos(angle_sub(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.y = fast_sin(angle_sub(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.z = 0.0f;
        side_b.x = fast_cos(angle_add(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.y = fast_sin(angle_add(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.z = 0.0f;
        vec_sub_ab(&d, &to_hero, &side_b);
        if (vec3_dot(boss + 0xD0, &d) > 0.0f) {
            return;
        }
        vec_sub_ba(&e, &to_hero, &side_a);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)(boss + 0xD0)));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q) : "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(reverse_axis) : "j"(q));
        if (vec3_dot(&reverse_axis, &e) > 0.0f) {
            return;
        }
        moby_set_state(boss, 0x15, -1);
        moby_set_phase(boss, 1);
    } else {
        side_a.x = fast_cos(angle_sub(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.y = fast_sin(angle_sub(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.z = 0.0f;
        side_b.x = fast_cos(angle_add(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.y = fast_sin(angle_add(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.z = 0.0f;
        vec_sub_ab(&d, &to_hero, &side_b);
        if (vec3_dot(boss + 0xD0, &d) < 0.0f) {
            return;
        }
        vec_sub_ba(&e, &to_hero, &side_a);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)(boss + 0xD0)));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q) : "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(reverse_axis) : "j"(q));
        if (vec3_dot(&reverse_axis, &e) < 0.0f) {
            return;
        }
        boss_plan_route(boss, path_ids, path_count, links, 0);
    }
}
/* localdecomp:end func_L09_003BD8A8 */
