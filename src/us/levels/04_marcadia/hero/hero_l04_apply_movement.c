#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L04_004FFC48 (src/levels/04_marcadia/L04_004FFC48.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L04_004FBB28 */
typedef struct HeroMovementView {
    u8 pad0[0x80];
    vu0_v4 v80;
    vu0_v4 v90;
    u8 padA0[0xF0 - 0xA0];
    vu0_v4 vF0;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 v120;
    vu0_v4 v130;
    vu0_v4 v140;
    vu0_v4 v150;
    u8 pad160[0x10];
    f32 f170;
    f32 f174;
    f32 f178;
    f32 f17C;
    f32 f180;
    f32 f184;
    u8 pad188[0x1F0 - 0x188];
    s16 h1F0;
    u8 pad1F2[0x284 - 0x1F2];
    f32 f284;
    u8 pad288[4];
    s32 w28C;
    u8 pad290[0x2A7 - 0x290];
    u8 b2A7;
    u8 pad2A8[0x33C - 0x2A8];
    f32 f33C;
    u8 pad340[0x538 - 0x340];
    s32 w538;
    u8 pad53C[0x9E0 - 0x53C];
    vu0_v4 v9E0;
    u8 pad9F0[0x25C4 - 0x9F0];
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
} HeroMovementView;

extern HeroMovementView hero_us;
extern void hero_platform_carry_us(s32, void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern f32 hero_up_component(void *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern void hero_remove_up_component(void *, void *);
extern void hero_collide_with_rewind(void);
extern void hero_l04_ground_probe_us(void);
extern void hero_ease_to_ground(void);
extern f32 hero_forward_dot(void *);

void hero_l04_apply_movement(void) {
    vu0_v4 old;
    vu0_v4 t1;
    vu0_v4 t2;
    s32 st;

    *(vu0_q *)&old = *(vu0_q *)&hero_us.v80;
    hero_platform_carry_us(hero_us.w538, &hero_us.v100, &hero_us.v90);
    st = hero_us.w25C4;
    if (st == 0x14 || st == 0x5F || st == 0x5C || st == 0xA2 || st == 0x86) {
        if (hero_us.h1F0 == 0) {
            f32 len = hero_frame_length_xy(&hero_us.vF0);
            f32 k = hero_us.f284 - 0.02f;
            if (k < len) {
                hero_frame_set_length_xy(&hero_us.vF0, &hero_us.vF0, k);
            }
        }
        {
            f32 x = hero_up_component(&hero_us.vF0);
            if (x < 0.0f) {
                f32 lim = -hero_us.f33C;
                if (x < lim) {
                    f32 lo = lim - 0.1f;
                    if (x < lo) {
                        x = lo;
                    }
                    if (0.0f < x) {
                        x = 0.0f;
                    }
                    hero_set_up_component(&hero_us.vF0, &hero_us.vF0, x);
                }
            }
        }
        if (hero_us.w25C4 == 0x14) {
            f32 len = func_00388770(&hero_us.vF0);
            f32 k = hero_us.f284 - 0.02f;
            if (k < len) {
                func_003886E8(&hero_us.vF0, &hero_us.vF0, k / len);
            }
        }
    } else if (hero_us.w25CC == 0xD) {
    } else if (hero_us.w25CC == 0xE) {
    } else if (st == 0x44) {
    } else if (hero_us.h1F0 == 0) {
        f32 len = func_00388770(&hero_us.vF0);
        f32 k = hero_us.f284 - 0.02f;
        if (k < len) {
            func_00388830(&hero_us.vF0, &hero_us.vF0, k);
        }
    }
    vec_add_ab(&hero_us.v80, &hero_us.v80, &hero_us.vF0);
    vec_add_ab(&hero_us.v80, &hero_us.v80, &hero_us.v9E0);
    qzero(&hero_us.v9E0);
    hero_us.b2A7 = 0;
    hero_us.w28C = 0;
    if (func_00388770(&hero_us.v100) <= 0.0001f) {
        hero_collide_with_rewind();
        hero_l04_ground_probe_us();
        vec_sub_ab(&hero_us.v110, &hero_us.v80, &old);
        hero_ease_to_ground();
    } else {
        hero_l04_ground_probe_us();
    }
    vec_sub_ba(&hero_us.v120, &hero_us.v80, &old);
    *(vu0_q *)&hero_us.v140 = *(vu0_q *)&hero_us.v120;
    *(vu0_q *)&hero_us.v130 = *(vu0_q *)&hero_us.v120;
    func_00388830(&hero_us.v120, &hero_us.v120, 1.0f);
    {
        f32 d = func_00388730(&hero_us.v120, &hero_us.vF0);
        if (d < 0.0f) {
            d = 0.0f;
        }
        func_00388830(&hero_us.v120, &hero_us.vF0, d);
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero_us.vF0;
    hero_remove_up_component(&t1, &t1);
    hero_remove_up_component(&hero_us.v140, &hero_us.v140);
    func_00388830(&hero_us.v140, &hero_us.v140, 1.0f);
    {
        f32 d = func_00388730(&hero_us.v140, &t1);
        if (d < 0.0f) {
            d = 0.0f;
        }
        func_00388830(&hero_us.v140, &t1, d);
    }
    *(vu0_q *)&t2 = *(vu0_q *)&hero_us.vF0;
    hero_frame_set_length_xy(&t2, &t2, 0.0f);
    hero_frame_set_length_xy(&hero_us.v130, &hero_us.v130, 0.0f);
    func_00388830(&hero_us.v130, &hero_us.v130, 1.0f);
    {
        f32 d = func_00388730(&hero_us.v130, &t2);
        if (d < 0.0f) {
            d = 0.0f;
        }
        func_00388830(&hero_us.v130, &t2, d);
    }
    hero_us.f170 = func_00388770(&hero_us.v120);
    hero_us.f174 = hero_frame_length_xy(&hero_us.v120);
    *(vu0_q *)&t1 = *(vu0_q *)&hero_us.v120;
    hero_us.f178 = hero_forward_dot(&t1);
    hero_us.f180 = hero_up_component(&hero_us.v120);
    if (hero_us.f178 < 0.0f) {
        hero_us.f178 = 0.0f;
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero_us.v80;
    if (0.0001f < func_00388770(&hero_us.v100)) {
        f32 w;
        vec_add_ba(&hero_us.v80, &hero_us.v80, &hero_us.v100);
        w = hero_us.v100.w;
        qzero(&hero_us.v100);
        hero_us.v100.w = w;
        hero_collide_with_rewind();
        hero_l04_ground_probe_us();
        vec_sub_ab(&hero_us.v110, &hero_us.v80, &old);
        hero_ease_to_ground();
    }
    vec_sub_ba(&hero_us.v150, &hero_us.v80, &t1);
    hero_us.f184 = func_00388770(&hero_us.v150);
    hero_us.v150.w = hero_us.v100.w;
    hero_us.v100.w = 0.0f;
    vec_sub_ba(&hero_us.v110, &hero_us.v80, &old);
    hero_us.f17C = 0.0f;
    if (0.004f < hero_us.f174) {
        f32 q = hero_us.v110.z / hero_us.f174;
        hero_us.f17C = q;
        if (0.5f < q) {
            hero_us.f17C = 0.5f;
        } else if (q < -0.5f) {
            hero_us.f17C = -0.5f;
        }
    }
    if (0.866666734f < hero_us.f170) {
        func_003886E8(&hero_us.v110, &hero_us.v110, 0.866666734f / hero_us.f170);
        hero_us.f170 = 0.866666734f;
    }
}
/* localdecomp:end func_L04_004FBB28 */
