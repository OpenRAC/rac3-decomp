#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L03_0040EB30 */
extern struct {
    u8 p0[0x34];
    s32 w34;
} phoenix_playing_scene_us;
extern s32 glow_emitter_burst_frames_us;
__asm__(".extern D_L03_001D6C88, 4");
extern s32 glow_emitter_burst_odds_us;
__asm__(".extern D_L03_001D6C8C, 4");
extern void get_moby_color_us(struct GlowEmitterFlickerRecord *, s32 *, s32 *, s32 *);
extern void moby_set_colour(struct GlowEmitterFlickerRecord *, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_moving_ray(void *, void *, s32, s32, s32, f32, f32, f32, f32, s32, s32);

/* Sets up a glowing moby effect: tints its colour from get_moby_color, occasionally jitters the
 * scale of two vectors, and spawns a particle at a slightly jittered position with a small random
 * upward speed. */
void glow_emitter_flicker_update_us(struct GlowEmitterFlickerRecord *a0, s32 a1, s32 a2, s32 a3) {
    s32 r;
    s32 g;
    s32 b;
    GlowEmitterSettings cfg;
    f32 pos[4] __attribute__((aligned(16)));
    f32 zero[4] __attribute__((aligned(16)));
    f32 f;

    cfg.unk_00 = 0x64;
    cfg.unk_02 = 0x64;
    cfg.unk_04 = 0.5f;
    cfg.unk_08 = 0.01f;
    cfg.unk_0C = 0.1f;
    cfg.unk_10 = 0.05f;
    a0->unk_34 |= 0x2000;
    a0->unk_23 = 0x23;
    get_moby_color_us(a0, &r, &g, &b);
    if (!(phoenix_playing_scene_us.w34 & 1)) {
        b += 0x35;
        g += 0x15;
    }
    moby_set_colour(a0, r, g, b);
    if (glow_emitter_burst_frames_us > 0) {
        vec_set_length_us((u8 *)a0 + 0xC0, (u8 *)a0 + 0xC0, rand_range_us(0.96f, 1.04f));
        vec_set_length_us((u8 *)a0 + 0xD0, (u8 *)a0 + 0xD0, rand_range_us(0.96f, 1.04f));
        glow_emitter_burst_frames_us = glow_emitter_burst_frames_us - 1;
    } else if (rand_below_us(glow_emitter_burst_odds_us) == 0) {
        glow_emitter_burst_frames_us = rand_below_us(0x1E) + 0x14;
    }
    *(vu0_q *)pos = *(vu0_q *)&a0->unk_10;
    vec_jitter_us(pos, 0.9f);
    qzero(zero);
    f = rand_range_us(0.016666668f, 0.033333335f);
    zero[2] = f;
    particle_spawn_moving_ray(pos, zero, a1, a2, a3, cfg.unk_08, 1.0f, cfg.unk_04, 1.0f, a1, 0);
}
/* localdecomp:end func_L03_0040EB30 */

