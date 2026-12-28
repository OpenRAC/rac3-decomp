#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0037E2E8 */
#include "vu0.h"
__asm__(".extern D_L01_001DDB74, 4");
__asm__(".extern D_L01_001DDB68, 4");
__asm__(".extern D_L01_001DDB6C, 4");
__asm__(".extern D_L01_001DDB70, 4");

extern f32 flux_scope_ring_length __attribute__((section(".sdata")));
extern f32 flux_scope_ring_scale_x __attribute__((section(".data")));
extern f32 flux_scope_ring_scale_y __attribute__((section(".data")));
extern f32 flux_scope_ring_scroll_0;
extern f32 flux_scope_ring_scroll_1;
extern f32 flux_scope_ring_scroll_2;
extern s32 flux_scope_ring_timer __attribute__((section(".data")));
extern s32 flux_scope_ring_texture_0 __attribute__((section(".sdata")));
extern s32 flux_scope_ring_texture_1 __attribute__((section(".sdata")));
extern s32 flux_scope_ring_texture_2 __attribute__((section(".sdata")));
/* Draw callback for the Flux Rifle beam from V4: draws scrolling rings from the beam's start
   point, turned towards where the beam is now, with their alpha taken from the ring timer. */
void flux_scope_beam_rings(struct Moby *beam) {
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void matrix_from_angles(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void fx_ring_fan(void *, s32, u32, s32, s32, f32);
    vu0_v4 frame[4];
    vu0_v4 base;
    vu0_v4 direction;
    vu0_v4 angles;
    vu0_v4 offset;
    struct FluxScopeBeamVars *pvars = beam->pvar;
    u32 ring_color, outer_color, dim_color;
    base = pvars->unk_20;
    vec_sub_ab(&direction, &beam->position, &pvars->unk_20);
    vec_set_length(&direction, &direction, 1.0f);
    angles.x = 0.0f;
    angles.y = -fast_atan2(vec_length_xy(&direction), direction.z) + -DEG_TO_RAD(90.0f);
    angles.z = fast_atan2(direction.x, direction.y);
    angles.w = 1.0f;
    matrix_from_angles(frame, &angles);
    offset = direction;
    vec_scale(&offset, &offset, flux_scope_ring_length);
    vec_add_ab(&base, &base, &offset);
    frame[3] = base;
    vec_scale(&frame[0], &frame[0], flux_scope_ring_scale_x);
    vec_scale(&frame[1], &frame[1], flux_scope_ring_scale_y);
    vec_scale(&frame[2], &frame[2], flux_scope_ring_length);
    flux_scope_ring_scroll_0 += 0.15f;
    if (flux_scope_ring_scroll_0 >= 7.0f) flux_scope_ring_scroll_0 -= 7.0f;
    flux_scope_ring_scroll_1 += 0.1f;
    if (flux_scope_ring_scroll_1 >= 7.0f) flux_scope_ring_scroll_1 -= 7.0f;
    flux_scope_ring_scroll_2 += 0.05f;
    if (flux_scope_ring_scroll_2 >= 7.0f) flux_scope_ring_scroll_2 -= 7.0f;
    ring_color = (flux_scope_ring_timer << 24) | 0x204080;
    dim_color = (flux_scope_ring_timer << 24) | 0x104080;
    outer_color = (flux_scope_ring_timer << 24) | 0x80C4FF;
    vec_rotate_axis(&frame[0], &frame[0], &frame[2], DEG_TO_RAD(45.0f));
    vec_rotate_axis(&frame[1], &frame[1], &frame[2], DEG_TO_RAD(45.0f));
    fx_ring_fan(frame, flux_scope_ring_texture_0, ring_color, 8, 1, flux_scope_ring_scroll_0);
    vec_rotate_axis(&frame[0], &frame[0], &frame[2], -DEG_TO_RAD(90.0f));
    vec_rotate_axis(&frame[1], &frame[1], &frame[2], -DEG_TO_RAD(90.0f));
    fx_ring_fan(frame, flux_scope_ring_texture_1, dim_color, 8, 1, flux_scope_ring_scroll_1);
    fx_ring_fan(frame, flux_scope_ring_texture_2, ring_color, 8, 1, flux_scope_ring_scroll_2);
    vec_scale(&frame[0], &frame[0], 1.1f);
    vec_scale(&frame[1], &frame[1], 1.1f);
    fx_ring_fan(frame, 10, outer_color, 6, 1, flux_scope_ring_scroll_0);
}
/* localdecomp:end func_L01_0037E2E8 */
