#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/final_boss_records.h"
extern u8 D_L20_001E2E00_003E7F28[];
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L20_003E7F28 */

typedef struct {
    f32 angle;                         /* 0x000 */
    f32 angle2;                         /* 0x004 */
    u8 pad8[0xC - 0x8];
    f32 unk_0C;                         /* 0x00C */
    u8 pad10[0x14 - 0x10];
    u16 timer2;                        /* 0x014 */
    s16 repeat;                        /* 0x016 */
    s16 unk_18;                        /* 0x018 */
    s16 unk_1A;                        /* 0x01A */
    u16 timer22;                        /* 0x01C */
    u16 unk_1E;
    s16 timer;                      /* 0x020 */
    s16 bolt_frames_left;                        /* 0x022 */
    u8 pad24[0x2C - 0x24];
    f32 len;                        /* 0x02C */
    u8 pad30[0xC50 - 0x30];
    vu0_v4 pts[12];            /* 0xC50 */
    f32 ang[12];                    /* 0xD10 */
} GreenOrbUpdatePvars;

extern f32 fast_cos_us(f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 rand_angle_us(void);
extern s32 timer_tick_short_us(void *);
extern void rand_direction_us(void *, f32, f32);
extern struct Particle *particle_spawn_ray_us(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void green_orb_lightning_build_us(struct Moby *);
extern void green_orb_lightning_update(struct Moby *m);
extern void green_orb_lightning_draw(u8 *);
extern void green_orb_glow_draw_us(u8 *obj);
extern void green_orb_warp_draw(u8 *p);
__asm__(".extern D_L20_001E2E00_003E7F28, 16");
extern s32 green_orb_bolt_fade_end_frames_us;
__asm__(".extern D_L20_001DF24C, 4");

/* d.xyz = qa - *b, with qa already in a VU0 register */
static __inline__ void sub_003E9E38(void *d, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}

/* Update of the green energy orb: like the red orb's (`red_orb_update`) but it fires nothing and
   has no lifetime limit of its own. Rebuilds its lightning on a timer, sheds green and white rays
   into its center and registers its draw callbacks. */
void green_orb_update_us(struct Moby *p) {
    GreenOrbUpdatePvars *v = p->pvar;
    vu0_v4 a;
    vu0_v4 d;
    s32 i;
    s32 j;
    s32 k;
    struct Particle *ray;

    v->angle = angle_add_us(v->angle, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    v->angle2 = angle_add_us(v->angle2, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
    switch (p->state) {
    case 0:
        for (i = 0; i < 12; i++) {
            v->ang[i] = rand_range_us(DEG_TO_RAD(50.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
            v->len = 2.0f;
            a.x = fast_cos_us(p->rotation.z);
            a.y = fast_sin_us(p->rotation.z);
            a.z = 0.0f;
            vec_sub_ab(&d, (&D_L20_001E2E00_003E7F28), &p->position);
            vec_set_length_us(&d, &d, 1.0f);
            vec3_cross_us(&v->pts[i], &a, &d);
            vec_set_length_us(&v->pts[i], &v->pts[i], v->len);
            vec_rotate_axis_us(&v->pts[i], &v->pts[i], &d, rand_angle_us());
        }
        green_orb_lightning_build_us(p);
        v->timer = v->timer22;
        p->state = 2;
        v->unk_0C = 2.5f;
        v->unk_18 = 1;
        v->unk_1A = 1;
        break;
    case 2:
        if (timer_tick_short_us(&v->timer) != 0) {
            p->state = 3;
            v->timer = v->timer2;
            green_orb_lightning_build_us(p);
        }
        break;
    case 3:
        if (timer_tick_short_us(&v->timer) != 0) {
            if (v->repeat != 0) {
                p->state = 2;
                v->timer = 5;
            } else {
                v->timer = 5;
            }
        } else if (v->bolt_frames_left == 0) {
            green_orb_lightning_build_us(p);
        }
        break;
    }
    for (j = 0; j < 1; j++) {
        vu0_q qp;

        rand_direction_us(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, &p->position);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(p->position));
        sub_003E9E38(&d, qp, &a);
        vec_set_length_us(&d, &d, 0.012500001f);
        ray = particle_spawn_ray_us(&a, &d, 0xF, 3.0f);
        if (ray != 0) {
            ray->color = 0xFF20FF20;
        }
    }
    for (k = 0; k < 1; k++) {
        vu0_q qp;

        rand_direction_us(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, &p->position);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(p->position));
        sub_003E9E38(&d, qp, &a);
        vec_set_length_us(&d, &d, 0.012500001f);
        ray = particle_spawn_ray_us(&a, &d, 0xF, 1.5f);
        if (ray != 0) {
            ray->color = 0x7FFFFFFF;
        }
    }
    draw_callback_add(green_orb_warp_draw, p);
    draw_callback_add(green_orb_glow_draw_us, p);
    if (v->bolt_frames_left != 0) {
        green_orb_lightning_update(p);
        if (green_orb_bolt_fade_end_frames_us < v->bolt_frames_left) {
            draw_callback_add(green_orb_lightning_draw, p);
        }
    }
}
/* localdecomp:end func_L20_003E7F28 */
