#include "common.h"
#include "names/levels/data_48.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_48.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L48_003DF798 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 layer_count;
    /* 0x18 */ f32 cell_size;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 base_height;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 height;
    /* 0x30 */ f32 bob_amplitude;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ f32 scroll_speed;
    /* 0x44 */ f32 swirl_radius;
    /* 0x48 */ f32 swirl_rate;
    /* 0x4C */ f32 swirl_angle;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ vu0_v4 last_camera_pos;
} SewerWaterUpdateVars;
extern s32 current_chunk[];
extern vu0_v4 camera_position;
extern struct WaterPlaneScrollOffsets water_plane_scroll_offsets[1];
extern struct WaterPlaneScrollOffsets water_plane_scroll_speeds_paired_sewers[1];
__asm__(".extern D_L48_002469F0, 8");
extern struct WaterPlaneScrollOffsets water_plane_scroll_speeds_sewers[1];
__asm__(".extern D_L48_002469D0, 8");
extern f32 water_plane_uv_scales_paired_sewers[2];
__asm__(".extern D_L48_002469C0, 8");
extern f32 water_plane_uv_scales_sewers[2];
__asm__(".extern D_L48_002469B0, 8");
extern s32 frame_counter;
extern f32 frame_time_step_sewers;
extern void water_plane_init_sewers(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void uv_offset_scroll(f32 *, f32, f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern s32 layered_water_uses_list3(void *);
extern void draw_callback3_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void water_plane_draw_sewers();
/*
 * Update of the sewers' water plane (the same code as the campaign levels' water surface): hooks
 * it on the first frame (water_plane_init_sewers), eases the scroll offsets of its layers
 * (`water_plane_scroll_offsets`) with the camera's movement and a drift, bobs the height with a
 * sine of the frame counter and queues water_plane_draw_sewers as a draw callback (the third list
 * when `layered_water_uses_list3` says so).
 * @param moby the plane.
 */
void water_plane_update_sewers(struct Moby *moby) {
    SewerWaterUpdateVars *pvars = moby->pvar;
    vu0_v4 camera_delta;
    vu0_v4 shift;
    struct WaterPlaneScrollOffsets *scroll_speeds;
    f32 *layer_scales;
    s32 layer;
    f32 cell_size;
    if (moby->state == 0) water_plane_init_sewers(moby, pvars);
    if (current_chunk[0] != pvars->unk_34) return;
    cell_size = pvars->cell_size;
    vec_sub_ba(&camera_delta, &camera_position, &pvars->last_camera_pos);
    pvars->last_camera_pos = camera_position;
    if (!(pvars->unk_24 < camera_position.z)) return;
    if (pvars->unk_10 != 0 && pvars->layer_count >= 3) {
        scroll_speeds = water_plane_scroll_speeds_paired_sewers;
        layer_scales = water_plane_uv_scales_paired_sewers;
    } else {
        scroll_speeds = water_plane_scroll_speeds_sewers;
        layer_scales = water_plane_uv_scales_sewers;
    }
    for (layer = 0; layer < pvars->layer_count; layer++) {
        vec_scale(&shift, &camera_delta, (layer_scales[layer] * 1.5f) / (cell_size * 5.0f));
        uv_offset_scroll(&water_plane_scroll_offsets[layer].x, shift.x, shift.y);
    }
    pvars->height = pvars->base_height + fast_sin((f32)(frame_counter % 360) * 0.017444445f - 3.14f) * pvars->bob_amplitude;
    for (layer = 0; layer < pvars->layer_count; layer++, scroll_speeds++) {
        f32 t = frame_time_step_sewers * pvars->scroll_speed;
        uv_offset_scroll(&water_plane_scroll_offsets[layer].x, scroll_speeds->x * t, scroll_speeds->y * t);
        if (pvars->swirl_radius != 0.0f) {
            f32 x;
            pvars->swirl_angle = angle_add(pvars->swirl_angle, pvars->swirl_rate);
            t = pvars->swirl_angle;
            if (layer & 1) t = -t;
            x = scroll_speeds->x * pvars->swirl_radius * fast_cos(t);
            uv_offset_scroll(&water_plane_scroll_offsets[layer].x, x, scroll_speeds->y * pvars->swirl_radius * fast_sin(t));
        }
    }
    if (layered_water_uses_list3(pvars)) draw_callback3_add(water_plane_draw_sewers, moby);
    else draw_callback2_add(water_plane_draw_sewers, moby);
}
/* localdecomp:end func_L48_003DF798 */
