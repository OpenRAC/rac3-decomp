#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 D_L20_001DF1A4_003E5EB8;
#include "vu0.h"
#include "structs/final_boss_records.h"
#include "structs/hero.h"
extern u8 D_L20_001E2E00_003E5EB8[];
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);

/* localdecomp:start func_L20_003E5EB8 */

typedef struct {
    f32 angle;                     /* 0x000 */
    f32 angle2;                     /* 0x004 */
    u8 pad8[0xC - 0x8];
    f32 unk_0C;                     /* 0x00C */
    u8 pad10[0x14 - 0x10];
    s16 timer2;                    /* 0x014 */
    s16 repeat;                    /* 0x016 */
    s16 unk_18;                    /* 0x018 */
    s16 unk_1A;                    /* 0x01A */
    u16 timer22; u16 pad1E;                    /* 0x01C */
    s16 timer;                  /* 0x020 */
    s16 bolt_frames_left;                    /* 0x022 */
    u8 pad24[0x2C - 0x24];
    f32 beam_length;                    /* 0x02C */
    u8 pad30[0xC50 - 0x30];
    vu0_v4 q[12];          /* 0xC50 */
    f32 r[12];                  /* 0xD10 */
} RedOrbPvars;


extern void moby_remove_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 fast_cos_us(f32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern u8 *func_L20_003E9448_003E5EB8(void *, void *, f32 *, f32, s32);
extern void red_orb_lightning_build_us(void *);
extern s32 timer_tick_short_us(void *);
extern f32 rand_angle_us(void);
extern void rand_direction_us(void *, f32, f32);
extern struct Particle *particle_spawn_ray_us(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void red_orb_lightning_update(struct Moby *m);
extern void red_orb_lightning_draw(void);
extern void red_orb_warp_draw(u8 *p);
extern void red_orb_glow_draw_us(u8 *a0);
extern s32 D_L20_001DFD40_003E5EB8;
extern struct Hero D_001A4BE0_003E5EB8;
__asm__(".extern D_L20_001E2E00_003E5EB8, 16");
__asm__(".extern D_L20_001DF1A4_003E5EB8, 4");

/* Update of the red energy orb, removed after 151 updates. Every eighth frame it fires a drop
   missile (45 damage) roughly toward the hero; it rebuilds its lightning on a timer, sheds red
   and white rays that fall into its center, and registers its draw callbacks. */
void red_orb_update_us(struct Moby *p) {
    RedOrbPvars *v = p->pvar;
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 a;
    struct Particle *e;
    s32 i;
    s32 j;
    s32 k;

    p->state_time += 1;
    if (p->state_time >= 0x97) {
        moby_remove_us(p);
        return;
    }
    if ((D_L20_001DFD40_003E5EB8 & 7) == (((s32)p >> 8) & 7)) {
        pos = *(vu0_v4 *)&p->position;
        a.x = fast_cos_us(angle_add_us(fast_atan2_us(D_001A4BE0_003E5EB8.pos.x - p->position.x,
                                                        D_001A4BE0_003E5EB8.pos.y - p->position.y),
                                          rand_range_signed_us(5.0f, 25.0f) * DEG_TO_RAD(1.0f)));
        a.y = fast_sin_us(angle_add_us(fast_atan2_us(D_001A4BE0_003E5EB8.pos.x - p->position.x,
                                                        D_001A4BE0_003E5EB8.pos.y - p->position.y),
                                          rand_range_signed_us(5.0f, 25.0f) * DEG_TO_RAD(1.0f)));
        a.z = 0.0f;
        vec_set_length_us(&dir, &a, rand_range_us(10.0f, 15.0f) * NTSC_FRAME_TIME);
        class_sound_play(0x14, 0, p, 0x1AFD);
        func_L20_003E9448_003E5EB8(p, &pos, &dir.x, 45.0f, 0);
    }
    v->angle = angle_add_us(v->angle, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    v->angle2 = angle_add_us(v->angle2, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
    switch (p->state) {
    case 0:
        for (i = 0; i < 12; i++) {
            v->r[i] = rand_range_us(DEG_TO_RAD(50.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
            v->beam_length = 2.0f;
            pos.x = fast_cos_us(p->rotation.z);
            pos.y = fast_sin_us(p->rotation.z);
            pos.z = 0.0f;
            vec_sub_ba(&dir, (&D_L20_001E2E00_003E5EB8), &p->position);
            vec_set_length_us(&dir, &dir, 1.0f);
            vec3_cross_us(&v->q[i], &pos, &dir);
            vec_set_length_us(&v->q[i], &v->q[i], v->beam_length);
            vec_rotate_axis_us(&v->q[i], &v->q[i], &dir, rand_angle_us());
        }
        red_orb_lightning_build_us(p);
        v->timer = v->timer22;
        p->state = 2;
        v->unk_0C = 2.5f;
        v->unk_18 = 1;
        v->unk_1A = 1;
        break;
    case 2:
        if (timer_tick_short_us(&v->timer)) {
            p->state = 3;
            v->timer = v->timer2;
            red_orb_lightning_build_us(p);
        }
        break;
    case 3:
        if (timer_tick_short_us(&v->timer)) {
            if (v->repeat != 0) {
                p->state = 2;
                v->timer = 5;
            } else {
                v->timer = 5;
            }
        } else if (v->bolt_frames_left == 0) {
            red_orb_lightning_build_us(p);
        }
        break;
    }
    for (j = 0; j < 1; j++) {
        vu0_q qx, qy, qd;

        rand_direction_us(&pos, 0.025f, 0.15f);
        __asm__("lqc2 %0, %1" : "=j"(qx) : "m"(p->position));
        vec_add_ba(&pos, &pos, &p->position);
        __asm__("lqc2 %0, %1" : "=j"(qy) : "m"(pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qx), "j"(qy));
        __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qd));
        vec_set_length_us(&dir, &dir, 0.0125000011f);
        e = particle_spawn_ray_us(&pos, &dir, 0xF, 3.0f);
        if (e != 0) {
            e->color = 0xFF2020FF;
        }
    }
    for (k = 0; k < 1; k++) {
        vu0_q qx, qy, qd;

        rand_direction_us(&pos, 0.025f, 0.15f);
        __asm__("lqc2 %0, %1" : "=j"(qx) : "m"(p->position));
        vec_add_ba(&pos, &pos, &p->position);
        __asm__("lqc2 %0, %1" : "=j"(qy) : "m"(pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qx), "j"(qy));
        __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qd));
        vec_set_length_us(&dir, &dir, 0.0125000011f);
        e = particle_spawn_ray_us(&pos, &dir, 0xF, 1.5f);
        if (e != 0) {
            e->color = 0x7FFFFFFF;
        }
    }
    draw_callback_add(red_orb_warp_draw, p);
    draw_callback_add(red_orb_glow_draw_us, p);
    if (v->bolt_frames_left != 0) {
        red_orb_lightning_update(p);
        if (D_L20_001DF1A4_003E5EB8 < v->bolt_frames_left) {
            draw_callback_add(red_orb_lightning_draw, p);
        }
    }
}
/* localdecomp:end func_L20_003E5EB8 */
