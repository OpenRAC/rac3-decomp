#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `splitter_large_visuals`. Constants changed from PAL to NTSC-U: 0.153589 ->
 * 0.127991.
 */
/* localdecomp:start func_L08_0039AD30 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void triple_beam_joint_glows_draw(void);
extern void draw_callback2_add(void *, void *);
extern void joint_layer_target_scale_by_flag_us(void *, f32, void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern void text_fit_scale_forward_us(void *);
extern u8 D_L08_001E1D40_0039AD30[];
__asm__(".extern D_L08_001E1D40_0039AD30, 16");

/* Per-frame update: drives the moby's joints, ages it, queues `triple_beam_joint_glows_draw` as draw callback,
 * moves toward a target by `joint_layer_target_scale_by_flag_us`, and sets state 0x16 when within 24 units of a point;
 * also pulses its colour. */
void splitter_large_visuals_us(struct Moby *moby) {
    struct SplitterLargeVars *v17;
    f32 f;
    f32 r;
    u16 t;

    v17 = moby->pvar;
    text_fit_scale_forward_us(&v17->timer_2D0);
    t = moby->state_time;
    if (t <= 0xFFFE) {
        moby->state_time = t + 1;
    }
    if (moby->in_view != 0) {
        draw_callback2_add(triple_beam_joint_glows_draw, moby);
    }
    joint_layer_target_scale_by_flag_us(moby, 2.5f, v17->scale, 1, 1);
    if (moby->in_view != 0) {
        f = vec_distance_squared(D_L08_001E1D40_0039AD30, &moby->position);
        if (f < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    r = angle_add_us(v17->phase, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME);
    v17->phase = r;
    r = fast_sin_us(r);
    moby->glow_color = colour_lerp_us((r + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L08_0039AD30 */
