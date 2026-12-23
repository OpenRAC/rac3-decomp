#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B41E8 */
void math_lerp_vec4(void *, void *, void *, f32);

/* Writes the point of the projectile's arc at *progress: a straight line from start to end plus
   a parabolic rise in y and z. If *progress is closer than min_step to previous_t it is first
   pushed that far away, clamped to 0..1. */
void lobbed_bomb_arc_point(void *moby, void *out_pos, f32 previous_t, f32 min_step, f32 *progress) {
    u8 *pvars;
    u128_t start;
    u128_t end;
    f32 t;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (fabs_asm(*progress - previous_t) < min_step) {
        if (*progress < previous_t) {
            t = previous_t - min_step;
        } else {
            t = previous_t + min_step;
        }
        *progress = t;
        if (1.0f < t) {
            *progress = 1.0f;
        } else if (t < 0.0f) {
            *progress = 0.0f;
        }
    }
    start = *(u128_t *)pvars;
    end = *(u128_t *)(pvars + 0x10);
    math_lerp_vec4(out_pos, &start, &end, *progress);
    *(f32 *)((u8 *)out_pos + 4) = *(f32 *)((u8 *)out_pos + 4) + *(f32 *)(pvars + 0x30) * 4.0f * *progress * (1.0f - *progress);
    *(f32 *)((u8 *)out_pos + 8) = *(f32 *)((u8 *)out_pos + 8) + *(f32 *)(pvars + 0x30) * 8.0f * *progress * (1.0f - *progress);
}
/* localdecomp:end func_L32_003B41E8 */

/* localdecomp:start func_L32_003B4310 */
extern f32 lobbed_bomb_trail_length;
extern s32 lobbed_bomb_emitters_ready;
extern s32 lobbed_bomb_trail_blend;
extern s32 lobbed_bomb_trail_particle_max_life;
extern s32 lobbed_bomb_trail_particle_min_life;
extern f32 lobbed_bomb_trail_particle_rate;
extern s32 lobbed_bomb_trail_particle_texture;
extern s32 lobbed_bomb_burst_blend;
extern s32 lobbed_bomb_burst_max_life;
extern s32 lobbed_bomb_burst_min_life;
extern f32 lobbed_bomb_burst_rate;
extern s32 lobbed_bomb_burst_texture;
extern u8 lobbed_bomb_trail_emitter[] __attribute__((section(".sdata")));
extern u8 lobbed_bomb_burst_emitter[] __attribute__((section(".sdata")));
extern s32 rand_int(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void lobbed_bomb_trail_particle_update(u8 *, u8 *);
extern void lobbed_bomb_burst_particle_update(u8 *, u8 *);

/* Initializes the projectile: resets progress and spin, picks one of two colors at random, hides
   and silences the moby, and sets up the two shared particle emitters the first time. */
void lobbed_bomb_init(u8 *moby) {
    f32 trail_time = lobbed_bomb_trail_length;
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x34) = 0;
    *(f32 *)(pvars + 0x3C) = trail_time;
    *(s32 *)(pvars + 0x40) = rand_int(0, 1);
    *(s32 *)(pvars + 0x44) = 0;
    *(s32 *)(pvars + 0x48) = 0;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    if (lobbed_bomb_emitters_ready == 0) {
        lobbed_bomb_emitters_ready = 1;
        particle_emitter_init(lobbed_bomb_trail_emitter, lobbed_bomb_trail_particle_max_life, lobbed_bomb_trail_particle_min_life, lobbed_bomb_trail_particle_rate, lobbed_bomb_trail_particle_texture, (void *)lobbed_bomb_trail_particle_update);
        *(s32 *)(lobbed_bomb_trail_emitter + 0x10) = lobbed_bomb_trail_blend;
        particle_emitter_init(lobbed_bomb_burst_emitter, lobbed_bomb_burst_max_life, lobbed_bomb_burst_min_life, lobbed_bomb_burst_rate, lobbed_bomb_burst_texture, (void *)lobbed_bomb_burst_particle_update);
        *(s32 *)(lobbed_bomb_burst_emitter + 0x10) = lobbed_bomb_burst_blend;
    }
}
/* localdecomp:end func_L32_003B4310 */
