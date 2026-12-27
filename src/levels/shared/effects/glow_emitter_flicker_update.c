#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L03_00411C40 */
extern s32 phoenix_scene_frame[];
extern s32 glow_emitter_burst_frames;
__asm__(".extern D_L03_001D6C88, 4");
extern s32 glow_emitter_burst_odds;
__asm__(".extern D_L03_001D6C8C, 4");
extern void get_moby_color(struct Moby *, s32 *, s32 *, s32 *);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern void vec_jitter(void *, f32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Per-frame look of a glowing emitter: tints the moby (brighter on alternate frames), flickers
   the size of its matrix in random bursts, and spawns a short ray particle rising from it. */
void glow_emitter_flicker_update(struct Moby *moby, s32 life, s32 color, s32 end_color) {
    GlowEmitterSettings cfg;
    vu0_v4 pos;
    vu0_v4 velocity;
    s32 r;
    s32 g;
    s32 b;
    f32 rise;

    cfg.unk_00 = 0x64;
    cfg.unk_02 = 0x64;
    cfg.unk_04 = 0.5f;
    cfg.unk_08 = 0.01f;
    cfg.unk_0C = 0.1f;
    cfg.unk_10 = 0.05f;
    moby->mode_flags |= 0x2000;
    moby->opacity = 0x23;
    get_moby_color(moby, &r, &g, &b);
    if (!(phoenix_scene_frame[0] & 1)) {
        b += 0x35;
        g += 0x15;
    }
    moby_set_colour(moby, r, g, b);
    if (glow_emitter_burst_frames > 0) {
        vec_set_length(moby->matrix, moby->matrix, rand_range(0.96f, 1.04f));
        vec_set_length(&moby->matrix[1], &moby->matrix[1], rand_range(0.96f, 1.04f));
        glow_emitter_burst_frames = glow_emitter_burst_frames - 1;
    } else if (rand_below(glow_emitter_burst_odds) == 0) {
        glow_emitter_burst_frames = rand_below(0x1E) + 0x14;
    }
    pos = *(vu0_v4 *)&moby->position;
    vec_jitter(&pos, 0.9f);
    qzero(&velocity);
    rise = rand_range(0.020000001f, 0.040000003f);
    velocity.z = rise;
    particle_spawn_moving_ray(&pos, &velocity, life, cfg.unk_08, 1.0f, cfg.unk_04, 1.0f, color, end_color, life, 0);
}
/* localdecomp:end func_L03_00411C40 */
