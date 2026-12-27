#include "common.h"
#include "names/levels/level_16.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003E91B0 */
extern void axis_beam_draw(void *a0, void *a1, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, s32 a2, s32 a3, u8 a4, u8 a5, s32 a6);
__asm__(".extern D_L16_001DF644, 4");
extern f32 beam_burst_scroll_speed;
__asm__(".extern D_L16_001DF648, 1");
extern u8 beam_burst_outer_alpha_a;
__asm__(".extern D_L16_001DF649, 1");
extern u8 beam_burst_outer_alpha_b;
__asm__(".extern D_L16_001DF64A, 1");
extern u8 beam_burst_inner_alpha_a;
__asm__(".extern D_L16_001DF64B, 1");
extern u8 beam_burst_inner_alpha_b;
__asm__(".extern D_L16_001DF64C, 4");
extern s32 beam_burst_outer_texture;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 beam_width;
} BeamBurstDrawSteadyPoint;


/* Draws the two layers of a steady beam at a point and scrolls its texture offset downward,
   wrapping from -10 back to 10. */
void beam_burst_draw_steady(struct Moby *moby, BeamBurstDrawSteadyPoint *point, f32 *tex_offset) {
    struct BeamBurstVars *pvars = moby->pvar;

    *tex_offset -= beam_burst_scroll_speed;
    if (*tex_offset <= -10.0f) {
        *tex_offset = 10.0f;
    }
    axis_beam_draw(point, &pvars->axis, 0.0f, point->beam_width, 1.0f, pvars->length, *tex_offset, 0x3ED8FF, 0x446876,
                      beam_burst_outer_alpha_a, beam_burst_outer_alpha_b, beam_burst_outer_texture);
    axis_beam_draw(point, &pvars->axis, 1.0f, point->beam_width, 1.0f, pvars->length, *tex_offset * 3.0f, 0x54AB, 0x9099,
                      beam_burst_inner_alpha_a, beam_burst_inner_alpha_b, pvars->texture);
}
/* localdecomp:end func_L16_003E91B0 */
