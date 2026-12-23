#include "common.h"

/* localdecomp:start func_L21_003FC738 */
#include "vu0.h"

typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    f32 uv[4][2];
    u8 pad90[0x20];
} Q_003FC738;
typedef struct {
    vu0_v4 v[4];
} M_003FC738;
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    vu0_v4 m[4];
} C_003FC738;

extern const M_003FC738 D_001D6C30;
extern C_003FC738 D_L21_001E1680;

extern void func_003D93B0(void *, s32, s32, s32);
extern s32 func_00382468(s32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);

static __inline__ void vcopy_003FC738(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Draws one flickering textured quad at the fixed placement in D_L21_001E1680, with a random
   alpha and gray level h; the value at p is scrolled by a each call and wraps within +-0.05, and
   c scales the corners. */
void func_L21_003FC738(f32 scroll_step, f32 z_scale, f32 size, void *scroll_offset, s32 blend, s32 alpha_base, s32 alpha_range, s32 gray, s32 texture) {
    vu0_v4 v;
    vu0_v4 t;
    Q_003FC738 quad;
    vu0_v4 w;
    M_003FC738 m;
    s32 rgba;
    s32 j;

    func_003D93B0(&quad, texture, blend, 0x80);
    rgba = ((func_00382468(alpha_range) + alpha_base) << 24) | (gray << 16) | (gray << 8) | gray;
    *(vu0_q *)&w = 0;
    w.x = 0.1f;
    m = D_001D6C30;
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
    func_0038D000(&v, &w, D_L21_001E1680.m);
    vec_add_ab(&v, &D_L21_001E1680.pos, &v);
    for (j = 0; j < 4; j++) {
        func_0038CF68(&m.v[j], &m.v[j], size);
        m.v[j].z = z_scale * m.v[j].z + *(f32 *)scroll_offset;
        func_0038D000(&m.v[j], &m.v[j], D_L21_001E1680.m);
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
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L21_003FC738 */
