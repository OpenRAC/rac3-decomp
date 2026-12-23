#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

typedef struct {
    s32 a[12];
} AgentPodList;

/* localdecomp:start func_L01_0035C6F0 */
#include "vu0.h"

typedef struct {
    vu0_v4 q[4];
    s32 k[4];
    f32 e0[4];
    f32 f0[4];
    u8 pad[0x20];
} N60TracerQuad;

extern vu0_v4 camera_position;
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);

/* n60_tracer: the N60 Storm bullet's tracer, a quad from the bullet back along its velocity */
void n60_bullet_tracer(u8 *bullet)
{
    u8 *vars = *(u8 **)(bullet + 0x68);
    vu0_v4 mat[4];
    N60TracerQuad quad;
    vu0_v4 t;
    f32 width;
    f32 length;
    s32 i;

    width = rand_range(0.45f, 0.7f);
    length = rand_range(4.0f, 4.5f);
    vec_set_length(&mat[0], vars, 1.0f);
    vec_sub_ba(&mat[1], &camera_position, bullet + 0x10);
    vec3_cross(&mat[2], &mat[1], &mat[0]);
    vec_set_length(&mat[2], &mat[2], width);
    vec_set_length(&mat[0], &mat[0], length);
    mat[0].w = 0.0f;
    mat[1].w = 0.0f;
    mat[2].w = 0.0f;
    fx_quad_setup(&quad, 0x3F, 0, 0x80);
    quad.e0[0] = 0.0f;
    quad.e0[1] = 0.0f;
    quad.e0[2] = 0.0f;
    quad.e0[3] = 1.0f;
    quad.f0[0] = 1.0f;
    quad.f0[1] = 0.0f;
    quad.f0[2] = 1.0f;
    quad.f0[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.q[i]);
        quad.q[i].x = (i < 2) ? 0.0f : 1.0f;
        quad.q[i].y = 0.0f;
        quad.q[i].z = (i & 1) ? 1.0f : -1.0f;
        quad.q[i].w = 1.0f;
        quad.k[i] = 0x7FFFFFFF;
    }
    vec_set_length(&t, vars, -3.7f);
    vec_add_ba(&mat[3], &t, bullet + 0x10);
    mat[3].w = 1.0f;
    fx_quad_draw(&quad, mat, 0);
}
/* localdecomp:end func_L01_0035C6F0 */
