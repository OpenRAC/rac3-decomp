#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L39_005C94D0 (src/levels/shared/L39_005C94D0.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_005C7158 */
typedef struct {
    f32 x0, x4, x8, xC;
    f32 f10, f14, f18, f1C;
} S_005C94D0_v;
typedef struct {
    u8 p0[4];
    s32 f4;
    u8 b8;
    u8 p9;
    u8 pA[2];
    f32 fC;
    f32 pos[4] __attribute__((aligned(16)));
    S_005C94D0_v v;
} StickOnHitParticle;
extern vu0_q coll_hit_point_mp_us;
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");

void particle_update_stick_on_hit_mp_us(StickOnHitParticle *o) {
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void gravity_up_at_mp(void *, void *, s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(void *);
    extern s32 colour_from_floats(f32, f32, f32, f32);
    S_005C94D0_v *v;
    f32 *p;
    f32 a, b, c;
    s32 neg;
    f32 newpos[4] __attribute__((aligned(16)));
    f32 tmp[4] __attribute__((aligned(16)));

    if (o != 0) {
        v = &o->v;
        a = v->f10;
        b = v->f14;
        c = v->f18;
        neg = 0;
        if (a < 0.0f || b < 0.0f || c < 0.0f) {
            a = -a;
            neg = 1;
            b = -b;
            c = -c;
        }
        o->pos[2] = o->pos[2] - v->xC;
        v->f1C = v->f1C + 0.0f;
        o->fC = o->fC + -100.0f;
        vec_add_ab(newpos, o->pos, v);
        if (v->x0 != 0.0f || v->x4 != 0.0f || v->x8 != 0.0f) {
            p = o->pos;
            if (func_003CE740(p, newpos, 6, 0, 0) != 0) {
                *(vu0_q *)o->pos = coll_hit_point_mp_us;
                qzero(v);
                o->fC = o->fC + o->fC;
            } else {
                s32 flag = non_flat_gravity_mp_us;
                *(vu0_q *)o->pos = *(vu0_q *)newpos;
                if (flag != 0) {
                    gravity_up_at_mp(p, tmp, 0);
                    if (v->xC != 0.0f) {
                        func_003886E8(tmp, tmp, -v->xC);
                        vec_add_ab(v, v, tmp);
                    } else {
                        func_003886E8(tmp, tmp, 0.00630000001f);
                        vec_add_ab(v, v, tmp);
                    }
                } else {
                    f32 k = v->xC;
                    if (k != 0.0f) {
                        v->x8 = v->x8 + k;
                    } else {
                        v->x8 = v->x8 + -0.00630000001f;
                    }
                }
            }
        }
        if (v->f1C <= 0.0f || func_003883C8((u8 *)o + 0xA) != 0 || o->fC < 0.0f || newpos[0] < 0.01f ||
            newpos[1] < 0.01f || newpos[2] < 0.01f) {
            func_003C7CE0(o);
            return;
        }
        if (neg == 0) {
            a += -0.00999999978f;
            if (a < 0.0f) {
                a = 0.0f;
            }
            b += -0.0300099999f;
            if (b < 0.0f) {
                b = 0.0f;
            }
        } else {
            b += -0.00999999978f;
            if (b < 0.0f) {
                b = 0.0f;
            }
            a += -0.0300099999f;
            if (a < 0.0f) {
                a = 0.0f;
            }
        }
        c += -0.0500000007f;
        if (c < 0.0f) {
            c = 0.0f;
        }
        v->f1C = v->f1C + 0.0f;
        if (v->f1C < 0.0f) {
            v->f1C = 0.0f;
        }
        o->f4 = colour_from_floats(a, b, c, v->f1C);
        if (neg > 0) {
            v->f10 = -a;
            v->f14 = -b;
            v->f18 = -c;
        } else {
            v->f10 = a;
            v->f14 = b;
            v->f18 = c;
        }
        o->b8 = o->b8 - 1;
    }
}
/* localdecomp:end func_L39_005C7158 */
