#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00520870 (src/levels/shared/L39_005203E0.c) */
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L39_00520408 */
#include "vu0.h"

typedef struct {
    u8 p0[0x18];
    u8 *hit;
    s32 n1C;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 nrm;
} CorkscrewCollResult;

typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 w20;
    u8 p24[4];
    s32 w28;
} CorkscrewDamageRecord;

extern CorkscrewCollResult coll_result_mp_us;

extern f32 func_00388A28(f32, f32);
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 func_003887A0(void *);
extern f32 func_00388770(void *);
extern void func_0037E4B8(void *, f32, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void *func_L39_005C3D70(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern void func_00388BF0(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_00388880(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void func_L39_005B69C0(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);
extern s32 func_0019D650(void);

/* port of func_L18_00320C30 (src/levels/shared/L18_00320C30.c), the same code in level 18 */
void corkscrew_shot_update_mp_us(u8 *m) {
    u8 *v;
    vu0_v4 save;
    vu0_v4 n;
    vu0_v4 w;
    vu0_v4 e;
    vu0_v4 d;
    s32 hit;
    f32 dist;

    if (m == 0) {
        return;
    }
    v = *(u8 **)(m + 0x68);
    if (v == 0) {
        return;
    }
    n = (vu0_v4){0};
    n.z = 0.13333334f;
    *(f32 *)(m + 0x2C) += (*(f32 *)(*(u8 **)(m + 0x24) + 0x24) - *(f32 *)(m + 0x2C)) * 0.05f;
    *(f32 *)(v + 0x38) += (1.0f - *(f32 *)(v + 0x38)) * 0.1f;
    vec_sub_ab(&d, v + 0x10, m + 0x10);
    if (*(s32 *)(v + 0x34) < 0xF5) {
        f32 len;

        *(f32 *)(m + 0xF8) = angle_spring_step(*(f32 *)(m + 0xF8), func_00388A28(d.x, d.y), (f32 *)(v + 0x3C),
                                               0.026179939f, 0.0f, 0.0f);
        len = func_003887A0(&d);
        *(f32 *)(m + 0xF4) = angle_spring_step(*(f32 *)(m + 0xF4), -func_00388A28(len, d.z), (f32 *)(v + 0x40),
                                               0.026179939f, 0.0f, 0.0f);
        vec_sub_ab(&d, v + 0x10, v + 0x20);
        len = func_00388770(&d);
        if (len < 6.0f) {
            *(f32 *)(v + 0x44) *= len / 6.0f;
        } else {
            *(f32 *)(v + 0x44) += 0.1f;
        }
    }
    {
        {
            vu0_v4 q;
            vu0_v4 r;
            f32 h[16];

            func_0037E4B8(&e, *(f32 *)(v + 0x38), *(f32 *)(m + 0xF8), -*(f32 *)(m + 0xF4));
            r = (vu0_v4){0};
            r.x = rand_range_mp_us(-1.0f, 1.0f);
            r.y = rand_range_mp_us(-1.0f, 1.0f);
            r.z = rand_range_mp_us(-1.0f, 1.0f);
            q = r;
            func_00388830(&q, &q, rand_range_mp_us(0.1f, 0.2f) * 0.016666668f);
            func_00388830(&w, &e, -rand_range_mp_us(0.0016666668f, 0.016666668f));
            vec_add_ba(&q, &q, &w);
            func_00388830(&w, &e, rand_range_mp_us(0.0f, 1.0f) * *(f32 *)(v + 0x38));
            vec_add_ab(&w, &w, m + 0x10);
            {
                s32 life = rand_int_mp_us(0x1C, 0x28);

                func_L39_005C3D70(&w, &q, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int_mp_us(0x28, 0x46), 1);
            }
            save = *(vu0_v4 *)(m + 0x10);
            vec_add_ba(v + 0x20, v + 0x20, &e);
            *(f32 *)(v + 0x48) = func_00389380(*(f32 *)(v + 0x48), *(f32 *)(v + 0x50));
            *(f32 *)(v + 0x4C) = func_00389380(*(f32 *)(v + 0x4C), *(f32 *)(v + 0x54));
            *(f32 *)(v + 0x48) = func_00389380(*(f32 *)(v + 0x48), func_00388978(*(f32 *)(v + 0x4C)) * 0.075f);
            if (0.7f < *(f32 *)(v + 0x44)) {
                *(f32 *)(v + 0x44) = 0.7f;
            }
            hit = 0;
            for (;;) {
                q.y = *(f32 *)(v + 0x44) * func_00388978(*(f32 *)(v + 0x48)) * func_00388960(*(f32 *)(v + 0x4C));
                q.z = *(f32 *)(v + 0x44) * func_00388960(*(f32 *)(v + 0x48)) * func_00388960(*(f32 *)(v + 0x4C));
                q.x = q.w = 0.0f;
                func_00388BF0(h, m + 0xF0);
                func_003888F0(&q, &q, h);
                vec_add_ba(m + 0x10, v + 0x20, &q);
                if (func_003CE740(&save, m + 0x10, 6, *(void **)(v + 0x30), 0) != 0) {
                    dist = *(f32 *)(v + 0x44) * 0.7f;
                    *(f32 *)(v + 0x44) = dist;
                    hit = 1;
                } else {
                    break;
                }
                if (!(0.1f < dist)) {
                    break;
                }
            }
            if (hit) {
                *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0x10) - save.x, *(f32 *)(m + 0x14) - save.y);
                *(f32 *)(m + 0xF4) = -func_00388A28(func_00388800(&save, m + 0x10), *(f32 *)(m + 0x18) - save.z);
                *(s32 *)(v + 0x3C) = 0;
                *(s32 *)(v + 0x40) = 0;
            }
        }
    }
    if (*(f32 *)(m + 0x10) < 0.0f || *(f32 *)(m + 0x14) < 0.0f || *(f32 *)(m + 0x18) < 0.0f) {
        func_003BD360(m);
        return;
    }
    {
        CorkscrewDamageRecord rec;

        rec.owner = *(void **)(v + 0x30);
        rec.flags = 0x1030001;
        rec.f1C = *(f32 *)(v + 0x5C);
        rec.dir = e;
        rec.w20 = 1;
        func_00388880(&rec, &rec, 1.0f);
        rec.dir.z = 1.0f;
        rec.dir.w = 5627.9248f;
        rec.b18 = 3;
        rec.b19 = 3;
        rec.oclass = *(u16 *)(m + 0xAA);
        rec.w28 = *(s32 *)(v + 0x60);
        if (func_003CE740(&save, m + 0x10, 0, *(void **)(v + 0x30), &rec) != 0) {
            CorkscrewCollResult *cr = &coll_result_mp_us;

            if (cr->hit != 0) {
                if (cr->hit != *(u8 **)(v + 0x30) && *(s16 *)(cr->hit + 0xAA) != 0x1092) {
                    m[0xBC] = 2;
                    *(vu0_v4 *)(m + 0x10) = cr->pos;
                    vec_reflect(&n, &e, &cr->nrm);
                    func_00388830(&n, &n, 0.033333335f);
                    func_L39_005B69C0(m, &n, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0,
                                      0x1010001);
                    func_003BD360(m);
                    return;
                }
            } else if (cr->n1C > 0) {
                m[0xBC] = 1;
                *(vu0_v4 *)(m + 0x10) = cr->pos;
                vec_reflect(&n, &e, &cr->nrm);
                func_00388830(&n, &n, 0.033333335f);
                func_L39_005B69C0(m, &n, 0, 0.0f, *(f32 *)(v + 0x5C), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1,
                                  -1, 0, 0x1010001);
                func_003BD360(m);
                return;
            }
        } else if (func_00388398(v + 0x34) != 0) {
            func_003BD360(m);
            return;
        }
    }
    if ((*(s32 *)(v + 0x34) & 0x1F) == 0) {
        if (func_0019D650() & 1) {
            *(f32 *)(v + 0x50) *= rand_range_mp_us(-0.7f, -1.5f);
        }
        if (func_0019D650() & 1) {
            *(f32 *)(v + 0x54) *= rand_range_mp_us(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L39_00520408 */
