#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x23]; u8 x23; } E_35D238;
typedef struct { u8 pad[0x25C0]; E_35D238 *x25C0; } G_35D238;

/* localdecomp:start func_L19_0035C238 */
extern G_35D238 D_001A4BE0;
extern u8 *D_L19_0021EED8[];
extern u8 D_L19_001D66F0[8];
extern u8 *D_L19_001ECEC0[];
__asm__(".extern D_L19_001DD928, 4");
extern s32 D_L19_001DD928;
void func_L19_0035C708(u8 *obj);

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

void func_L19_0035C238(u8 *object, s32 *colors)
{
    extern s32 func_003BD668(void *, s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern s32 func_0037E0B8(void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_00443628(ImpactRecord_35D2B8 *, s32, s32, f32, const vu0_v4 *);
    extern void func_L01_00443840(void *, void *);
    extern void func_003BEBF8(f32 *, f32, f32);
    extern void func_L01_004026A0(void *, void *);
    vu0_v4 point, other, sample_point;
    ImpactRecord_35D2B8 hit;
    vu0_v4 *sample;
    u8 *effect, *vars, **targets;
    s32 count, index, remaining, hit_count, spin, lifetime;

    count = func_003BD668(D_001A4BE0.x25C0, 0);
    /* Each scratchpad sample contains two vectors. Zero secondary weight selects one position. */
    if (count) {
        for (sample = (vu0_v4 *)0x70000000, index = 0; index < count; index++, sample += 2) {
            if (sample[1].w == 0.0f) {
                f32 scale;

                point = *sample;
                point.w = 1.0f;
                func_0037E2F0(&other, 0.0f, sample->w);
                vec_add_ab(&point, &point, &other);
                spin = (s32)func_L01_00440918(2.0f, 5.0f);
                scale = func_0037E250(0.7f, 1.0f) * sample->w;
                lifetime = func_0037E208(10, 15);
                func_L01_0046DCB8(&point, D_L19_001D66F0, lifetime, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0008333333535f, 1);
                spin = -(spin * 2);
                lifetime = func_0037E208(10, 15);
                effect = func_L01_0046DCB8(&point, D_L19_001D66F0, lifetime, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0008333333535f, 0);
                if (effect) {
                    effect[2] = D_L19_0021EED8[0xD4 / 4][0];
                }
            } else {
                f32 scale;

                point = *sample;
                other = sample[1];
                point.w = 1.0f;
                other.w = 1.0f;
                func_003886C0(&sample_point, &point, &other, func_0037E250(0.0f, 1.0f));
                sample_point.x += func_0037E250(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.y += func_0037E250(-sample->w * 0.4f, sample->w * 0.4f);
                sample_point.z += func_0037E250(-sample->w * 0.4f, sample->w * 0.4f);
                spin = (s32)func_L01_00440918(2.0f, 5.0f);
                scale = func_0037E250(0.7f, 1.0f) * sample->w;
                lifetime = func_0037E208(10, 15);
                func_L01_0046DCB8(&sample_point, D_L19_001D66F0, lifetime, colors[0], spin, 127, 127,
                                  scale * 210000.0f, 2100.0f, -0.0008333333535f, 1);
                spin = -(spin * 2);
                lifetime = func_0037E208(10, 15);
                effect = func_L01_0046DCB8(&sample_point, D_L19_001D66F0, lifetime, colors[1], spin, 48, 48,
                                  scale * 6.0f * 210000.0f, 4200.0f, -0.0008333333535f, 0);
                if (effect) {
                    effect[2] = D_L19_0021EED8[0xD4 / 4][0];
                }
            }
        }
    }
    vars = *(u8 **)(object + 0x68);
    if (D_L19_001DD928 == 2) {
        hit_count = func_003CF790(object + 0x10, 0, object, 0, *(f32 *)(vars + 0x2C) * 0.5f);
        if (hit_count > 0) {
            for (targets = D_L19_001ECEC0, remaining = hit_count; remaining; remaining--, targets++) {
                if ((func_0037E0B8(*targets) || (*(u16 *)(*targets + 0x34) & 0x4000))
                    && *targets != (u8 *)D_001A4BE0.x25C0) {
                    vec_sub_ab(&point, *targets + 0x10, (u8 *)&D_001A4BE0 + 0xE0);
                    func_00388830(&point, &point, 2.0f);
                    func_L01_00443628(&hit, (s32)object, 0x410000, 2.0f, &point);
                    hit.momentum = point;
                    hit.enabled = 1;
                    hit.momentum.w = 5627.9248f;
                    hit.type = 10;
                    hit.mode = 3;
                    hit.target_class = *(u16 *)(*targets + 0xAA);
                    hit.owner = object;
                    func_L01_00443840(*targets, &hit);
                }
            }
        }
        func_003BEBF8((f32 *)(vars + 0x2C), 16.0f, 0.2666666806f);
    }
    func_L01_004026A0(func_L19_0035C708, object);
}
/* localdecomp:end func_L19_0035C238 */
