#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/explosion_sprite_draw_facing_camera.h"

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
    f32 f34;
    u8 pad38[72 - 56];
    f32 f48;
    u8 pad4C[96 - 76];
    s32 w60;
    u8 pad64[104 - 100];
    s32 w68;
    u8 pad6C[112 - 108];
    s32 w70;
    u8 pad74[124 - 116];
    s32 w7C;
} ExplosionSpriteSource;

typedef struct {
    f32 m[16];
    u32 c40[4];
    u8 pad50[0x70 - 0x50];
    unsigned long d70;
    unsigned long d78;
    unsigned long d80;
    unsigned long d88;
} ExplosionSpriteQuad;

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
    quad.d78 = fx_tex0(texture_id);
    quad.d80 = 0xFF9000000260L;
    quad.d88 = ((long)blend_mode << 2) | 0x8000000040L;
    quad.d70 = 0;
    rgba = color + (alpha << 24);
    quad.c40[3] = rgba;
    quad.c40[2] = rgba;
    quad.c40[1] = rgba;
    quad.c40[0] = rgba;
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
