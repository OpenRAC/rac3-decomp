#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A16C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A16C8;
typedef struct { u8 pad[0x200]; u8 *orbiters[6]; } Own_003A16C8;
typedef struct {
    u8 pad0[3];
    u8 alpha;
    u32 col0;
    u8 pad8[2];
    s16 len;
    u32 col1;
    V4_003A16C8 p0;
    V4_003A16C8 p1;
} O_003A16C8;
void *memcpy(void *, const void *, unsigned int);
extern u8 D_L32_001E2280[] __attribute__((section(".sdata")));
extern f32 D_L32_001DE790;
extern f32 D_L32_001DE78C;
extern s32 D_L32_001DE798;
extern s32 D_L32_001DE794;
extern s32 D_L32_001DE7A8;
extern f32 D_L32_001DE77C;
extern f32 D_L32_001DE7A4;
extern s32 D_L32_001DE7A0;
extern s32 D_L32_001DE79C;
__asm__(".extern D_L32_001DE790, 4");
__asm__(".extern D_L32_001DE78C, 4");
__asm__(".extern D_L32_001DE798, 4");
__asm__(".extern D_L32_001DE794, 4");
__asm__(".extern D_L32_001DE7A8, 4");
__asm__(".extern D_L32_001DE77C, 4");
__asm__(".extern D_L32_001DE7A4, 4");
__asm__(".extern D_L32_001DE7A0, 4");
__asm__(".extern D_L32_001DE79C, 4");
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_00448070(f32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(f32, s32, s32);

/* Particle update for an arc between two of the ring boss's orbiters. On its first frame it
   chooses the pair; every frame it places the segment's two ends along the line between them,
   bowed away from the boss, and fades its colors. */
void func_L32_003A16C8(O_003A16C8 *particle, u8 *params) {
    V4_003A16C8 along, outward, point;
    u8 *owner;
    Own_003A16C8 *owner_pvars;
    u8 *settings;
    u8 *first_pvars;
    u8 *second_pvars;
    s32 first, wrapped, second, i;
    u16 bits;
    f32 random_bow, random_scale, half, fraction, tail_fraction;

    if (params == 0) return;
    owner = *(u8 **)params;
    settings = D_L32_001E2280;
    owner_pvars = *(Own_003A16C8 **)(owner + 0x68);
    if (owner == 0) return;
    if (owner_pvars == 0) return;
    if (settings == 0) return;
    first = func_00382498(0, 5);
    if (func_003824E0(0.0f, 1.0f) < 0.33f) {
        second = first + 3;
    } else if (func_003824E0(0.0f, 1.0f) < 0.5f) {
        second = first + 1;
    } else {
        second = first + 5;
    }
    wrapped = second % 6;
    second = (s16)wrapped;
    if (params[9] & 1) {
        random_bow = func_003824E0(0.0f, 1.0f);
        random_scale = func_003824E0(0.0f, 1.0f);
        *(u16 *)(params + 0xA) = first + (second << 3) + ((s32)(random_scale * 31.0f) << 6) + ((s32)(random_bow * 31.0f) << 11);
        if (owner_pvars->orbiters[first] == 0) goto fail;
        if (owner_pvars->orbiters[second] == 0) {
            particle->len = 0;
            return;
        }
        *(vu0_q *)&particle->p0 = *(vu0_q *)(owner_pvars->orbiters[first] + 0x10);
        half = (random_bow + 1.0f) * 0.5f;
        *(vu0_q *)&particle->p1 = *(vu0_q *)(owner_pvars->orbiters[first] + 0x10);
        particle->p0.w = func_003C4088(D_L32_001DE790, D_L32_001DE78C, half);
        particle->p1.w = 1.0f;
        params[8] = func_L01_00448070(half, D_L32_001DE798, D_L32_001DE794) / 4;
        particle->len = params[8] << 2;
        particle->alpha = settings[0x10];
    }
    if (owner_pvars->orbiters[first] == 0 || owner_pvars->orbiters[wrapped] == 0) {
fail:
        particle->len = 0;
        return;
    }
    fraction = 1.0f - (f32)particle->len * 0.25f / (f32)params[8];
    tail_fraction = 1.0f;
    bits = *(u16 *)(params + 0xA);
    for (i = 0; i < D_L32_001DE7A8; i++) {
        tail_fraction *= fraction;
    }
    first = bits & 7;
    if (owner_pvars->orbiters[first] == 0) return;
    first_pvars = *(u8 **)(owner_pvars->orbiters[first] + 0x68);
    if (first_pvars == 0) return;
    if (owner_pvars->orbiters[(bits & 0x38) >> 3] == 0) return;
    second_pvars = *(u8 **)(owner_pvars->orbiters[(bits & 0x38) >> 3] + 0x68);
    if (second_pvars == 0) return;
    random_bow = (f32)(bits >> 11) / 31.0f;
    random_scale = (f32)((bits & 0x7C0) >> 6) / 31.0f;

    vec_sub_ba(&along, second_pvars + 0x30, first_pvars + 0x30);
    func_0038CE20(&along, &along, fraction);
    vec_add_ab(&point, &along, first_pvars + 0x30);
    vec_sub_ab(&outward, &point, owner + 0x10);
    func_0038CF68(&outward, &outward, D_L32_001DE77C * random_scale * ((0.5f - fabs_asm(fraction - 0.5f)) + (0.5f - fabs_asm(fraction - 0.5f))) + random_bow * D_L32_001DE7A4);
    vec_add_ba(&point, &point, &outward);
    memcpy(&particle->p0, &point, 12);

    vec_sub_ba(&along, second_pvars + 0x30, first_pvars + 0x30);
    func_0038CE20(&along, &along, tail_fraction);
    vec_add_ab(&point, &along, first_pvars + 0x30);
    vec_sub_ab(&outward, &point, owner + 0x10);
    func_0038CF68(&outward, &outward, D_L32_001DE77C * random_scale * ((0.5f - fabs_asm(tail_fraction - 0.5f)) + (0.5f - fabs_asm(tail_fraction - 0.5f))) + random_bow * D_L32_001DE7A4);
    vec_add_ab(&point, &point, &outward);
    memcpy(&particle->p1, &point, 12);

    particle->col0 = (func_0038DBD8(fraction, D_L32_001DE7A0, D_L32_001DE79C) & 0xFFFFFF) + ((s32)(fraction * 64.0f + 63.0f) << 24);
    func_0038DBD8(tail_fraction, D_L32_001DE7A0, D_L32_001DE79C);
    particle->col1 = (particle->col0 & 0xFFFFFF) + ((s32)(tail_fraction * 64.0f + 63.0f) << 24);
}
/* localdecomp:end func_L32_003A16C8 */
