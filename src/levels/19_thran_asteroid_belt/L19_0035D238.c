#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x23]; u8 x23; } E_35D238;
typedef struct { u8 pad[0x25C0]; E_35D238 *x25C0; } G_35D238;

/* localdecomp:start func_L19_0035D238 */
extern G_35D238 D_001A4BE0;

void func_L19_0035D238(s32 a) {
    s32 i;

    D_001A4BE0.x25C0->x23 += a;
    for (i = 0; i < 0x230; i += 0x50) {
        E_35D238 **p = (E_35D238 **)((u8 *)&D_001A4BE0 + i);

        if (p[0x480])
            p[0x480]->x23 += a;
        if (p[0x481])
            p[0x481]->x23 += a;
        if (p[0x482])
            p[0x482]->x23 += a;
    }
}
/* localdecomp:end func_L19_0035D238 */

/* localdecomp:start func_L19_0035D2B8 */
extern G_35D238 D_001A4BE0;
extern u8 *D_L19_0021EED8[];
extern u8 D_L19_001D66F0[8];
extern u8 *D_L19_001ECEC0[];
__asm__(".extern D_L19_001DD8E8, 4");
extern s32 D_L19_001DD8E8;
void func_L19_0035D7D0(u8 *obj);

typedef struct {
    vu0_v4 momentum;
    u8 *owner;
    s32 flags;
    u8 type;
    u8 mode;
    u16 target_class;
    f32 damage;
    s32 enabled;
    u8 pad24[0x30 - 0x24];
} ImpactRecord_35D2B8;

