#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003FC738 */
#include "vu0.h"

typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    f32 uv[4][2];
    u8 pad90[0x20];
} FlickerQuad;
typedef struct {
    vu0_v4 v[4];
} FlickerQuadCorners;
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    vu0_v4 m[4];
} FlickerQuadPlacement;

extern const FlickerQuadCorners flicker_quad_corner_template;
extern FlickerQuadPlacement obani_flicker_quad_placement;

extern void fx_quad_setup(void *, s32, s32, s32);
extern s32 rand_below(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, s32, s32);

static __inline__ void vcopy_003FC738(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Draws one flickering textured quad at the fixed placement in `obani_flicker_quad_placement`, with a random
   alpha and gray level h; the value at p is scrolled by a each call and wraps within +-0.05, and
   c scales the corners. */
void obani_flicker_quad_draw(f32 scroll_step, f32 z_scale, f32 size, void *scroll_offset, s32 blend, s32 alpha_base, s32 alpha_range, s32 gray, s32 texture) {
    vu0_v4 v;
    vu0_v4 t;
    FlickerQuad quad;
    vu0_v4 w;
    FlickerQuadCorners m;
    s32 rgba;
    s32 j;

    fx_quad_setup(&quad, texture, blend, 0x80);
    rgba = ((rand_below(alpha_range) + alpha_base) << 24) | (gray << 16) | (gray << 8) | gray;
    *(vu0_q *)&w = 0;
    w.x = 0.1f;
    m = flicker_quad_corner_template;
    quad.c[3] = rgba;
    quad.c[2] = rgba;
    quad.c[1] = rgba;
    quad.c[0] = rgba;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_rotate_by_matrix(&v, &w, obani_flicker_quad_placement.m);
    vec_add_ab(&v, &obani_flicker_quad_placement.pos, &v);
    for (j = 0; j < 4; j++) {
        vec_set_length(&m.v[j], &m.v[j], size);
        m.v[j].z = z_scale * m.v[j].z + *(f32 *)scroll_offset;
        vec_rotate_by_matrix(&m.v[j], &m.v[j], obani_flicker_quad_placement.m);
        vec_add_ba(&t, &v, &m.v[j]);
        vcopy_003FC738(&quad.p[j], &t);
        quad.p[j].w = 1.0f;
    }
    *(f32 *)scroll_offset += scroll_step;
    if (*(f32 *)scroll_offset >= 0.05f) {
        *(f32 *)scroll_offset -= 0.1f;
    } else if (*(f32 *)scroll_offset <= -0.05f) {
        *(f32 *)scroll_offset += 0.1f;
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L21_003FC738 */
