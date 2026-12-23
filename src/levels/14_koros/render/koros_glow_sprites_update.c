#include "common.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_003AD768 */
typedef struct {
    f32 f0;
    u8 *points;
    f32 *sizes;
    s32 count;
    f32 *p10;
    f32 *p14;
    s32 f18;
    s32 f1C;
    s32 f20;
} KorosGlowPvars;
extern void *particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void koros_glow_quads_draw(u8 *);
/* If the moby has flags set and byte +0x31 is non-zero, spawns a sprite at each of its emitter
   points and queues the quad draw. */
void koros_glow_sprites_update(u8 *moby) {
    KorosGlowPvars *pvars = *(KorosGlowPvars **)(moby + 0x68);
    s32 i;
    if (*(u16 *)(moby + 0x34) != 0) {
        if (moby[0x31] != 0) {
            for (i = 0; i < pvars->count; i++) {
                particle_spawn_on_moby(pvars->points + i * 16, (s32)moby, pvars->f20, -1, 0, 2, pvars->sizes[i] * 210000.0f, 0.2f, 0, -1, 1.0f, 0, 0);
            }
            draw_callback_add(koros_glow_quads_draw, moby);
        }
    }
}
/* localdecomp:end func_L14_003AD768 */

/* localdecomp:start func_L14_003AD850 */
typedef struct {
    f32 phase;
    u8 *points;
    u8 *p8;
    s32 count;
    f32 *p10;
    f32 *p14;
    s32 f18;
    s32 f1C;
} KorosGlowQuadPvars;
extern void fx_moby_quad(void *, void *, s32, s32, s32, s32, f32, f32, f32);
/* Draw callback: scrolls the texture phase down, wrapping by 8, and draws an effect quad on the
   moby at each emitter point. */
void koros_glow_quads_draw(u8 *moby) {
    KorosGlowQuadPvars *pvars = *(KorosGlowQuadPvars **)(moby + 0x68);
    s32 i;
    f32 phase = pvars->phase - 0.1f;
    pvars->phase = phase;
    if (phase <= -8.0f) {
        pvars->phase = phase + 8.0f;
    }
    for (i = 0; i < pvars->count; i++) {
        fx_moby_quad(moby, pvars->points + i * 16, 1, pvars->f18, pvars->f1C, 0x17, pvars->p14[i], pvars->p10[i], pvars->phase);
    }
}
/* localdecomp:end func_L14_003AD850 */
