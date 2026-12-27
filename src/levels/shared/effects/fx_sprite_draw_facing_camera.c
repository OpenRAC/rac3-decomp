#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/camera.h"


/* localdecomp:start func_L01_00310A88 */
#include "vu0.h"
extern struct GameCamera game_camera;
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
    quad.tex0 = fx_tex0(texture_id);
    rgba = tint + (alpha << 24);
    quad.unk_88 = ((long)blend_mode << 2) | 0x8000000040UL;
    quad.unk_80 = 0xFF9000000260UL;
    quad.c[3] = rgba;
    quad.c[2] = rgba;
    quad.c[1] = rgba;
    quad.c[0] = rgba;
    quad.unk_70 = 0;
    rotation[3] = 0.0f;
    rotation[2] = fast_atan2(game_camera.unk_140_x - pos[0], game_camera.unk_140_y - pos[1]);
    distance_xy = vec_distance_xy(pos, (u8 *)&game_camera.unk_140_x);
    rotation[1] = -fast_atan2(distance_xy, game_camera.unk_140_z - pos[2]);
    rotation[0] = roll;
    matrix_from_angles(matrix, rotation);
    vec_sub_ba(offset, (u8 *)&game_camera.unk_140_x, pos);
    vec_set_length(offset, offset, camera_offset);
    matrix[12] = pos[0] + offset[0];
    matrix[13] = pos[1] + offset[1];
    matrix[14] = pos[2] + offset[2];
    matrix[15] = 1.0f;
    fx_quad_scale((f32 *)&quad, size);
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L01_00310A88 */
