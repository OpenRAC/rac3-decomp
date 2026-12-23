#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00344610 */
typedef struct {
    u8 pad0[0x160];
    f32 progress;
    u8 pad164[0x17C - 0x164];
    s32 f17C;
    s32 timer;
    u8 pad184[0x18C - 0x184];
    s32 f18C;
    s32 f190;
    u8 pad194[0x1A4 - 0x194];
    f32 f1A4;
    f32 f1A8;
} VidcomicVanishingPlatformVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[2];
    u8 b23;
    u8 *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    VidcomicVanishingPlatformVars *p68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAA - 0x9C];
    s16 hAA;
} VidcomicVanishingPlatformMoby;

typedef struct {
    s16 x;
    s16 y;
} ParticleEmitterLifeRange;

__asm__(".extern D_L30_001DCEC8, 4");
extern f32 D_L30_001DCEC8;
__asm__(".extern D_L30_001DCF10, 4");
extern s32 vidcomic_vanishing_platform_pulse_period;
__asm__(".extern D_L30_001DCF0C, 4");
extern s32 vidcomic_vanishing_platform_pulse_color_a;
__asm__(".extern D_L30_001DCF08, 4");
extern s32 vidcomic_vanishing_platform_pulse_color_b;
__asm__(".extern D_L30_001DCEB4, 2");
extern u16 vidcomic_swirl_life_margin;
extern s32 frame_counter;
extern ParticleEmitterLifeRange vidcomic_swirl_emitter;
extern u8 hero[];

extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern void particle_emitter_update(void *, void *);
extern void draw_callback_add(void *, void *);
extern void vidcomic_platform_glow_draw(void);
extern void moby_sounds_stop(void *, s32);

/* Update of a disappearing platform. It pulses its tint and cycles: full size until the hero
   stands on it (state 4), a warning delay (5), shrinking away (2), gone with no collision (3),
   then growing back (1). */
void vidcomic_vanishing_platform_update(VidcomicVanishingPlatformMoby *moby) {
    VidcomicVanishingPlatformVars *pvars;
    s32 pulse_period;
    s32 color;
    f32 scale;
    u8 *ratchet;

    moby->b23 = D_L30_001DCEC8;
    pulse_period = vidcomic_vanishing_platform_pulse_period;
    pvars = moby->p68;
    color = colour_lerp(vidcomic_vanishing_platform_pulse_color_a, vidcomic_vanishing_platform_pulse_color_b,
                      fast_cos(angle_wrap_front((f32)(frame_counter % pulse_period) * 6.2831855f / (f32)pulse_period)) * 0.5f + 0.5f);
    moby_set_colour(moby, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            if (moby->hAA == 0x1AED) {
                moby_play_sound(0, 0, moby);
            }
            pvars->timer = pvars->f190;
            moby->h34 &= ~0x41;
            moby->h34 |= *(u16 *)(moby->p24 + 0x44) & 0x1000;
            moby->f98 = *(s32 *)(moby->p24 + 0x10);
        }
        pvars->progress = progress_ease_in(pvars->f190 - pvars->timer, pvars->f190, 0.0f);
        pvars->f1A8 = pvars->f1A4 = 1.0f - pvars->progress;
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 4, -1);
        } else {
            if (pvars->timer == pvars->f190 - 1) {
                vidcomic_swirl_emitter.x = (u16)pvars->timer + vidcomic_swirl_life_margin;
                vidcomic_swirl_emitter.y = (u16)pvars->timer + vidcomic_swirl_life_margin;
                particle_emitter_update(&vidcomic_swirl_emitter, moby);
            }
            draw_callback_add(vidcomic_platform_glow_draw, moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->f190;
            if (moby->hAA == 0x1AED) {
                moby_play_sound(1, 0, moby);
            }
        }
        scale = progress_ease_in(pvars->f190 - pvars->timer, pvars->f190, 0.0f);
        pvars->progress = scale;
        pvars->f1A4 = scale;
        pvars->f1A8 = scale;
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 3, -1);
        } else {
            if (pvars->timer == pvars->f190 - 1) {
                vidcomic_swirl_emitter.x = (u16)pvars->timer + vidcomic_swirl_life_margin;
                vidcomic_swirl_emitter.y = (u16)pvars->timer + vidcomic_swirl_life_margin;
                particle_emitter_update(&vidcomic_swirl_emitter, moby);
            }
            draw_callback_add(vidcomic_platform_glow_draw, moby);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            pvars->f1A4 = 0.0f;
            pvars->timer = pvars->f17C;
            pvars->f1A8 = 0.0f;
            moby->f98 = 0;
            moby->h34 = (moby->h34 | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        pvars->progress = progress_ease_in(pvars->f17C - pvars->timer, pvars->f17C, 0.0f);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->f1A4 = 1.0f;
            pvars->f1A8 = 1.0f;
        }
        ratchet = hero;
        if (*(s16 *)(ratchet + 0x36E) == 0 && *(void **)(ratchet + 0x35C) == moby) {
            if (moby->hAA == 0x1AED) {
                moby_play_sound(2, 0, moby);
            }
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->f18C;
        }
        pvars->progress = progress_ease_in(pvars->f18C - pvars->timer, pvars->f18C, 0.0f);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L30_00344610 */
