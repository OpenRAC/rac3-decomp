#include "common.h"

/* localdecomp:start func_L30_00343E10 */
#include "vu0.h"
__asm__(".extern D_L30_001DCE90, 4");
__asm__(".extern D_L30_001DCEE0, 4");
__asm__(".extern D_L30_001DCEE4, 4");
__asm__(".extern D_L30_001DCEE8, 4");
__asm__(".extern D_L30_001DCEEC, 4");
__asm__(".extern D_L30_001DCEF0, 4");
__asm__(".extern D_L30_001DCEF4, 4");
__asm__(".extern D_L30_001DCEF8, 4");
__asm__(".extern D_L30_001DCEFC, 4");
__asm__(".extern D_L30_001DCF00, 1");
__asm__(".extern D_L30_001DCF01, 1");
__asm__(".extern D_L30_001DCF04, 4");
extern f32 D_L30_001DCE90;
extern f32 D_L30_001DCEE0;
extern f32 D_L30_001DCEE4;
extern f32 D_L30_001DCEE8;
extern f32 D_L30_001DCEEC;
extern f32 D_L30_001DCEF0;
extern f32 D_L30_001DCEF4;
extern f32 D_L30_001DCEF8;
extern f32 D_L30_001DCEFC;
extern u8 D_L30_001DCF00;
extern u8 D_L30_001DCF01;
extern f32 D_L30_001DCF04;
typedef struct {
    u8 p0[3];
    u8 blend;
    s32 color;
    u8 rotation;
    u8 p9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} M_00343E10;
typedef struct {
    u8 *owner;
    s32 f4;
    s16 life;
    u16 flags;
    s16 hC;
    s16 hE;
    f32 f10;
    f32 f14;
} P_00343E10;
extern void func_L30_00343AC8(u8 *, s32, f32 *, f32 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
/* Update for the platform's swirl particles: each sits at a random angle and radius around the
   platform's center, turns as it ages, and fades in until pvars fraction f14 of its life and
   then out. The radius follows the platform's size while it appears or disappears. */
void func_L30_00343E10(M_00343E10 *particle, P_00343E10 *params) {
    u8 *owner;
    u8 *pvars;
    s32 system;
    vu0_v4 offset;
    vu0_v4 position_offset;
    f32 half_width;
    f32 half_height;
    f32 spread;
    f32 age_fraction;
    f32 fade_curve;
    f32 ang;
    f32 r;
    f32 a;
    f32 alpha;
    f32 sq;

    if (params == 0) return;
    owner = params->owner;
    system = params->f4;
    pvars = *(u8 **)(owner + 0x68);
    if (owner == 0) return;
    if (system == 0) return;
    func_L30_00343AC8(owner, (s32)&offset, &half_width, &half_height);
    if (owner[0x20] == 1) {
        sq = sqrt_asm(half_width * half_width + half_height * half_height);
        spread = D_L30_001DCE90 * *(f32 *)(pvars + 0x160) * sq + sq;
    } else if (owner[0x20] == 2) {
        spread = sqrt_asm(half_width * half_width + half_height * half_height) * (D_L30_001DCE90 * (1.0f - *(f32 *)(pvars + 0x160)) + 1.0f);
    } else {
        spread = 0.0f;
    }
    if (params->flags & 1) {
        params->f10 = func_003824E0(0.0f, 1.0f);
        params->f14 = func_003824E0(D_L30_001DCF04, 1.0f);
        params->f10 = 1.0f - params->f10 * params->f10;
    }
    age_fraction = func_L03_0034B148(particle->frames_left, params->life, 0.0f);
    fade_curve = func_0038D0B0(func_0038DB48(age_fraction * 3.1415927f));
    ang = func_0038DB48(func_003C4088((f32)(params->hC & 0xFF) * 3.1415927f * 0.0078125f, (f32)(params->hC & 0xFF) * 3.1415927f * 0.0078125f + D_L30_001DCEE8 * 6.2831855f * params->f10, age_fraction));
    r = params->f10 * spread;
    position_offset.x = func_0038D098(ang) * r;
    position_offset.z = func_0038D0B0(ang) * r;
    position_offset.y = 0.0f;
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->pos) : "m"(*(vu0_v4 *)(pvars + 0x130)), "m"(position_offset) : "vf1", "vf2");
    particle->pos.y += D_L30_001DCEFC;
    if (params->f10 < params->f14) {
        particle->blend = D_L30_001DCF01;
        alpha = fade_curve * D_L30_001DCEEC;
        alpha = alpha * func_003C4088(D_L30_001DCEF0, 1.0f, (params->f14 - params->f10) / params->f14);
        particle->color = (s32)alpha << 24;
    } else {
        particle->blend = D_L30_001DCF00;
        alpha = fade_curve * D_L30_001DCEF4;
        alpha = alpha * func_003C4088(D_L30_001DCEF8, 1.0f, (params->f10 - params->f14) / (1.0f - params->f14));
        particle->color = ((s32)alpha << 24) | 0x808080;
    }
    a = (f32)((params->hC & 0xFF00) >> 8);
    particle->rotation = (s32)func_003C4088(a, a + D_L30_001DCEE0 * (f32)((params->hE & 0xFF00) >> 8), age_fraction) % 256;
    particle->size = D_L30_001DCEE4 * sqrt_asm(fade_curve);
}
/* localdecomp:end func_L30_00343E10 */

