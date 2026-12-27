#include "common.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "pvars/koros.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_003AD768 */
extern void *particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void koros_glow_quads_draw(struct Moby *);
/* If the moby has flags set and byte +0x31 is non-zero, spawns a sprite at each of its emitter
   points and queues the quad draw. */
void koros_glow_sprites_update(struct Moby *moby) {
    struct KorosGlowVars *pvars = moby->pvar;
    s32 i;
    if (moby->mode_flags != 0) {
        if (moby->in_view != 0) {
            for (i = 0; i < pvars->count; i++) {
                particle_spawn_on_moby((u8 *)pvars->points + i * 16, (s32)moby, pvars->near_color_20, -1, 0, 2, ((f32 *)pvars->sizes)[i] * 210000.0f, 0.2f, 0, -1, 1.0f, 0, 0);
            }
            draw_callback_add(koros_glow_quads_draw, moby);
        }
    }
}
/* localdecomp:end func_L14_003AD768 */

/* localdecomp:start func_L14_003AD850 */
extern void fx_moby_quad(void *, void *, s32, s32, s32, s32, f32, f32, f32);
/* Draw callback: scrolls the texture phase down, wrapping by 8, and draws an effect quad on the
   moby at each emitter point. */
void koros_glow_quads_draw(struct Moby *moby) {
    struct KorosGlowVars *pvars = moby->pvar;
    s32 i;
    f32 phase = pvars->phase - 0.1f;
    pvars->phase = phase;
    if (phase <= -8.0f) {
        pvars->phase = phase + 8.0f;
    }
    for (i = 0; i < pvars->count; i++) {
        fx_moby_quad(moby, (u8 *)pvars->points + i * 16, 1, pvars->near_color_18, pvars->far_color, 0x17, ((f32 *)pvars->unk_14)[i], ((f32 *)pvars->unk_10)[i], pvars->phase);
    }
}
/* localdecomp:end func_L14_003AD850 */
