#include "common.h"
#include "names/levels/data_48.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_48.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L48_003DF798 */
#include "vu0.h"
typedef struct { f32 x, y; } SewerWaterScrollUpdate;
typedef struct {
    u8 p0[0x10]; s32 w10; s32 layer_count; f32 cell_size; u8 p1C[4]; f32 base_height; f32 f24; u8 p28[4]; f32 height;
    f32 bob_amplitude; s32 w34; u8 p38[8]; f32 scroll_speed; f32 swirl_radius; f32 swirl_rate; f32 swirl_angle; u8 p50[0x10]; vu0_v4 last_camera_pos;
} SewerWaterUpdateVars;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; SewerWaterUpdateVars *p68; } SewerWaterUpdateMoby;
extern s32 current_chunk[];
extern vu0_v4 camera_position;
extern SewerWaterScrollUpdate water_plane_scroll_offsets[1];
extern SewerWaterScrollUpdate water_plane_scroll_speeds_paired_sewers[1];
__asm__(".extern D_L48_002469F0, 8");
extern SewerWaterScrollUpdate water_plane_scroll_speeds_sewers[1];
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
/* water_plane_update_sewers: update of the sewers' water plane (the same code as the campaign levels' water surface): hooks it on the first frame (water_plane_init_sewers), eases the scroll offsets of its layers (`water_plane_scroll_offsets`) with the camera's movement and a drift,
 * bobs the height (+0x2C) with a sine of the frame counter and queues water_plane_draw_sewers as a draw callback (the third list when `layered_water_uses_list3` says so).
 * @param moby the plane */
void water_plane_update_sewers(SewerWaterUpdateMoby *moby) {
    SewerWaterUpdateVars *pvars = moby->p68;
    vu0_v4 camera_delta;
    vu0_v4 shift;
    SewerWaterScrollUpdate *scroll_speeds;
    f32 *layer_scales;
    s32 layer;
    f32 cell_size;
    if (moby->b20 == 0) water_plane_init_sewers(moby, pvars);
    if (current_chunk[0] != pvars->w34) return;
    cell_size = pvars->cell_size;
    vec_sub_ba(&camera_delta, &camera_position, &pvars->last_camera_pos);
    pvars->last_camera_pos = camera_position;
    if (!(pvars->f24 < camera_position.z)) return;
    if (pvars->w10 != 0 && pvars->layer_count >= 3) {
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
