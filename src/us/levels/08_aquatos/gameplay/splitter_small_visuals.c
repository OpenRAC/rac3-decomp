#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `splitter_small_visuals`. Constants changed from PAL to NTSC-U: 0.139626 ->
 * 0.116355.
 */
/* localdecomp:start func_L08_0039F1C0 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void draw_callback2_add(void *, void *);
extern void splitter_small_glows_draw(void);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern void text_fit_scale_forward_us(void *);
extern u8 D_L08_001E1D40_0039F1C0[];
__asm__(".extern D_L08_001E1D40_0039F1C0, 16");

/* Per-frame update for a moby: while visible, registers a draw callback and calls `moby_ground_probe`
 * when the hero is within range, pulses its colour with a sine, and bumps a saturating counter. */
void splitter_small_visuals_us(struct Moby *moby) {
    struct SplitterSmallVars *v17;
    f32 f;
    f32 r;
    u16 t;

    v17 = moby->pvar;
    if (moby->in_view != 0) {
        f = vec_distance_squared(D_L08_001E1D40_0039F1C0, &moby->position);
        if (f < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
        if (moby->in_view != 0) {
            draw_callback2_add(splitter_small_glows_draw, moby);
        }
    }
    r = angle_add_us(v17->phase, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
    v17->phase = r;
    r = fast_sin_us(r);
    moby->glow_color = colour_lerp_us((r + 1.0f) * 0.5f, 0x8000B0B0, 0x80004040);
    text_fit_scale_forward_us(&v17->timer_190);
    t = moby->state_time;
    if (t < 0xFFFF) {
        moby->state_time = t + 1;
    }
}
/* localdecomp:end func_L08_0039F1C0 */
