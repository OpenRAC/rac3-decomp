#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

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
extern f32 vidcomic_swirl_spread_scale;
extern f32 vidcomic_swirl_spin_range;
extern f32 vidcomic_swirl_size;
extern f32 vidcomic_swirl_turns;
extern f32 vidcomic_swirl_inner_alpha;
extern f32 vidcomic_swirl_inner_alpha_scale;
extern f32 vidcomic_swirl_outer_alpha;
extern f32 vidcomic_swirl_outer_alpha_scale;
extern f32 vidcomic_swirl_height;
extern u8 vidcomic_swirl_outer_blend;
extern u8 vidcomic_swirl_inner_blend;
extern f32 vidcomic_swirl_min_split;
typedef struct {
    u8 p0[3];
    u8 blend;
    s32 color;
    u8 rotation;
    u8 p9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} VidcomicSwirlParticle;
typedef struct {
    u8 *owner;
    s32 f4;
    s16 life;
    u16 flags;
    s16 hC;
    s16 hE;
    f32 f10;
    f32 f14;
} VidcomicSwirlParams;
extern void platform_box_get(u8 *, s32, f32 *, f32 *);
extern f32 rand_range(f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
/* Update for the platform's swirl particles: each sits at a random angle and radius around the
   platform's center, turns as it ages, and fades in until pvars fraction f14 of its life and
   then out. The radius follows the platform's size while it appears or disappears. */
void vidcomic_platform_particle_update(VidcomicSwirlParticle *particle, VidcomicSwirlParams *params) {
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
    platform_box_get(owner, (s32)&offset, &half_width, &half_height);
    if (owner[0x20] == 1) {
        sq = sqrt_asm(half_width * half_width + half_height * half_height);
        spread = vidcomic_swirl_spread_scale * *(f32 *)(pvars + 0x160) * sq + sq;
    } else if (owner[0x20] == 2) {
        spread = sqrt_asm(half_width * half_width + half_height * half_height) * (vidcomic_swirl_spread_scale * (1.0f - *(f32 *)(pvars + 0x160)) + 1.0f);
    } else {
        spread = 0.0f;
    }
    if (params->flags & 1) {
        params->f10 = rand_range(0.0f, 1.0f);
        params->f14 = rand_range(vidcomic_swirl_min_split, 1.0f);
        params->f10 = 1.0f - params->f10 * params->f10;
    }
    age_fraction = progress_ease_in(particle->frames_left, params->life, 0.0f);
    fade_curve = fast_sin(angle_wrap_front(age_fraction * 3.1415927f));
    ang = angle_wrap_front(lerp((f32)(params->hC & 0xFF) * 3.1415927f * 0.0078125f, (f32)(params->hC & 0xFF) * 3.1415927f * 0.0078125f + vidcomic_swirl_turns * 6.2831855f * params->f10, age_fraction));
    r = params->f10 * spread;
    position_offset.x = fast_cos(ang) * r;
    position_offset.z = fast_sin(ang) * r;
    position_offset.y = 0.0f;
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->pos) : "m"(*(vu0_v4 *)(pvars + 0x130)), "m"(position_offset) : "vf1", "vf2");
    particle->pos.y += vidcomic_swirl_height;
    if (params->f10 < params->f14) {
        particle->blend = vidcomic_swirl_inner_blend;
        alpha = fade_curve * vidcomic_swirl_inner_alpha;
        alpha = alpha * lerp(vidcomic_swirl_inner_alpha_scale, 1.0f, (params->f14 - params->f10) / params->f14);
        particle->color = (s32)alpha << 24;
    } else {
        particle->blend = vidcomic_swirl_outer_blend;
        alpha = fade_curve * vidcomic_swirl_outer_alpha;
        alpha = alpha * lerp(vidcomic_swirl_outer_alpha_scale, 1.0f, (params->f10 - params->f14) / (1.0f - params->f14));
        particle->color = ((s32)alpha << 24) | 0x808080;
    }
    a = (f32)((params->hC & 0xFF00) >> 8);
    particle->rotation = (s32)lerp(a, a + vidcomic_swirl_spin_range * (f32)((params->hE & 0xFF00) >> 8), age_fraction) % 256;
    particle->size = vidcomic_swirl_size * sqrt_asm(fade_curve);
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
} VidcomicPlatformHeroView;
__asm__(".extern D_L30_001DCECC, 4");
extern s32 vidcomic_platform_count;
extern u8 *vidcomic_platform_list[];
extern VidcomicPlatformHeroView hero;
extern void platform_box_get(u8 *, s32, f32 *, f32 *);
/* Walks the registered platforms and switches their collision off or back on. With force_solid
   non-zero (or in hero states 0xA8-0xAA) the collision is restored; otherwise a platform above
   the hero's height that he is not riding loses it when he is level with it or on a side it does
   not block. */
void vidcomic_platforms_set_solid(f32 force_solid) {
    s32 i;
    u8 *moby;
    u8 *pvars;
    f32 half_size[2];
    f32 hero_x;
    f32 platform_x;
    for (i = 0; i < vidcomic_platform_count; i++) {
        f32 zero = 0.0f;

        moby = vidcomic_platform_list[i];
        pvars = *(u8 **)(moby + 0x68);
        if ((u32)(hero.x25C4 - 0xA8) < 3) {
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
            platform_box_get(moby, 0, &half_size[0], &half_size[1]);
            if (hero.x88 < *(f32 *)(pvars + 0x138) && hero.x35C != moby) {
                hero_x = hero.x80;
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
