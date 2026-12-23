#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x28];
    s32 w28;
} S_311A18m;
typedef struct {
    u8 pad0[0x10];
    s128 q10;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_311A18m *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} ExplosionDrawMoby;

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
void fx_sprite_draw_on_surface(char *pos, int color, int alpha, char *texture_id, int blend_mode,
                       char *direction, float size, float roll) {
    char packet[144];
    float matrix[16];
    float rotation[4];
    float offset[4];
    long texture_reg;

    fx_quad_init_square(packet);
    texture_reg = fx_tex0(texture_id);

    *(int *)(packet + 76) = color + (alpha << 24);
    *(int *)(packet + 72) = color + (alpha << 24);
    *(int *)(packet + 68) = color + (alpha << 24);
    *(int *)(packet + 64) = color + (alpha << 24);
    *(long *)(packet + 112) = 0L;
    *(long *)(packet + 120) = texture_reg;
    *(long *)(packet + 128) = 280993940374112L;
    *(long *)(packet + 136) = ((long)blend_mode << 2) | 0x8000000040L;

    rotation[3] = 0.0f;
    rotation[2] = fast_atan2(*(float *)(direction + 0), *(float *)(direction + 4));
    rotation[1] = -fast_atan2(vec_length_xy(direction), *(float *)(direction + 8));
    rotation[0] = roll;

    matrix_from_angles(matrix, rotation);
    vec_set_length(offset, direction, 0.025f);

    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;

    fx_quad_scale((f32 *)packet, size);
    fx_quad_draw(packet, matrix, 0);
}
/* localdecomp:end func_L01_00310C38 */
