#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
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

/* localdecomp:start func_L01_00310A88 */
#include "vu0.h"
typedef struct {
    f32 m[16];
    s32 c[4];
    u8 pad50[0x70 - 0x50];
    long q70;
    long q78;
    long q80;
    long q88;
} FxSpriteQuad;
typedef struct {
    u8 pad0[0x140];
    f32 v[3];
} FxSpriteCamera;
extern FxSpriteCamera game_camera;
extern void fx_quad_scale(f32 *, f32);
extern void fx_quad_init_square(FxSpriteQuad *);
extern long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(f32 *, f32 *);
extern void vec_set_length(f32 *, f32 *, f32);
extern void matrix_from_angles(f32 *, f32 *);
extern void fx_quad_draw(FxSpriteQuad *, f32 *, s32);
/* Draws a square sprite at `pos` turned to face the camera, with the given color, alpha, effect
   texture, blend setting, half size and roll, pulled `camera_offset` units toward the camera. */
void fx_sprite_draw_facing_camera(f32 *pos, s32 tint, s32 alpha, s32 texture_id, s32 blend_mode, f32 size, f32 roll, f32 camera_offset) {
    FxSpriteQuad quad;
    f32 matrix[16];
    f32 rotation[4];
    f32 offset[4];
    s32 rgba;
    f32 distance_xy;
    fx_quad_init_square(&quad);
    quad.q78 = fx_tex0(texture_id);
    rgba = tint + (alpha << 24);
    quad.q88 = ((long)blend_mode << 2) | 0x8000000040UL;
    quad.q80 = 0xFF9000000260UL;
    quad.c[3] = rgba;
    quad.c[2] = rgba;
    quad.c[1] = rgba;
    quad.c[0] = rgba;
    quad.q70 = 0;
    rotation[3] = 0.0f;
    rotation[2] = fast_atan2(game_camera.v[0] - pos[0], game_camera.v[1] - pos[1]);
    distance_xy = vec_distance_xy(pos, game_camera.v);
    rotation[1] = -fast_atan2(distance_xy, game_camera.v[2] - pos[2]);
    rotation[0] = roll;
    matrix_from_angles(matrix, rotation);
    vec_sub_ba(offset, game_camera.v, pos);
    vec_set_length(offset, offset, camera_offset);
    matrix[12] = pos[0] + offset[0];
    matrix[13] = pos[1] + offset[1];
    matrix[14] = pos[2] + offset[2];
    matrix[15] = 1.0f;
    fx_quad_scale((f32 *)&quad, size);
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L01_00310A88 */
