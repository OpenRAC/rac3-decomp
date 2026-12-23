#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_004C6068 */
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

extern HeroMovementView hero;
extern void hero_platform_carry(s32, void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern f32 hero_up_component(void *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void hero_remove_up_component(void *, void *);
extern void hero_collide_with_rewind(void);
extern void hero_ground_probe(void);
extern void hero_ease_to_ground(void);
extern f32 hero_forward_dot(void *);

/* Moves the hero for this frame: adds velocity, platform carry and external push, probes the
   ground, then records how far he actually moved and the speeds derived from it. */
void hero_l02_apply_movement(void) {
    vu0_v4 start_pos;
    vu0_v4 t1;
    vu0_v4 t2;
    s32 move_state;

    *(vu0_q *)&start_pos = *(vu0_q *)&hero.v80;
    hero_platform_carry(hero.w538, &hero.v100, &hero.v90);
    move_state = hero.w25C4;
    if (move_state == 0x14 || move_state == 0x5F || move_state == 0x5C || move_state == 0xA2 || move_state == 0x86) {
        if (hero.h1F0 == 0) {
            f32 len = hero_frame_length_xy(&hero.vF0);
            f32 k = hero.f284 - 0.02f;
            if (k < len) {
                hero_frame_set_length_xy(&hero.vF0, &hero.vF0, k);
            }
        }
        {
            f32 x = hero_up_component(&hero.vF0);
            if (x < 0.0f) {
                f32 lim = -hero.f33C;
                if (x < lim) {
                    f32 lo = lim - 0.1f;
                    if (x < lo) {
                        x = lo;
                    }
                    if (0.0f < x) {
                        x = 0.0f;
                    }
                    hero_set_up_component(&hero.vF0, &hero.vF0, x);
                }
            }
        }
        if (hero.w25C4 == 0x14) {
            f32 len = vec_length(&hero.vF0);
            f32 k = hero.f284 - 0.02f;
            if (k < len) {
                vec_scale(&hero.vF0, &hero.vF0, k / len);
            }
        }
    } else if (hero.w25CC == 0xD) {
    } else if (hero.w25CC == 0xE) {
    } else if (hero.h1F0 == 0) {
        f32 len = vec_length(&hero.vF0);
        f32 k = hero.f284 - 0.02f;
        if (k < len) {
            vec_set_length(&hero.vF0, &hero.vF0, k);
        }
    }
    vec_add_ab(&hero.v80, &hero.v80, &hero.vF0);
    vec_add_ab(&hero.v80, &hero.v80, &hero.v9E0);
    qzero(&hero.v9E0);
    hero.b2A7 = 0;
    hero.w28C = 0;
    if (vec_length(&hero.v100) <= 0.0001f) {
        hero_collide_with_rewind();
        hero_ground_probe();
        vec_sub_ab(&hero.v110, &hero.v80, &start_pos);
        hero_ease_to_ground();
    } else {
        hero_ground_probe();
    }
    vec_sub_ba(&hero.v120, &hero.v80, &start_pos);
    *(vu0_q *)&hero.v140 = *(vu0_q *)&hero.v120;
    *(vu0_q *)&hero.v130 = *(vu0_q *)&hero.v120;
    vec_set_length(&hero.v120, &hero.v120, 1.0f);
    {
        f32 d = vec3_dot(&hero.v120, &hero.vF0);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.v120, &hero.vF0, d);
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero.vF0;
    hero_remove_up_component(&t1, &t1);
    hero_remove_up_component(&hero.v140, &hero.v140);
    vec_set_length(&hero.v140, &hero.v140, 1.0f);
    {
        f32 d = vec3_dot(&hero.v140, &t1);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.v140, &t1, d);
    }
    *(vu0_q *)&t2 = *(vu0_q *)&hero.vF0;
    hero_frame_set_length_xy(&t2, &t2, 0.0f);
    hero_frame_set_length_xy(&hero.v130, &hero.v130, 0.0f);
    vec_set_length(&hero.v130, &hero.v130, 1.0f);
    {
        f32 d = vec3_dot(&hero.v130, &t2);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.v130, &t2, d);
    }
    hero.f170 = vec_length(&hero.v120);
    hero.f174 = hero_frame_length_xy(&hero.v120);
    *(vu0_q *)&t1 = *(vu0_q *)&hero.v120;
    hero.f178 = hero_forward_dot(&t1);
    hero.f180 = hero_up_component(&hero.v120);
    if (hero.f178 < 0.0f) {
        hero.f178 = 0.0f;
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero.v80;
    if (0.0001f < vec_length(&hero.v100)) {
        f32 w;
        vec_add_ba(&hero.v80, &hero.v80, &hero.v100);
        w = hero.v100.w;
        qzero(&hero.v100);
        hero.v100.w = w;
        hero_collide_with_rewind();
        hero_ground_probe();
        vec_sub_ab(&hero.v110, &hero.v80, &start_pos);
        hero_ease_to_ground();
    }
    vec_sub_ba(&hero.v150, &hero.v80, &t1);
    hero.f184 = vec_length(&hero.v150);
    hero.v150.w = hero.v100.w;
    hero.v100.w = 0.0f;
    vec_sub_ba(&hero.v110, &hero.v80, &start_pos);
    hero.f17C = 0.0f;
    if (0.004f < hero.f174) {
        f32 q = hero.v110.z / hero.f174;
        hero.f17C = q;
        if (0.5f < q) {
            hero.f17C = 0.5f;
        } else if (q < -0.5f) {
            hero.f17C = -0.5f;
        }
    }
    if (1.0400001f < hero.f170) {
        vec_scale(&hero.v110, &hero.v110, 1.0400001f / hero.f170);
        hero.f170 = 1.0400001f;
    }
}
/* localdecomp:end func_L02_004C6068 */
