#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/aquatos_records.h"

typedef struct {
    char pad_000[0x140];
    float unk_140;
    float y_144;
    float unk_148;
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
void fx_l08_billboard_draw(struct CameraFollowLookState *pos, int rgb, int alpha, char *texture, int blend_mode,
                       float size, float roll, float pull)
{
    char quad[144];
    float matrix[16];
    float angles[4];
    float offset[4];
    long tex0;
    fx_quad_set_unit(quad);
    tex0 = fx_tex0(texture);
    ((struct FxL08BillboardQuad *)quad)->clamp_bits = ((long)blend_mode << 2) | 0x8000000040L;
    ((struct FxL08BillboardQuad *)quad)->unk_80 = 0xFF9000000260L;
    ((struct FxL08BillboardQuad *)quad)->color = rgb + (alpha << 24);
    ((struct FxL08BillboardQuad *)quad)->rgba3 = rgb + (alpha << 24);
    ((struct FxL08BillboardQuad *)quad)->rgba2 = rgb + (alpha << 24);
    ((struct FxL08BillboardQuad *)quad)->rgba = rgb + (alpha << 24);
    ((struct FxL08BillboardQuad *)quad)->unk_70 = 0L;
    ((struct FxL08BillboardQuad *)quad)->unk_78 = tex0;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(quad_viewpoint_aquatos.unk_140 - pos->target_0.x,
                           quad_viewpoint_aquatos.y_144 - pos->target_0.y);
    angles[1] = -fast_atan2(vec_distance_xy(pos, &quad_viewpoint_aquatos.unk_140),
                             quad_viewpoint_aquatos.unk_148 - pos->target_0.z);
    angles[0] = roll;
    matrix_from_angles(matrix, angles);
    vec_sub_ba(offset, &quad_viewpoint_aquatos.unk_140, pos);
    vec_set_length(offset, offset, pull);
    matrix[12] = pos->target_0.x + offset[0];
    matrix[13] = pos->target_0.y + offset[1];
    matrix[14] = pos->target_0.z + offset[2];
    matrix[15] = 1.0f;
    vec4x4_scale((f32 *)quad, size);
    fx_quad_draw(quad, matrix, 0);
}
/* localdecomp:end func_L08_0038F660 */
