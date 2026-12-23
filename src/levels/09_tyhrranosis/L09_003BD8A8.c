#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BD8A8 */
extern u8 D_001A4C60[];
__asm__(".extern D_001A4C60, 16");
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);
extern void func_L09_003BC450(u8 *, s32, s32, s32, s32);

/* Checks whether the hero is within 16 units and in a lane about 5 units either side of the
   boss. If he is ahead, switches to state 0x15; if he is behind, runs the mirrored side tests
   and replans the route. */
void func_L09_003BD8A8(u8 *boss, s32 path_ids, s32 path_count, s32 links) {
    vu0_v4 to_hero;
    vu0_v4 side_a;
    vu0_v4 side_b;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 reverse_axis;
    vu0_q q;

    if (func_0038CF38(boss + 0x10, D_001A4C60) > 16.0f) {
        return;
    }
    vec_sub_ba(&to_hero, D_001A4C60, boss + 0x10);
    to_hero.z = 0.0f;
    if (func_0038CE68(boss + 0xC0, &to_hero) > 0.0f) {
        side_a.x = func_0038D098(func_0038DB00(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.y = func_0038D0B0(func_0038DB00(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.z = 0.0f;
        side_b.x = func_0038D098(func_0038DAB8(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.y = func_0038D0B0(func_0038DAB8(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.z = 0.0f;
        vec_sub_ab(&d, &to_hero, &side_b);
        if (func_0038CE68(boss + 0xD0, &d) > 0.0f) {
            return;
        }
        vec_sub_ba(&e, &to_hero, &side_a);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)(boss + 0xD0)));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q) : "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(reverse_axis) : "j"(q));
        if (func_0038CE68(&reverse_axis, &e) > 0.0f) {
            return;
        }
        func_L01_004450F0(boss, 0x15, -1);
        func_L01_00445188(boss, 1);
    } else {
        side_a.x = func_0038D098(func_0038DB00(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.y = func_0038D0B0(func_0038DB00(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_a.z = 0.0f;
        side_b.x = func_0038D098(func_0038DAB8(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.y = func_0038D0B0(func_0038DAB8(*(f32 *)(boss + 0xF8), 1.5707964f)) * 5.0f;
        side_b.z = 0.0f;
        vec_sub_ab(&d, &to_hero, &side_b);
        if (func_0038CE68(boss + 0xD0, &d) < 0.0f) {
            return;
        }
        vec_sub_ba(&e, &to_hero, &side_a);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)(boss + 0xD0)));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q) : "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(reverse_axis) : "j"(q));
        if (func_0038CE68(&reverse_axis, &e) < 0.0f) {
            return;
        }
        func_L09_003BC450(boss, path_ids, path_count, links, 0);
    }
}
/* localdecomp:end func_L09_003BD8A8 */
