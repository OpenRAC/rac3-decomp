#include "common.h"
#include "version.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00345BD0 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    f32 uv[8];
    u8 unk_70[0x88 - 0x70];
    unsigned long flags;
} VidcomicPlatformGlowQuad;
__asm__(".extern D_L30_001DCE90, 4");
extern f32 vidcomic_swirl_spread_scale;
__asm__(".extern D_L30_001DCED4, 4");
extern f32 vidcomic_platform_glow_camera_offset;
__asm__(".extern D_L30_001DCEC4, 4");
extern s32 vidcomic_platform_glow_color;
__asm__(".extern D_L30_001DCED0, 4");
extern s32 vidcomic_platform_glow_ripple_color;
extern vu0_v4 camera_position;
extern f32 vidcomic_platform_glow_grid_x[8] __attribute__((section(".sdata")));
extern f32 vidcomic_platform_glow_grid_z[8] __attribute__((section(".sdata")));
extern f32 vidcomic_platform_glow_grid_u[8][8];
extern f32 vidcomic_platform_glow_grid_v[8][8];
extern void platform_box_get(struct Moby *, vu0_v4 *, f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_set_corners_xz(VidcomicPlatformGlowQuad *, vu0_v4 *, s32, f32, f32, f32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void vidcomic_ripple_screen_uv(struct Moby *, vu0_v4 *, f32 *, f32 *, f32, f32, f32, f32);

/* Draw callback for a platform's glow: builds a rectangle around the platform facing the camera,
   draws it once with effect texture 0x3B and then as a 7 by 7 grid that resamples the screen
   with a ripple, probably a heat-haze or hologram distortion. */
void vidcomic_platform_glow_draw(struct Moby *moby) {
    struct VidcomicPlatformVars *pvars = moby->pvar;
    VidcomicPlatformGlowQuad quad;
    vu0_v4 center;
    vu0_v4 offset;
    vu0_v4 to_camera;
    vu0_v4 point;
    f32 half_width;
    f32 half_height;
    f32 progress;
    f32 scale;
    f32 extent;
    f32 quad_size;
    f32 ripple_scale;
    f32 left;
    f32 bottom;
    s32 i;
    s32 j;

    platform_box_get(moby, &offset, &half_width, &half_height);
    center = pvars->center;
    if (moby->state == 1) {
        progress = 1.0f - pvars->progress;
    } else {
        progress = pvars->progress;
    }
    scale = vidcomic_swirl_spread_scale * (1.0f - progress) + 1.0f;
    extent = sqrt_asm(half_width * half_width + half_height * half_height) * scale;
    ripple_scale = half_width * scale;
    vec_sub_ba(&to_camera, &camera_position, &center);
    vec_set_length(&to_camera, &to_camera, vidcomic_platform_glow_camera_offset);
    quad_size = extent + extent;
    vec_add_ab(&center, &center, &to_camera);
    fx_quad_set_corners_xz(&quad, &center, 0, quad_size, quad_size, 0.0f);
    fx_quad_setup(&quad, 0x3B, 1, 0x80);
    quad.flags = 0x800000004A;
    quad.c[3] = vidcomic_platform_glow_color;
    quad.c[2] = vidcomic_platform_glow_color;
    quad.c[1] = vidcomic_platform_glow_color;
    quad.c[0] = vidcomic_platform_glow_color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, -1, 2, 0x80);
    quad.flags = 0x8000000054;
    packet_set_gs_register(0x47, 0x53001);
#ifdef VERSION_KR
    quad_size = quad_size / 7.0f;
#endif
    left = center.x - extent;
    bottom = center.z - extent;
    for (i = 0; i < 8; i++) {
        f32 k = BY_VERSION(quad_size * ((f32)i / 7.0f), quad_size * ((f32)i / 7.0f), quad_size * (f32)i);
        vidcomic_platform_glow_grid_x[i] = left + k;
        vidcomic_platform_glow_grid_z[i] = bottom + k;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            point.x = vidcomic_platform_glow_grid_x[i];
            point.y = center.y;
            point.z = vidcomic_platform_glow_grid_z[j];
            point.w = 1.0f;
            vidcomic_ripple_screen_uv(moby, &point, &vidcomic_platform_glow_grid_u[i][j], &vidcomic_platform_glow_grid_v[i][j], (f32)i / 7.0f, (f32)j / 7.0f, ripple_scale, progress);
        }
    }
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            quad.v[2].x = vidcomic_platform_glow_grid_x[i];
            quad.v[3].x = vidcomic_platform_glow_grid_x[i + 1];
            quad.v[1].z = vidcomic_platform_glow_grid_z[j];
            quad.v[3].z = vidcomic_platform_glow_grid_z[j + 1];
            quad.v[0].x = vidcomic_platform_glow_grid_x[i];
            quad.v[1].x = vidcomic_platform_glow_grid_x[i + 1];
            quad.v[0].z = vidcomic_platform_glow_grid_z[j];
            quad.v[2].z = vidcomic_platform_glow_grid_z[j + 1];
            quad.c[3] = vidcomic_platform_glow_ripple_color;
            quad.c[2] = vidcomic_platform_glow_ripple_color;
            quad.c[1] = vidcomic_platform_glow_ripple_color;
            quad.c[0] = vidcomic_platform_glow_ripple_color;
            quad.uv[0] = vidcomic_platform_glow_grid_u[i][j];
            quad.uv[1] = vidcomic_platform_glow_grid_v[i][j];
            quad.uv[2] = vidcomic_platform_glow_grid_u[i + 1][j];
            quad.uv[3] = vidcomic_platform_glow_grid_v[i + 1][j];
            quad.uv[4] = vidcomic_platform_glow_grid_u[i][j + 1];
            quad.uv[5] = vidcomic_platform_glow_grid_v[i][j + 1];
            quad.uv[6] = vidcomic_platform_glow_grid_u[i + 1][j + 1];
            quad.uv[7] = vidcomic_platform_glow_grid_v[i + 1][j + 1];
            fx_quad_draw(&quad, 0, 0);
        }
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00345BD0 */
