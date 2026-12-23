#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef struct {
    char pad_000[0x140];
    float x_140;
    float y_144;
    float z_148;
} QuadViewpoint;

/* localdecomp:start func_L08_0038F5F8 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four vectors of a 4x4 block by s, in place. */
void vec4x4_scale(f32 *rows, f32 scale) {
    vec_scale(rows, rows, scale);
    vec_scale(rows + 4, rows + 4, scale);
    vec_scale(rows + 8, rows + 8, scale);
    vec_scale(rows + 12, rows + 12, scale);
}
/* localdecomp:end func_L08_0038F5F8 */

/* localdecomp:start func_L08_0038F660 */
#include "vu0.h"

extern QuadViewpoint quad_viewpoint_aquatos;
extern void fx_quad_set_unit(char *pkt);
extern long fx_tex0(char *p);
extern float fast_atan2(float a, float b);
extern float vec_distance_xy(void *p, float *v);
extern void matrix_from_angles(float *matrix, float *quat);
extern void vec_set_length(float *dst, float *src, float scale);
extern void fx_quad_draw(char *pkt, float *matrix, int mode);
extern void vec4x4_scale(f32 *m, f32 s);

/* Draws a textured quad at a point, turned to face a viewpoint (probably the camera). The color
   is rgb a1 with alpha a2, a3 picks the effect texture, t0 sets the blend mode, fA scales the
   quad, fB is the roll and fC moves it that far towards the viewpoint. */
void fx_l08_billboard_draw(char *pos, int rgb, int alpha, char *texture, int blend_mode,
                       float size, float roll, float pull)
{
    char quad[144];
    float matrix[16];
    float angles[4];
    float offset[4];
    long tex0;
    fx_quad_set_unit(quad);
    tex0 = fx_tex0(texture);
    *(long *)(quad + 136) = ((long)blend_mode << 2) | 0x8000000040L;
    *(long *)(quad + 128) = 0xFF9000000260L;
    *(int *)(quad + 76) = rgb + (alpha << 24);
    *(int *)(quad + 72) = rgb + (alpha << 24);
    *(int *)(quad + 68) = rgb + (alpha << 24);
    *(int *)(quad + 64) = rgb + (alpha << 24);
    *(long *)(quad + 112) = 0L;
    *(long *)(quad + 120) = tex0;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(quad_viewpoint_aquatos.x_140 - *(float *)(pos + 0),
                           quad_viewpoint_aquatos.y_144 - *(float *)(pos + 4));
    angles[1] = -fast_atan2(vec_distance_xy(pos, &quad_viewpoint_aquatos.x_140),
                             quad_viewpoint_aquatos.z_148 - *(float *)(pos + 8));
    angles[0] = roll;
    matrix_from_angles(matrix, angles);
    vec_sub_ba(offset, &quad_viewpoint_aquatos.x_140, pos);
    vec_set_length(offset, offset, pull);
    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;
    vec4x4_scale((f32 *)quad, size);
    fx_quad_draw(quad, matrix, 0);
}
/* localdecomp:end func_L08_0038F660 */
