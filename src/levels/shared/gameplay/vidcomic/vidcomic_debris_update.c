#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L31_003ABC08 */
/* Ps2EeAs only uses $gp for these if it knows their size before the use. */
__asm__(".extern D_L31_001DEAB8, 4");
__asm__(".extern D_L31_001DEACC, 4");
__asm__(".extern D_L31_001DEAD0, 4");
__asm__(".extern D_L31_001DEAE0, 4");
__asm__(".extern D_L31_001DEAE4, 4");
__asm__(".extern D_L31_001DEAE8, 4");
extern s32 vidcomic_debris_fade_frames;
extern s32 vidcomic_debris_dust_max_life;
extern s32 vidcomic_debris_dust_min_life;
extern f32 vidcomic_debris_dust_rate;
extern s32 vidcomic_debris_dust_texture;
extern s32 vidcomic_debris_dust_emitter_ready;
extern u8 vidcomic_debris_dust_emitter[] __attribute__((section(".sdata")));
extern void vidcomic_debris_fly(u8 *);
extern void vidcomic_debris_particle_update(u8 *, u8 *);
extern s32 moby_state_entered(u8 *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, u8 *);
/* L36_003A7F38.c declares it (f32, u8 *, s32, s32, s32, void *): the same registers; this order gives retail's argument loads */
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern f32 progress_ease_in(s32 a0, s32 a1, f32 f);
extern s32 timer_tick(u8 *);
extern void moby_remove(void *);
extern void particle_emitter_update(u8 *, u8 *);

/* Update of a falling lump of debris: flies until it lands, then does area damage, starts the
   dust emitter and fades out before removing itself. */
void vidcomic_debris_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 state = moby[0x20];

    switch (state) {
    case 0:
        vidcomic_debris_fly(moby);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (*(s32 *)(vars + 0x10) > 0) {
                ball_damage_pushed(moby, moby + 0x10, 1, 0, 1, 0, *(f32 *)(vars + 0x24), (f32)*(s32 *)(vars + 0x10), 1.0f);
            }
            if (*(s16 *)(moby + 0xAA) == 0x1B1D) {
                moby_play_sound(0, 0, moby);
            }
            if (vidcomic_debris_dust_emitter_ready == 0) {
                particle_emitter_init(vidcomic_debris_dust_emitter, vidcomic_debris_dust_max_life, vidcomic_debris_dust_min_life, vidcomic_debris_dust_rate, vidcomic_debris_dust_texture, (void *)vidcomic_debris_particle_update);
                vidcomic_debris_dust_emitter_ready = state;
            }
            *(s32 *)(vars + 0x14) = vidcomic_debris_fade_frames;
        }
        moby[0x23] = (s32)(progress_ease_in(vidcomic_debris_fade_frames - *(s32 *)(vars + 0x14), vidcomic_debris_fade_frames, 0.0f) * 128.0f);
        if (timer_tick(vars + 0x14) != 0) {
            moby_remove(moby);
        } else {
            particle_emitter_update(vidcomic_debris_dust_emitter, moby);
        }
        break;
    }
}
/* localdecomp:end func_L31_003ABC08 */

/* localdecomp:start func_L31_003ABD70 */
__asm__(".extern D_L31_001DEABC, 4");
__asm__(".extern D_L31_001DEAC0, 4");
__asm__(".extern D_L31_001DEAC4, 4");
__asm__(".extern D_L31_001DEAC8, 4");
__asm__(".extern D_L31_001DEAD4, 4");
__asm__(".extern D_L31_001DEAD8, 4");
__asm__(".extern D_L31_001DEADC, 4");
extern f32 vidcomic_debris_dust_scatter_radius;
extern s32 vidcomic_debris_dust_color_start;
extern s32 vidcomic_debris_dust_color_end;
extern f32 vidcomic_debris_dust_z_accel;
extern f32 vidcomic_debris_dust_roll_rate;
extern f32 vidcomic_debris_dust_size_start;
extern f32 vidcomic_debris_dust_size_end;
typedef struct { u8 pad0[3]; u8 b3; s32 c4; u8 b8; u8 pad9; s16 tA; f32 xC; f32 v10[4]; } VidcomicDebrisDustParticle;
typedef struct { u8 *m; s32 x4; s16 x8; u16 xA; u16 xC; u16 xE; f32 x10; } VidcomicDebrisDustData;
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);

/* Particle callback of the debris dust emitter: on a particle's first frame it scatters it
   around the emitting moby; every frame it moves it vertically and updates its color, alpha and
   size over its life. */
void vidcomic_debris_particle_update(u8 *particle, u8 *emitter) {
    VidcomicDebrisDustParticle *part = (VidcomicDebrisDustParticle *)particle;
    VidcomicDebrisDustData *emit = (VidcomicDebrisDustData *)emitter;
    u8 *anchor;
    s32 count;
    f32 angle;
    f32 distance;
    f32 start_alpha;
    f32 end_alpha;

    if (emit == 0) {
        return;
    }
    do {
        anchor = emit->m;
    } while (0);
    count = emit->x4;
    if (anchor == 0 || count == 0) {
        return;
    }
    if (emit->xA & 1) {
        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        distance = rand_range(0.0f, 1.0f) * vidcomic_debris_dust_scatter_radius * *(f32 *)(anchor + 0xC) * 0.0009765625f;
        *(u128_t *)part->v10 = *(u128_t *)(anchor + 0x10);
        part->v10[0] += distance * fast_cos(angle);
        part->v10[2] += distance * fast_sin(angle);
        part->v10[1] += distance * rand_range(-0.5f, 0.5f);
    }
    emit->x10 += vidcomic_debris_dust_z_accel;
    part->v10[2] += emit->x10;
    part->c4 = colour_lerp(vidcomic_debris_dust_color_start, vidcomic_debris_dust_color_end, progress_ease_in(part->tA, emit->x8, 0.0f));
    start_alpha = (f32)(emit->xE & 0xFF);
    end_alpha = start_alpha + vidcomic_debris_dust_roll_rate * (f32)emit->x8 * (f32)(emit->xE >> 8) * 0.00390625f;
    part->b8 = lerp(start_alpha, end_alpha, progress_ease_in(part->tA, emit->x8, 0.0f));
    part->xC = lerp(vidcomic_debris_dust_size_start, vidcomic_debris_dust_size_end, progress_ease_in(part->tA, emit->x8, 0.0f));
}
/* localdecomp:end func_L31_003ABD70 */
