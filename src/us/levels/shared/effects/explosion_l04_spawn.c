#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L04_00325460 (src/levels/shared/L04_00325460.c) */
/* localdecomp:start func_L04_00324BA8 */
typedef struct {
    s16 h0, h2, h4, pad6;
    f32 f8, fC, f10, f14;
    s32 w18, w1C, w20, w24, w28, w2C, w30, w34, w38;
    void *p3C;
} P_325460;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30, pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    P_325460 *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 vC0, vD0, vE0;
} M_325460;
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28, w2C;
    u8 pad30[0x380 - 0x30];
    vu0_v4 v380;
    u8 pad390[0x460 - 0x390];
} Player_325460;
extern M_325460 *func_003BCFB0(s32, s32);
extern Player_325460 camera_transform_marcadia_us[];
extern s32 current_view_index_us;
extern void func_00388830(void *, void *, f32);
extern void func_003BFC18(void *, void *, s32);
extern void func_00388758(void *, void *, void *);
extern void moby_carry_delta(void *, void *, void *, void *);
extern s32 func_003894E8(void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388990(f32);
extern void explosion_emit_particles(void *, void *, void *, f32);
M_325460 *explosion_l04_spawn(vu0_v4 *pos, s32 flag, s32 w20, s32 w24, s32 w28, s32 w2C, s32 w30, s32 w18,
                            s32 w34, s32 w1C, s32 w38, void *parent, f32 scale, f32 extra) {
    vu0_v4 dir, basis, shift, box, aim;
    M_325460 *m = func_003BCFB0(0x13A0, 0x80);
    if (m) {
        P_325460 *p;
        m->b30 = 0xFF;
        m->h32 = 0x1FF;
        m->b20 = 0;
        p = m->vars;
        *(vu0_q *)&m->pos = *(vu0_q *)pos;
        m->pos.w = 1.0f;
        vec_sub_ba(&dir, &camera_transform_marcadia_us[current_view_index_us].pos, &m->pos);
        func_00388830(&dir, &dir, 1.0f);
        func_003BFC18(&m->pos, &basis, 1);
        m->vC0 = dir;
        func_00388758(&m->vD0, &m->vC0, &basis);
        func_00388830(&m->vD0, &m->vD0, 1.0f);
        func_00388758(&m->vE0, &m->vD0, &m->vC0);
        m->vC0.w = m->vD0.w = m->vE0.w = 0.0f;
        p->f14 = scale;
        p->h0 = 60;
        p->w20 = w20;
        p->w24 = w24;
        p->w28 = w28;
        p->w2C = w2C;
        p->w30 = w30;
        p->w34 = w34;
        p->h2 = 60;
        p->f8 = scale + scale;
        p->fC = scale * 4.0f;
        p->w1C = w1C;
        p->w38 = w38;
        p->w18 = w18;
        p->p3C = parent;
        qzero(&shift);
        if (parent) moby_carry_delta(m, parent, &m->pos, &shift);
        box = m->pos;
        box.w = scale * 3.0f;
        if (func_003894E8(&box, 511.0f) == 1) {
            p->h4 = 10;
            p->f10 = 0.1f;
            if (flag && vec_distance_squared(pos, &camera_transform_marcadia_us[current_view_index_us].pos) < 2304.0f) {
                camera_transform_marcadia_us[0].w28 = 40;
                camera_transform_marcadia_us[0].f20 = 0.075f;
                camera_transform_marcadia_us[0].w2C = 0;
            }
            if (p->w18) {
                f32 a;
                vec_sub_ab(&aim, &m->pos, &camera_transform_marcadia_us[current_view_index_us].pos);
                func_00388830(&aim, &aim, 1.0f);
                a = func_00388990(func_00388730(&aim, &camera_transform_marcadia_us[current_view_index_us].v380));
                if (1.5707963705062866f - a < 0.45378559827804565f) p->w18 = 1;
                else p->w18 = 0;
            }
        } else {
            p->h4 = 0;
            p->w18 = 0;
        }
        explosion_emit_particles(m, &basis, &shift, extra);
    }
    return m;
}
/* localdecomp:end func_L04_00324BA8 */
