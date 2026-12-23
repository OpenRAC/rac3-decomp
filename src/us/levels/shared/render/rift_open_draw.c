#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00376490 (src/levels/shared/L01_00376178.c). */
#include "common.h"
#include "vu0.h"

extern vu0_v4 camera_transform_us;
extern vu0_v4 hero_gravity_down_us;
extern void func_003D3E40(void *, s32, s32, s32);
extern void func_00388758(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003A3EF0(s32, unsigned long);
extern void func_003CD830(void *, s32, s32);
extern void func_00384DA0(void *, f32 *, f32 *);

/* localdecomp:start func_L01_003753F8 */
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    unsigned long x70; u8 pad78[0x10]; unsigned long tag;
} RiftLensPacket;
typedef struct {
    u8 pad0[0x40]; f32 phase, radius; u8 pad48[0x20];
    f32 scale; u8 pad6C[4];
    f32 a, b, angle, angle2, t; u8 pad84[4]; f32 spin; u8 pad8C[0x14];
    vu0_v4 direction[24], result[24]; f32 angles[24];
} RiftPvars;
void rift_open_draw_us(u8 *obj) {
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern f32 func_00389380(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern void rift_ring_draw(void *, s32, f32, f32, f32, f32);
    extern void func_00389158(void *, void *, void *, f32);
    extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_003D3FA0(void *, s32, s32, s32, f32, f32, f32);
    vu0_v4 v0, dir, side, up, base, start, prev, cur, tmp;
    RiftLensPacket pk;
    RiftPvars *s = *(RiftPvars **)(obj + 0x68);
    f32 t = s->t;
    f32 shrink, ang, sn, cs, grow, lim;
    s32 j, k, n;

    if (1.0f < t) {
        s->t = 1.0f;
    } else if (t < 0.0f) {
        s->t = 0.0f;
    }
    shrink = (1.0f - func_00388960(t * 3.1415927f)) * 0.5f * 0.6f;
    vec_sub_ab(&dir, obj + 0x10, &camera_transform_us);
    func_00388830(&dir, &dir, s->t + 0.5f);
    func_00388830(&up, &hero_gravity_down_us, 1.0f);
    func_00388758(&up, &dir, &up);
    func_00388830(&up, &up, s->t + 1.0f);
    func_00388758(&side, &up, &dir);
    func_00388830(&side, &side, s->t + 0.5f);
    func_00388830(&v0, &up, -0.05f);
    vec_add_ba(&base, obj + 0x10, &v0);
    vec_add_ba(&start, &base, &dir);
    func_003886E8(&v0, &dir, -0.05f);
    vec_add_ab(&base, &base, &dir);
    ang = s->spin = func_00389380(s->spin, 0.0116355289f);
    {
        s32 i;

        i = 0;
        do {
            *(vu0_q *)&cur = *(vu0_q *)&base;
            sn = func_00388960(ang);
            cs = func_00388978(ang);
            if (sn != 0.0f) {
                func_003886E8(&tmp, &up, sn);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (cs != 0.0f) {
                func_003886E8(&tmp, &side, cs);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (i != 0) {
                func_003D3E40(&pk, 0x4D, 1, 0x80);
                pk.tag = 0x800000004A;
                *(vu0_q *)&pk.v[0] = *(vu0_q *)&prev;
                *(vu0_q *)&pk.v[1] = *(vu0_q *)&cur;
                pk.color[3] = 0x80808080;
                pk.color[2] = 0x80808080;
                pk.color[1] = 0x80808080;
                pk.color[0] = 0x80808080;
                pk.uv[0][0] = 0.0f; pk.uv[0][1] = 0.0f;
                pk.uv[1][0] = 1.0f; pk.uv[1][1] = 0.0f;
                pk.uv[2][0] = 0.0f; pk.uv[2][1] = 1.0f;
                pk.uv[3][0] = 1.0f; pk.uv[3][1] = 1.0f;
                *(vu0_q *)&pk.v[2] = *(vu0_q *)&start;
                *(vu0_q *)&pk.v[3] = *(vu0_q *)&start;
                func_003A3EF0(0x47, 0x31001);
                func_003CD830(&pk, 0, 0);
                for (j = 0; j < 4; j++) {
                    func_00384DA0(&pk.v[j], &pk.uv[j][0], &pk.uv[j][1]);
                }
                tmp.x = (pk.uv[0][0] + pk.uv[1][0]) * 0.5f;
                tmp.y = (pk.uv[0][1] + pk.uv[1][1]) * 0.5f;
                for (k = 2; k < 4; k++) {
                    pk.uv[k][0] += (tmp.x - pk.uv[k][0]) * shrink;
                    pk.uv[k][1] += (tmp.y - pk.uv[k][1]) * shrink;
                }
                func_003D3E40(&pk, -1, 1, 0x80);
                pk.x70 = 5;
                pk.tag = 0x8000000054;
                func_003A3EF0(0x47, 0x53001);
                func_003CD830(&pk, 0, 0);
                func_003A3EF0(0x47, 0x5360B);
            }
            *(vu0_q *)&prev = *(vu0_q *)&cur;
            ang = func_00389380(ang, 0.19634955f);
            i++;
        } while (i < 33);
    }
    s->a -= 0.04f;
    if (s->a <= 0.1f) {
        s->a = s->scale * 2.25f;
    }
    s->b -= 0.025f;
    if (s->b <= 0.1f) {
        s->b = s->scale * 2.25f;
    }
    s->angle = func_00389380(s->angle, 0.0436332338f);
    s->angle2 = func_00389380(s->angle, 0.072722055f);
    rift_ring_draw(obj + 0x10, 54, s->a, 0.5f, s->angle, 0.8f);
    rift_ring_draw(obj + 0x10, 54, s->b, 0.5f, s->angle2, 0.8f);
    rift_ring_draw(obj + 0x10, 54, s->scale * 2.27f, 0.5f, -s->angle, 0.8f);
    rift_ring_draw(obj + 0x10, 54, s->scale * 2.27f, 0.5f, s->angle, 0.8f);
    for (n = 0; n < 24; n++) {
        func_00389158(&s->result[n], &s->result[n], &s->direction[n], s->angles[n]);
        grow = s->radius + 0.03f;
        lim = s->scale * 3.0f;
        s->radius = grow;
        if (lim < grow) {
            s->radius = lim;
        }
        func_00388830(&s->result[n], &s->result[n], s->radius);
        vec_add_ab(&cur, &s->result[n], obj + 0x10);
        *(vu0_q *)&tmp = *(vu0_q *)(obj + 0x10);
        fx_beam(&cur, &tmp, 18, 1, 0x2020FF, 0x2020FF, 0x2FFF2020, 0x2FFF2020,
                          s->scale * 0.08f, s->scale * 3.0f, s->phase);
    }
    s->phase -= func_0037E250(0.025f, 0.035f);
    if (s->phase <= -8.0f) {
        s->phase += 8.0f;
    }
    func_003D3FA0(obj + 0x10, 57, 0x4FFFFFFF, 1, s->scale * 0.25f * 1.3f, 0.0f, func_0037E2A8());
    func_003D3FA0(obj + 0x10, 11, 0x3FFF2040, 3, s->scale * 0.3f * 1.3f, 0.01f, func_0037E2A8());
    func_003D3FA0(obj + 0x10, 57, 0x4FFFFFFF, 1, s->scale * 0.27f * 1.3f, 0.0f, func_0037E2A8());
    func_003D3FA0(obj + 0x10, 11, 0x3FFF2040, 1, s->scale * 0.35f * 1.3f, 0.01f, func_0037E2A8());
}
/* localdecomp:end func_L01_003753F8 */