/* localdecomp:start func_L30_00344188 */
typedef struct {
    u8 pad0[0x80];
    f32 x80;
    u8 pad84[4];
    f32 x88;
    u8 pad8C[0x35C - 0x8C];
    u8 *x35C;
    u8 pad360[0x25C4 - 0x360];
    s32 x25C4;
} H_00344188;
__asm__(".extern D_L30_001DCECC, 4");
extern s32 D_L30_001DCECC;
extern u8 *D_L30_00283960[];
extern H_00344188 D_001A4BE0;
extern void func_L30_00343AC8(u8 *, s32, f32 *, f32 *);
/* Walks the registered platforms and switches their collision off or back on. With force_solid
   non-zero (or in hero states 0xA8-0xAA) the collision is restored; otherwise a platform above
   the hero's height that he is not riding loses it when he is level with it or on a side it does
   not block. */
void func_L30_00344188(f32 force_solid) {
    s32 i;
    u8 *moby;
    u8 *pvars;
    f32 half_size[2];
    f32 hero_x;
    f32 platform_x;
    for (i = 0; i < D_L30_001DCECC; i++) {
        f32 zero = 0.0f;

        moby = D_L30_00283960[i];
        pvars = *(u8 **)(moby + 0x68);
        if ((u32)(D_001A4BE0.x25C4 - 0xA8) < 3) {
            force_solid = 1.0f;
        }
        if (force_solid != zero) {
            if (*(s32 *)(pvars + 0x198) == 2) {
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            } else if (*(s32 *)(pvars + 0x198) == 1) {
                *(s32 *)(moby + 0x98) = 0;
            }
            *(s32 *)(pvars + 0x198) = 0;
        } else if (*(s32 *)(pvars + 0x198) == 0) {
            if (*(s32 *)(moby + 0x98) != 0) {
                *(s32 *)(pvars + 0x198) = 2;
            } else {
                *(s32 *)(pvars + 0x198) = 1;
            }
            func_L30_00343AC8(moby, 0, &half_size[0], &half_size[1]);
            if (D_001A4BE0.x88 < *(f32 *)(pvars + 0x138) && D_001A4BE0.x35C != moby) {
                hero_x = D_001A4BE0.x80;
                platform_x = *(f32 *)(pvars + 0x130);
                if (__builtin_fabsf(hero_x - platform_x) < half_size[0]) {
                    *(s32 *)(moby + 0x98) = 0;
                } else if (pvars[0x1B4] == 0 && platform_x < hero_x) {
                    *(s32 *)(moby + 0x98) = 0;
                } else if (pvars[0x1B3] == 0 && hero_x < platform_x) {
                    *(s32 *)(moby + 0x98) = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L30_00344188 */
