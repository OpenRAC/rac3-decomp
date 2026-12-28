#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/movie_types.h"

/* localdecomp:start func_L01_00420978 */
extern CutsceneScreenNoise *D_L01_001DFEE0_00420978;
extern s32 cutscene_screen_noise_corners_us;
extern s32 cutscene_screen_noise_corner_b_us;
extern s32 D_L01_001DFEC0_00420978;
extern s32 playing_scene_frame_us[];
extern u8 D_L01_001D6AF5_00420978;
__asm__(".extern D_L01_001D6AF5_00420978, 4");
extern s32 D_L01_001D6C14_00420978;
__asm__(".extern D_L01_001D6C14_00420978, 4");
extern s32 D_L01_001D6C18_00420978;
__asm__(".extern D_L01_001D6C18_00420978, 4");
extern s32 D_L01_001D6C1C_00420978;
__asm__(".extern D_L01_001D6C1C_00420978, 4");
extern s32 D_L01_001D6B90_00420978;
__asm__(".extern D_L01_001D6B90_00420978, 4");
extern void fx_quad_setup_us(void *, s32, s32, s32);
extern void fx_quad_draw_us(void *, void *, s32);
extern s32 rand_below_us(s32);
extern f32 angle_wrap_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);

/* Draw callback for the noise quad: draws it as 2 x 2 tiles with a randomly flipped or turned
   texture each frame and a flickering opacity. */
void cutscene_screen_noise_draw_us(void) {
    CutsceneScreenNoiseQuad t;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    vu0_v4 vC0;
    vu0_v4 vD0;
    s32 col, r, n, base;
    s32 i, j;
    f32 f;
    f32 half;

    half = 0.5f;
    fx_quad_setup_us(&t, D_L01_001DFEE0_00420978->texture, D_L01_001DFEE0_00420978->blend, 0x80);
    if (D_L01_001D6AF5_00420978 != 0) {
        col = ((rand_below_us(0x1E) + 0x96) << 24) | 0x323232;
    } else {
        f = fast_sin_us(angle_wrap_us((f32)playing_scene_frame_us[0] * DEG_TO_RAD(1.0f)));
        base = D_L01_001D6C18_00420978;
        f = (f32)D_L01_001D6C14_00420978 * fabs_asm(f) + (f32)base;
        col = (((s32)f + rand_below_us(base)) << 24) | (D_L01_001D6C1C_00420978 << 16) | (D_L01_001D6C1C_00420978 << 8) | D_L01_001D6C1C_00420978;
    }
    t.c[3] = col;
    t.c[2] = col;
    t.c[1] = col;
    t.c[0] = col;
    vec_sub_ab(&v90, &D_L01_001DFEC0_00420978, &cutscene_screen_noise_corners_us);
    vec_scale_us(&v90, &v90, half);
    vec_sub_ba(&vA0, &cutscene_screen_noise_corner_b_us, &cutscene_screen_noise_corners_us);
    vec_scale_us(&vA0, &vA0, half);
    r = rand_below_us(4);
    D_L01_001D6B90_00420978 = D_L01_001D6B90_00420978 + (rand_below_us(4) + 1);
    if (D_L01_001D6B90_00420978 >= 4) {
        D_L01_001D6B90_00420978 = D_L01_001D6B90_00420978 - 4;
    }
    switch (r) {
    case 0:
        t.uv[0] = 0.0f; t.uv[1] = 0.0f; t.uv[2] = 0.0f; t.uv[3] = 1.0f; t.uv[4] = 1.0f; t.uv[5] = 0.0f; t.uv[6] = 1.0f; t.uv[7] = 1.0f;
        break;
    case 1:
        t.uv[0] = 0.0f; t.uv[1] = 1.0f; t.uv[2] = 1.0f; t.uv[3] = 1.0f; t.uv[4] = 0.0f; t.uv[5] = 0.0f; t.uv[7] = 0.0f; t.uv[6] = 1.0f;
        break;
    case 2:
        t.uv[0] = 0.0f; t.uv[1] = 0.0f; t.uv[2] = 1.0f; t.uv[3] = 0.0f; t.uv[4] = 0.0f; t.uv[5] = 1.0f; t.uv[6] = 1.0f; t.uv[7] = 1.0f;
        break;
    case 3:
        t.uv[0] = 0.0f; t.uv[1] = 1.0f; t.uv[2] = 0.0f; t.uv[3] = 0.0f; t.uv[4] = 1.0f; t.uv[5] = 1.0f; t.uv[7] = 0.0f; t.uv[6] = 1.0f;
        break;
    }
    qzero(&vB0);
    for (i = 0; i < 2; i++) {
        qzero(&vC0);
        for (j = 0; j < 2; j++) {
            vec_add_ab(&vD0, &vC0, &cutscene_screen_noise_corners_us);
            vec_add_ab(&vD0, &vB0, &vD0);
            t.v[0] = vD0;
            vec_add_ba(&t.v[1], &vA0, &vD0);
            vec_add_ab(&t.v[2], &v90, &vD0);
            vec_add_ba(&t.v[3], &vA0, &vD0);
            vec_add_ab(&t.v[3], &v90, &t.v[3]);
            fx_quad_draw_us(&t, 0, 0);
            vec_add_ab(&vC0, &vA0, &vC0);
        }
        vec_add_ab(&vB0, &v90, &vB0);
    }
}
/* localdecomp:end func_L01_00420978 */
