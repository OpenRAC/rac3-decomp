#include "common.h"
typedef int u128_t_003DA350 __attribute__((mode(TI)));
typedef union {
    u128_t_003DA350 q;
    f32 f[4];
} V_003DA350;

/* localdecomp:start func_L40_003DA2D0 */
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 D_L40_00249650[8];
extern u8 D_L40_00249690[8];

/* orb_trail_rotate_directions: Turns the four shared flare directions at D_L40_00249650 by 4 degrees around their axes (D_L40_00249690) and sets their length to 0.25. */
void func_L40_003DA2D0(void)
{
    u8 *directions = D_L40_00249650;
    u8 *axes = D_L40_00249690;
    s32 i;

    for (i = 3; i >= 0; i--) {
        func_0038D890(directions, directions, axes, 0.0698131695f);
        axes += 0x10;
        func_0038CF68(directions, directions, 0.25f);
        directions += 0x10;
    }
}
/* localdecomp:end func_L40_003DA2D0 */

/* localdecomp:start func_L40_003DA350 */
extern s32 func_L39_005BE900(void *, s32, f32);

/* Tests whether a sphere is in view, given its center (w is set to 1) and radius. Returns 1 when
   visible, else 0. */
s32 func_L40_003DA350(V_003DA350 *centre, f32 radius) {
    V_003DA350 point;
    s32 result;

    point.q = centre->q;
    point.f[3] = 1.0f;
    result = func_L39_005BE900(&point, 0, radius);
    if (~result < 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_003DA350 */

/* localdecomp:start func_L40_003DA390 */
#include "vu0.h"

extern u8 *D_L40_00249640;
__asm__(".extern D_L40_00249640, 4");
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L40_003D9E78(void *, void *);
extern s32 func_L39_005B4398(s32);
extern void func_L40_003D9D28(void *, void *);
extern s32 func_0038CB00(void *);
extern void func_L40_003DB068(u8 *);
extern void func_003CD250(u8 *);
extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern u8 *func_L01_0046CA28(void *, s32, s32, s32);
extern void func_L40_003DA2D0(void);
extern s32 func_L40_003DA350(V_003DA350 *a0, f32 radius);

/* Per-frame update of a trail orb: four particles (pvar +0x30) fly along cubic curves from their
   start points to a spot just behind the target player (pvar +0x4C). They are freed when their
   timers run out. The orb itself ends when its own timer (pvar +0x40) runs out. */
void func_L40_003DA390(u8 *orb) {
    vu0_v4 vB;
    vu0_v4 vA;
    vu0_v4 goal;
    vu0_v4 vC;
    vu0_v4 spark_pos;
    u8 *pvar;
    u8 *target;
    u8 *particle;
    u8 *particle_vars;
    u8 **slot;
    u8 *spark;
    s32 i;
    f32 ratio;
    f32 *src;

    pvar = *(u8 **)(orb + 0x68);
    target = *(u8 **)(pvar + 0x4C);
    if (target == 0) {
        return;
    }
    if (func_L40_003DA350((V_003DA350 *)(target + 0xA0), 48.0f) == 0) {
        return;
    }
    if (D_L40_00249640 == orb) {
        func_L40_003DA2D0();
    }
    if (pvar[0x42] != 0) {
        func_0038CE20(orb + 0x10, target + 0x250, -0.75f);
        vec_add_ab(orb + 0x10, target + 0xA0, orb + 0x10);
        *(f32 *)(orb + 0xFC) = 0.5235988f;
        if (func_L40_003D9E78(orb, target) != 0 && func_L39_005B4398(5) == 0) {
            func_L40_003D9D28(orb, target);
        }
    }
    if (func_0038CB00(pvar + 0x40) != 0) {
        func_L40_003DB068(orb);
        return;
    }
    func_0038CE20(&goal, target + 0x250, -0.75f);
    vec_add_ab(&goal, target + 0xA0, &goal);
    slot = (u8 **)(pvar + 0x30);
    for (i = 3; i >= 0; i--, slot++) {
        particle = *slot;
        if (particle == 0) {
            continue;
        }
        particle_vars = particle + 0x20;
        if (func_0038CB00(particle_vars + 0x1E) != 0) {
            if (pvar[0x42] == 0 && D_L40_00249640 != 0) {
                pvar[0x42] = 1;
            }
            func_003CD250(particle);
            *slot = 0;
            continue;
        }
        ratio = 1.0f - (f32)*(s16 *)(particle_vars + 0x1E) / (f32)*(s16 *)(particle_vars + 0x1C);
        src = (f32 *)(particle + 0x30);
        vA.x = src[0];
        vA.y = src[1];
        vA.z = src[2];
        vA.w = 0.0f;
        vB.x = vA.x - *(f32 *)(particle_vars + 0x4);
        vB.y = vA.y - *(f32 *)(particle_vars + 0x8);
        vB.z = vA.z - *(f32 *)(particle_vars + 0xC);
        vC.x = goal.x - *(f32 *)(particle_vars + 0x4);
        vC.y = goal.y - *(f32 *)(particle_vars + 0x8);
        vC.z = goal.z - *(f32 *)(particle_vars + 0xC);
        *(f32 *)(particle + 0x10) = func_L01_004451D0(vB.x, vA.x, goal.x, vC.x, ratio);
        *(f32 *)(particle + 0x14) = func_L01_004451D0(vB.y, vA.y, goal.y, vC.y, ratio);
        *(f32 *)(particle + 0x18) = func_L01_004451D0(vB.z, vA.z, goal.z, vC.z, ratio);
        spark_pos.x = func_L39_005B4468(0.0f, 0.01f) + *(f32 *)(particle + 0x10);
        spark_pos.y = func_L39_005B4468(0.0f, 0.01f) + *(f32 *)(particle + 0x14);
        spark_pos.z = func_L39_005B4468(0.0f, 0.01f) + *(f32 *)(particle + 0x18);
        spark = func_L01_0046CA28(&spark_pos, 0x11, 0, 0);
        if (spark != 0) {
            *(s32 *)(spark + 4) = 0x7F7F4040;
            *(f32 *)(spark + 0xC) = 10000.0f;
        }
    }
}
/* localdecomp:end func_L40_003DA390 */