void func_L19_0035D2B8(u8 *object, s32 *colors)
{
    extern s32 func_003C2B88(void *, s32);
    extern void func_00382580(void *, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_003D4D00(void *, s32, void *, void *, f32);
    extern s32 func_00382348(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446760(ImpactRecord_35D2B8 *, s32, s32, f32, const vu0_v4 *);
    extern void func_L01_00446978(void *, void *);
    extern void func_003C4138(f32 *, f32, f32);
    extern void func_L01_00404A10(void *, void *);
    vu0_v4 point, other, sample_point;
    ImpactRecord_35D2B8 hit;
    vu0_v4 *sample;
    u8 *effect, *vars, **targets;
    s32 count, index, remaining, hit_count, spin, lifetime;

    count = func_003C2B88(D_001A4BE0.x25C0, 0);
    /* Each scratchpad sample contains two vectors. Zero secondary weight selects one position. */
    if (count) {
        for (sample = (vu0_v4 *)0x70000000, index = 0; index < count; index++, sample += 2) {
            if (sample[1].w == 0.0f) {
                f32 scale;

                point = *sample;
                point.w = 1.0f;
                func_00382580(&other, 0.0f, sample->w);
                vec_add_ab(&point, &point, &other);
                spin = (s32)func_L01_00443A18(2.0f, 5.0f);
                scale = func_003824E0(0.7f, 1.0f) * sample->w;
                lifetime = func_00382498(10, 15);
                func_L01_004713C8(&point, D_L19_001D66F0, (lifetime * 5 + 2) / 6, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0012f, 1);
                spin = -(spin * 2);
                lifetime = func_00382498(10, 15);
                effect = func_L01_004713C8(&point, D_L19_001D66F0, (lifetime * 5 + 2) / 6, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0012f, 0);
                if (effect) {
                    effect[2] = D_L19_0021EED8[0xD4 / 4][0];
                }
            } else {
                f32 scale;

                point = *sample;
                other = sample[1];
                point.w = 1.0f;
                other.w = 1.0f;
                func_0038CDF8(&sample_point, &point, &other, func_003824E0(0.0f, 1.0f));
                sample_point.x += func_003824E0(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.y += func_003824E0(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.z += func_003824E0(-sample->w * 0.4f, sample->w * 0.4f);
                spin = (s32)func_L01_00443A18(2.0f, 5.0f);
                scale = func_003824E0(0.7f, 1.0f) * sample->w;
                lifetime = func_00382498(10, 15);
                func_L01_004713C8(&sample_point, D_L19_001D66F0, (lifetime * 5 + 2) / 6, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0012f, 1);
                spin = -(spin * 2);
                lifetime = func_00382498(10, 15);
                effect = func_L01_004713C8(&sample_point, D_L19_001D66F0, (lifetime * 5 + 2) / 6, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0012f, 0);
                if (effect) {
                    effect[2] = D_L19_0021EED8[0xD4 / 4][0];
                }
            }
        }
    }
    vars = *(u8 **)(object + 0x68);
    if (D_L19_001DD8E8 == 2) {
        hit_count = func_003D4D00(object + 0x10, 0, object, 0, *(f32 *)(vars + 0x2C) * 0.5f);
        if (hit_count > 0) {
            for (targets = D_L19_001ECEC0, remaining = hit_count; remaining; remaining--, targets++) {
                if ((func_00382348(*targets) || (*(u16 *)(*targets + 0x34) & 0x4000))
                    && *targets != (u8 *)D_001A4BE0.x25C0) {
                    vec_sub_ab(&point, *targets + 0x10, (u8 *)&D_001A4BE0 + 0xE0);
                    func_0038CF68(&point, &point, 2.0f);
                    func_L01_00446760(&hit, (s32)object, 0x410000, 2.0f, &point);
                    hit.momentum = point;
                    hit.enabled = 1;
                    hit.momentum.w = 5627.9248f;
                    hit.type = 10;
                    hit.mode = 3;
                    hit.target_class = *(u16 *)(*targets + 0xAA);
                    hit.owner = object;
                    func_L01_00446978(*targets, &hit);
                }
            }
        }
        func_003C4138((f32 *)(vars + 0x2C), 16.0f, 0.32000002f);
    }
    func_L01_00404A10(func_L19_0035D7D0, object);
}
/* localdecomp:end func_L19_0035D2B8 */

/* localdecomp:start func_L19_0035D7D0 */
typedef int u128_t_35D7D0 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[8];
    long x70, x78, x80, x88;
} S_35D7D0;
__asm__(".extern D_L19_001DD8E8, 4");
__asm__(".extern D_L19_001DD8EC, 4");
extern s32 D_L19_001DD8E8;
extern s32 D_L19_001DD8EC;
extern s32 D_L19_001DF240;
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern long func_00389598(s32);
extern void func_0038D328(void *, void *);
extern void func_003D2DA0(S_35D7D0 *, vu0_v4 *, s32);
extern void func_0038D2A0(void *);

void func_L19_0035D7D0(u8 *obj) {
    vu0_v4 t;
    vu0_v4 u;
    S_35D7D0 s;
    vu0_v4 r[4];
    u8 *v = *(u8 **)(obj + 0x68);
    u8 *h;
    s32 color;

    if (v == 0)
        return;
    *(f32 *)(v + 0x28) = *(f32 *)(v + 0x28) - 0.025f;
    if (*(f32 *)(v + 0x28) <= -8.0f)
        *(f32 *)(v + 0x28) = *(f32 *)(v + 0x28) + 8.0f;
    h = (u8 *)&D_001A4BE0 + 0x80;
    func_L01_004C7D98(h, &t);
    func_0038CE20(&t, &t, 2.0f);
    vec_add_ba(&t, h, &t);
    u = *(vu0_v4 *)h;
    func_L01_0040A8C0(&u, &t, 0x1A, 1, 0.4f, 1.0f, *(f32 *)(v + 0x28), 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40);
    if (D_L19_001DD8E8 != 2)
        return;
    s.x78 = func_00389598(0x55);
    color = (D_L19_001DD8EC << 26) | 0xFF4010;
    s.x80 = 0xFF9000000260L;
    s.x70 = 4;
    s.c4C = color;
    s.c48 = color;
    s.c44 = color;
    s.c40 = color;
    s.x88 = 0x8000000048L;
    s.uv[0] = 0.0f;
    s.uv[1] = 0.0f;
    s.uv[2] = 0.0f;
    s.uv[3] = 1.0f;
    s.uv[4] = 1.0f;
    s.uv[5] = 0.0f;
    s.uv[6] = 1.0f;
    s.uv[7] = 1.0f;
    qzero(&s.m[0]);
    s.m[0].x = -*(f32 *)(v + 0x2C);
    s.m[0].y = -*(f32 *)(v + 0x2C);
    s.m[0].w = 1.0f;
    qzero(&s.m[1]);
    s.m[1].x = *(f32 *)(v + 0x2C);
    s.m[1].y = -*(f32 *)(v + 0x2C);
    s.m[1].w = 1.0f;
    qzero(&s.m[2]);
    s.m[2].x = -*(f32 *)(v + 0x2C);
    s.m[2].y = *(f32 *)(v + 0x2C);
    s.m[2].w = 1.0f;
    qzero(&s.m[3]);
    s.m[3].x = *(f32 *)(v + 0x2C);
    s.m[3].y = *(f32 *)(v + 0x2C);
    s.m[3].w = 1.0f;
    qzero(&u);
    u.z = (f32)(D_L19_001DF240 % 240) / 120.0f * 3.14159274f - 3.14159274f;
    func_0038D328(r, &u);
    r[3] = *(vu0_v4 *)((u8 *)&D_001A4BE0 + 0xE0);
    func_003D2DA0(&s, r, 1);
    qzero(&u);
    u.z = -((f32)(D_L19_001DF240 % 240) / 120.0f * 3.14159274f - 3.14159274f);
    func_0038D328(r, &u);
    r[3] = *(vu0_v4 *)((u8 *)&D_001A4BE0 + 0xE0);
    func_003D2DA0(&s, r, 1);
    func_0038D2A0(r);
    r[3] = *(vu0_v4 *)((u8 *)&D_001A4BE0 + 0xE0);
    func_003D2DA0(&s, r, 1);
}
/* localdecomp:end func_L19_0035D7D0 */
