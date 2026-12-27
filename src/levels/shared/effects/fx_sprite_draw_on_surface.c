#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"
#include "structs/shared_effects_records.h"
#include "structs/aquatos_records.h"


/* localdecomp:start func_L01_00310C38 */
extern void fx_quad_init_square(char *pkt);
extern void fx_quad_scale(f32 *, f32);
extern long fx_tex0(char *p);
extern float fast_atan2(float x, float y);
extern float vec_length_xy(char *p);
extern void matrix_from_angles(float *matrix, float *quat);
extern void vec_set_length(float *off, char *src, float scale);
extern void fx_quad_draw(char *pkt, float *matrix, int mode);

/* Draws a square sprite at `pos` lying flat against a surface whose normal is `direction`,
   lifted 0.025 units off it, with the given color, alpha, effect texture, blend setting, half
   size and roll. */
void fx_sprite_draw_on_surface(struct FxSpriteDrawOnSurfacePos *pos, int color, int alpha, char *texture_id, int blend_mode,
                       struct FloranaEnemyProjectileVars *direction, float size, float roll) {
    char packet[144];
    float matrix[16];
    float rotation[4];
    float offset[4];
    long texture_reg;

    fx_quad_init_square(packet);
    texture_reg = fx_tex0(texture_id);

    ((struct FxL08BillboardQuad *)packet)->color = color + (alpha << 24);
    ((struct FxL08BillboardQuad *)packet)->rgba3 = color + (alpha << 24);
    ((struct FxL08BillboardQuad *)packet)->rgba2 = color + (alpha << 24);
    ((struct FxL08BillboardQuad *)packet)->rgba = color + (alpha << 24);
    ((struct FxL08BillboardQuad *)packet)->unk_70 = 0L;
    ((struct FxL08BillboardQuad *)packet)->unk_78 = texture_reg;
    ((struct FxL08BillboardQuad *)packet)->unk_80 = 280993940374112L;
    ((struct FxL08BillboardQuad *)packet)->clamp_bits = ((long)blend_mode << 2) | 0x8000000040L;

    rotation[3] = 0.0f;
    rotation[2] = fast_atan2(direction->from.x, direction->from.y);
    rotation[1] = -fast_atan2(vec_length_xy((char *)direction), direction->from.z);
    rotation[0] = roll;

    matrix_from_angles(matrix, rotation);
    vec_set_length(offset, (char *)direction, 0.025f);

    matrix[12] = pos->unk_00 + offset[0];
    matrix[13] = pos->unk_04 + offset[1];
    matrix[14] = pos->unk_08 + offset[2];
    matrix[15] = 1.0f;

    fx_quad_scale((f32 *)packet, size);
    fx_quad_draw(packet, matrix, 0);
}
/* localdecomp:end func_L01_00310C38 */
