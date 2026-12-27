#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/explosion_sprite_draw_facing_camera.h"
#include "structs/moby.h"
#include "structs/effects_types.h"


/* localdecomp:start func_L01_003136A0 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four consecutive vectors at `corners` (a quad's corners) by `scale`, in place. */
void explosion_quad_scale(f32 *corners, f32 scale) {
    vec_scale(corners, corners, scale);
    vec_scale(corners + 4, corners + 4, scale);
    vec_scale(corners + 8, corners + 8, scale);
    vec_scale(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_003136A0 */

/* localdecomp:start func_L01_00313708 */
#include "vu0.h"

typedef struct {
    u8 pad0[52];
    f32 unk_34;
    u8 pad38[72 - 56];
    f32 unk_48;
    u8 pad4C[96 - 76];
    s32 unk_60;
    u8 pad64[104 - 100];
    s32 unk_68;
    u8 pad6C[112 - 108];
    s32 unk_70;
    u8 pad74[124 - 116];
    s32 unk_7C;
} ExplosionSpriteSource;


extern f32 camera_transform[];
extern void explosion_quad_init(ExplosionSpriteQuad *);
extern unsigned long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void matrix_from_angles(f32 *, f32 *);
extern void vec_set_length(void *dst, void *src, f32 s);
extern void explosion_quad_scale_00313708(f32 *m, f32 s);
extern void fx_quad_draw(ExplosionSpriteQuad *, f32 *, s32);

/* Draws a square sprite at `position` turned to face the camera, with the given half size,
   color, alpha, roll, effect texture and blend setting, pulled `camera_offset` units toward the
   camera. */
void explosion_sprite_draw_facing_camera(ExplosionSpriteSource *position, f32 size, s32 color, s32 alpha, f32 roll, s32 texture_id, s32 blend_mode, f32 camera_offset) {
    ExplosionSpriteQuad quad;
    f32 matrix[16];
    f32 rotation[4];
    vu0_v4 offset;
    u32 rgba;
    f32 *p = (f32 *)position;

    explosion_quad_init(&quad);
    quad.tex0 = fx_tex0(texture_id);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = ((long)blend_mode << 2) | 0x8000000040L;
    quad.unk_70 = 0;
    rgba = color + (alpha << 24);
    quad.unk_40[3] = rgba;
    quad.unk_40[2] = rgba;
    quad.unk_40[1] = rgba;
    quad.unk_40[0] = rgba;
    rotation[3] = 0.0f;
    rotation[2] = fast_atan2(camera_transform[0] - p[0], camera_transform[1] - p[1]);
    rotation[1] = -fast_atan2(vec_distance_xy(position, camera_transform), camera_transform[2] - p[2]);
    rotation[0] = roll;
    matrix_from_angles(matrix, rotation);
    vec_sub_ba(&offset, camera_transform, position);
    vec_set_length(&offset, &offset, camera_offset);
    matrix[12] = p[0] + offset.x;
    matrix[13] = p[1] + offset.y;
    matrix[14] = p[2] + offset.z;
    matrix[15] = 1.0f;
    explosion_quad_scale_00313708(quad.m, size);
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L01_00313708 */
