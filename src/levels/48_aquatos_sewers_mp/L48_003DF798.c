#include "common.h"

/* localdecomp:start func_L48_003DF798 */
#include "vu0.h"
typedef struct { f32 x, y; } F2_3DF798;
typedef struct {
    u8 p0[0x10]; s32 w10; s32 layer_count; f32 cell_size; u8 p1C[4]; f32 base_height; f32 f24; u8 p28[4]; f32 height;
    f32 bob_amplitude; s32 w34; u8 p38[8]; f32 scroll_speed; f32 swirl_radius; f32 swirl_rate; f32 swirl_angle; u8 p50[0x10]; vu0_v4 last_camera_pos;
} S_3DF798;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; S_3DF798 *p68; } M_3DF798;
extern s32 D_L48_00275A00[];
extern vu0_v4 D_L48_00249B40;
extern F2_3DF798 D_L48_00249310[1];
extern F2_3DF798 D_L48_002469F0[1];
__asm__(".extern D_L48_002469F0, 8");
extern F2_3DF798 D_L48_002469D0[1];
__asm__(".extern D_L48_002469D0, 8");
extern f32 D_L48_002469C0[2];
__asm__(".extern D_L48_002469C0, 8");
extern f32 D_L48_002469B0[2];
__asm__(".extern D_L48_002469B0, 8");
extern s32 D_L48_0024112C;
extern f32 D_L48_0024119C;
extern void func_L48_003E05D0(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_00327C70(f32 *, f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_L02_00327CC0(void *);
extern void func_L01_004048D0(void *, void *);
extern void func_L01_00404808(void *, void *);
extern void func_L48_003DFAD0();
/* water_plane_update_sewers: update of the sewers' water plane (the same code as the campaign levels' water surface): hooks it on the first frame (water_plane_init_sewers), eases the scroll offsets of its layers (D_L48_00249310) with the camera's movement and a drift,
 * bobs the height (+0x2C) with a sine of the frame counter and queues water_plane_draw_sewers as a draw callback (the third list when func_L02_00327CC0 says so).
 * @param moby the plane */
void func_L48_003DF798(M_3DF798 *moby) {
    S_3DF798 *pvars = moby->p68;
    vu0_v4 camera_delta;
    vu0_v4 shift;
    F2_3DF798 *scroll_speeds;
    f32 *layer_scales;
    s32 layer;
    f32 cell_size;
    if (moby->b20 == 0) func_L48_003E05D0(moby, pvars);
    if (D_L48_00275A00[0] != pvars->w34) return;
    cell_size = pvars->cell_size;
    vec_sub_ba(&camera_delta, &D_L48_00249B40, &pvars->last_camera_pos);
    pvars->last_camera_pos = D_L48_00249B40;
    if (!(pvars->f24 < D_L48_00249B40.z)) return;
    if (pvars->w10 != 0 && pvars->layer_count >= 3) {
        scroll_speeds = D_L48_002469F0;
        layer_scales = D_L48_002469C0;
    } else {
        scroll_speeds = D_L48_002469D0;
        layer_scales = D_L48_002469B0;
    }
    for (layer = 0; layer < pvars->layer_count; layer++) {
        func_0038CE20(&shift, &camera_delta, (layer_scales[layer] * 1.5f) / (cell_size * 5.0f));
        func_L02_00327C70(&D_L48_00249310[layer].x, shift.x, shift.y);
    }
    pvars->height = pvars->base_height + func_0038D0B0((f32)(D_L48_0024112C % 360) * 0.017444445f - 3.14f) * pvars->bob_amplitude;
    for (layer = 0; layer < pvars->layer_count; layer++, scroll_speeds++) {
        f32 t = D_L48_0024119C * pvars->scroll_speed;
        func_L02_00327C70(&D_L48_00249310[layer].x, scroll_speeds->x * t, scroll_speeds->y * t);
        if (pvars->swirl_radius != 0.0f) {
            f32 x;
            pvars->swirl_angle = func_0038DAB8(pvars->swirl_angle, pvars->swirl_rate);
            t = pvars->swirl_angle;
            if (layer & 1) t = -t;
            x = scroll_speeds->x * pvars->swirl_radius * func_0038D098(t);
            func_L02_00327C70(&D_L48_00249310[layer].x, x, scroll_speeds->y * pvars->swirl_radius * func_0038D0B0(t));
        }
    }
    if (func_L02_00327CC0(pvars)) func_L01_004048D0(func_L48_003DFAD0, moby);
    else func_L01_00404808(func_L48_003DFAD0, moby);
}
/* localdecomp:end func_L48_003DF798 */
