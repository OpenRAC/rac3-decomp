#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00344610 */
typedef struct {
    u8 pad0[0x160];
    f32 progress;
    u8 pad164[0x17C - 0x164];
    s32 timer2;
    s32 timer;
    u8 pad184[0x18C - 0x184];
    s32 timer22;
    s32 timer3;
    u8 pad194[0x1A4 - 0x194];
    f32 scale;
    f32 scale2;
} VidcomicVanishingPlatformVars;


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
extern struct Hero hero;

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
void vidcomic_vanishing_platform_update(struct Moby *moby) {
    VidcomicVanishingPlatformVars *pvars;
    s32 pulse_period;
    s32 color;
    f32 scale;
    struct Hero *ratchet;

    moby->opacity = D_L30_001DCEC8;
    pulse_period = vidcomic_vanishing_platform_pulse_period;
    pvars = *(VidcomicVanishingPlatformVars **)&moby->pvar;
    color = colour_lerp(vidcomic_vanishing_platform_pulse_color_a, vidcomic_vanishing_platform_pulse_color_b,
                      fast_cos(angle_wrap_front((f32)(frame_counter % pulse_period) * 6.2831855f / (f32)pulse_period)) * 0.5f + 0.5f);
    moby_set_colour(moby, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            if (moby->oclass == 0x1AED) {
                moby_play_sound(0, 0, moby);
            }
            pvars->timer = pvars->timer3;
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= *(u16 *)&((struct Moby *)*(u8 **)&moby->pclass)->anim_time & 0x1000;
            moby->collision = *(s32 *)&((struct Moby *)*(u8 **)&moby->pclass)->position.x;
        }
        pvars->progress = progress_ease_in(pvars->timer3 - pvars->timer, pvars->timer3, 0.0f);
        pvars->scale2 = pvars->scale = 1.0f - pvars->progress;
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 4, -1);
        } else {
            if (pvars->timer == pvars->timer3 - 1) {
                vidcomic_swirl_emitter.x = pvars->timer + vidcomic_swirl_life_margin;
                vidcomic_swirl_emitter.y = pvars->timer + vidcomic_swirl_life_margin;
                particle_emitter_update(&vidcomic_swirl_emitter, moby);
            }
            draw_callback_add(vidcomic_platform_glow_draw, moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->timer3;
            if (moby->oclass == 0x1AED) {
                moby_play_sound(1, 0, moby);
            }
        }
        scale = progress_ease_in(pvars->timer3 - pvars->timer, pvars->timer3, 0.0f);
        pvars->progress = scale;
        pvars->scale = scale;
        pvars->scale2 = scale;
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 3, -1);
        } else {
            if (pvars->timer == pvars->timer3 - 1) {
                vidcomic_swirl_emitter.x = pvars->timer + vidcomic_swirl_life_margin;
                vidcomic_swirl_emitter.y = pvars->timer + vidcomic_swirl_life_margin;
                particle_emitter_update(&vidcomic_swirl_emitter, moby);
            }
            draw_callback_add(vidcomic_platform_glow_draw, moby);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            pvars->scale = 0.0f;
            pvars->timer = pvars->timer2;
            pvars->scale2 = 0.0f;
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        pvars->progress = progress_ease_in(pvars->timer2 - pvars->timer, pvars->timer2, 0.0f);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->scale = 1.0f;
            pvars->scale2 = 1.0f;
        }
        ratchet = &hero;
        if (ratchet->air_frames == 0 && (void *)ratchet->ground_moby == moby) {
            if (moby->oclass == 0x1AED) {
                moby_play_sound(2, 0, moby);
            }
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->timer22;
        }
        pvars->progress = progress_ease_in(pvars->timer22 - pvars->timer, pvars->timer22, 0.0f);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L30_00344610 */
