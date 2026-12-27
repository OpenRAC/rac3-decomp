#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/aquatos_sewers_records.h"

/*
 * NTSC-U version of `water_current_update`. Constants changed from PAL to NTSC-U: 0.0028 ->
 * 0.00194444; 0.982 -> 0.985; 2 -> 3; 0.03 -> 0.025; 29 -> 35.
 */
/* localdecomp:start func_L28_003328F8 */
#include "vu0.h"

typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} WaterCurrentPath;

typedef struct {
    vu0_v4 vel;
    u8 pad10[0x20 - 0x10];
    s32 path;
    f32 max_speed;
    f32 range;
    s16 pull_to_path;
    s16 lengths_ready;
} WaterCurrentVars;

extern struct Hero hero_us;
extern WaterCurrentPath *D_L28_0021C940_003328F8[];
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 spline_nearest(void *, void *, void *, void *, void *, s32, f32, f32, f32);
extern s32 spline_advance(void *, void *, void *, void *, s32, f32);

/* Water current along a spline: while the hero is within range and swimming, adds velocity
   towards a point 2 units further along the path and carries him with it, optionally pulling him
   towards the path. Of several currents only the nearest acts. */
void water_current_update_us(struct WaterCurrentRecord *p) {
    vu0_v4 at;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 t;
    s32 seg;
    WaterCurrentVars *st;
    WaterCurrentPath *path;
    s32 i;
    s32 r;
    f32 d;
    f32 m;
    struct Hero *h1;
    struct Hero *h2;
    struct Hero *h3;

    st = p->pvar;
    if (st == 0 || st->path == -1) {
        return;
    }
    path = D_L28_0021C940_003328F8[st->path];
    if (st->lengths_ready == 0) {
        st->lengths_ready = 1;
        for (i = 0; i < path->n - 1; i++) {
            path->pts[i].w = vec_distance_us(&path->pts[i], &path->pts[i + 1]);
        }
        path->pts[i].w = vec_distance_us(&path->pts[i], &path->pts[0]);
        p->update_dist = 0xFF;
    }
    h1 = (&hero_us);
    if (h1->state_type == 0x11 || h1->state_type == 0x12 ||
        h1->prev_state_type == 0x11 || h1->prev_state_type == 0x12 ||
        h1->state == 0x12 || h1->prev_state == 0x12) {
        spline_nearest(path, &hero_us.pos, &at, &t, &seg, 0, 999.0f, 5.0f, 0.0f);
        r = spline_advance(path, &v10, &t, &seg, 0, 2.0f);
        d = vec_distance_xy_us(&hero_us.pos, &at);
        if (st->range < d) {
            return;
        }
        h2 = (&hero_us);
        if (h2->state_type == 0x11 || h2->state_type == 0x12) {
            if (h2->unk_2864 < d) {
                return;
            }
            h2->unk_2864 = d;
            if (r == 0) {
                {
                    vu0_q qa, qb, qr;
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(at));
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v10));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(v20) : "j"(qr));
                }
                vec_set_length_us(&v20, &v20, 0.00194444449f);
                {
                    vu0_q qa, qb, qr;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(st->vel));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v20));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(st->vel) : "j"(qr));
                }
                st->vel.z = 0.0f;
                if (st->max_speed < vec_length_us(st)) {
                    vec_set_length_us(st, st, st->max_speed);
                }
                *(vu0_q *)&h2->carry_accum = *(vu0_q *)st;
                if (st->pull_to_path != 0) {
                    {
                        vu0_q qa, qb, qr;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(at));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&hero_us.pos));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(v30) : "j"(qr));
                    }
                    v30.z = 0.0f;
                    m = st->max_speed * 0.4f;
                    if (m < vec_length_us(&v30)) {
                        vec_set_length_us(&v30, &v30, m);
                    }
                    {
                        vu0_q qa, qb, qr;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(h2->carry_accum));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v30));
                        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(h2->carry_accum) : "j"(qr));
                    }
                }
            } else {
                vec_set_length_us(st, st, vec_length_us(st) * 0.985000014f);
                *(vu0_q *)&h2->carry_accum = *(vu0_q *)st;
            }
            h3 = (&hero_us);
            if (h3->state_type == 0x12 && h3->prev_state == 0x12 &&
                h3->state_timer < 3) {
                if (0.0250000022f < h3->speed) {
                    h3->speed = 0.0250000022f;
                }
                qzero(&h3->momentum);
            }
        } else if ((h2->prev_state_type == 0x12 || h2->prev_state_type2 == 0x12) &&
                   (h2->state_type == 4 || h2->state_type == 5)) {
            vec_set_length_us(st, st, vec_length_us(st) * 0.985000014f);
            *(vu0_q *)&h2->carry_accum = *(vu0_q *)st;
            if (h2->jump_lockout_timer < 0x23) {
                h2->jump_lockout_timer = 0x23;
            }
        }
    }
}
/* localdecomp:end func_L28_003328F8 */
