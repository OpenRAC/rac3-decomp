#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l08_001e1d40.h"

/* localdecomp:start func_L08_0039C760 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void triple_beam_joint_glows_draw(void);
extern void draw_callback2_add(void *, void *);
extern void joint_layer_target_scale_by_flag(void *, f32, void *, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void timer_tick(void *);
extern u8 camera_position[];
__asm__(".extern D_L08_001E1D40, 16");

/* Per-frame visuals of the large splitting enemy: ticks its timers, queues its draw callback and
   ground probe when visible, drives a joint layer and pulses its glow color. */
void splitter_large_visuals(void *moby) {
    u8 *pvars;
    f32 distance_sq;
    f32 phase;
    u16 frames;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    timer_tick(pvars + 0x2D0);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames <= 0xFFFE) {
        *(u16 *)((u8 *)moby + 0x96) = frames + 1;
    }
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        draw_callback2_add((void *) triple_beam_joint_glows_draw, moby);
    }
    joint_layer_target_scale_by_flag(moby, 2.5f, pvars + 0x240, 1, 1);
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        distance_sq = vec_distance_squared(camera_position, (u8 *)moby + 0x10);
        if (distance_sq < 576.0f) {
            moby_ground_probe(moby);
            *(u8 *)((u8 *)moby + 0x6F) = 0x16;
        }
    }
    phase = angle_add(*(f32 *)(pvars + 0x31C), 0.15358898f);
    *(f32 *)(pvars + 0x31C) = phase;
    phase = fast_sin(phase);
    *(s32 *)((u8 *)moby + 0x78) = colour_lerp((phase + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L08_0039C760 */
