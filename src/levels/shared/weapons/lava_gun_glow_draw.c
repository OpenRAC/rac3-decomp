#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00523B68 */
#include "vu0.h"
/* layout from L05_003619F0.c's `lobbed_shot_marker_draw` */
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} LavaStreamQuad;
extern void fx_quad_init_centered(void *);
extern long texture_tex0_get(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_angle_mp(void);
extern void matrix_from_angles(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws one glow quad a quarter of the way from pos to the player's camera position (+0x23A0),
   turned toward it with a random roll, in the given color and scale. */
void lava_gun_glow_draw(u8 *moby, f32 *pos, s32 color, f32 scale) {
    LavaStreamQuad quad;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 to_camera;
    u8 *player;

    player = *(u8 **)(*(u8 **)(moby + 0x68) + 0x2C);
    fx_quad_init_centered(&quad);
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.x50 = 0.0f;
    quad.x54 = 0.0f;
    quad.x58 = 0.0f;
    quad.x64 = 0.0f;
    quad.x78 = texture_tex0_get(0x2C);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    angles.w = 0.0f;
    angles.z = fast_atan2(*(f32 *)(player + 0x23A0) - pos[0], *(f32 *)(player + 0x23A4) - pos[1]);
    angles.y = -fast_atan2(vec_distance_xy(pos, player + 0x23A0), *(f32 *)(player + 0x23A8) - pos[2]);
    angles.x = rand_angle_mp();
    matrix_from_angles(matrix, &angles);
    vec_sub_ba(&to_camera, player + 0x23A0, pos);
    vec_set_length(&to_camera, &to_camera, 0.25f);
    matrix[3].x = pos[0] + to_camera.x;
    matrix[3].y = pos[1] + to_camera.y;
    matrix[3].z = pos[2] + to_camera.z;
    matrix[3].w = 1.0f;
    vec_scale(&quad.m[0], &quad.m[0], scale);
    vec_scale(&quad.m[1], &quad.m[1], scale);
    vec_scale(&quad.m[2], &quad.m[2], scale);
    vec_scale(&quad.m[3], &quad.m[3], scale);
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L39_00523B68 */

/* localdecomp:start func_L39_00523D38 */
extern f32 rand_range_mp(f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);

/* Draws the weapon's stream as three layers of textured strips through the ring of stream
   points, newest to oldest, turned toward the camera. The half-width varies at random between
   half of scale and scale and narrows by 6% per segment; the third layer is six times wider. */
void lava_l39_stream_draw(u8 *moby, f32 scale) {
    LavaStreamQuad strip_a;
    LavaStreamQuad strip_b;
    LavaStreamQuad strip_c;
    vu0_v4 matrix[4];
    vu0_v4 half_width;
    vu0_v4 wide_half_width;
    vu0_v4 cur;
    vu0_v4 next;
    u8 *data;
    u8 *player;
    s32 i;
    s32 n;
    s32 k;
    f32 half;
    f32 r;

    data = *(u8 **)(moby + 0x68);
    player = *(u8 **)(data + 0x2C);
    if (*(s32 *)(data + 0x34) == 0) return;
    strip_a.x78 = texture_tex0_get(0xA);
    strip_a.x80 = 0xFF9000000260L;
    strip_a.x88 = 0x4000000064L;
    strip_a.x70 = 0;
    strip_a.c[3] = 0x609F9F9F;
    strip_a.c[2] = 0x609F9F9F;
    strip_a.c[1] = 0x609F9F9F;
    strip_a.c[0] = 0x609F9F9F;
    i = 1;
    strip_b.x78 = texture_tex0_get(0xE);
    strip_b.x80 = 0xFF9000000260L;
    strip_b.x88 = 0x4000000068L;
    strip_b.x70 = 0;
    strip_b.c[3] = 0x507F7F7F;
    strip_b.c[2] = 0x507F7F7F;
    strip_b.c[1] = 0x507F7F7F;
    strip_b.c[0] = 0x507F7F7F;
    strip_c.x78 = texture_tex0_get(0x2B);
    *(vu0_q *)&half_width = 0;
    half = scale * 0.5f;
    strip_c.x80 = 0xFF9000000260L;
    strip_c.x88 = 0x5000000068L;
    strip_c.x70 = 0;
    strip_c.c[3] = 0x55103080;
    strip_c.c[2] = 0x55103080;
    strip_c.c[1] = 0x55103080;
    strip_c.c[0] = 0x55103080;
    half_width.w = 1.0f;
    r = rand_range_mp(half, scale);
    *(vu0_q *)&wide_half_width = 0;
    half_width.z = r;
    wide_half_width.w = 1.0f;
    wide_half_width.z = r * 6.0f;
    fx_quad_init_centered(&strip_a);
    strip_a.x50 = *(f32 *)(data + 0x48) + 0.0f;
    strip_a.x54 = *(f32 *)(data + 0x4C) + 0.0f;
    strip_a.x58 = *(f32 *)(data + 0x48) + 0.0f;
    strip_a.x5C = *(f32 *)(data + 0x4C) + 1.0f;
    strip_a.x60 = *(f32 *)(data + 0x48) + 1.0f;
    strip_a.x64 = *(f32 *)(data + 0x4C) + 0.0f;
    strip_a.x68 = *(f32 *)(data + 0x48) + 1.0f;
    strip_a.x6C = *(f32 *)(data + 0x4C) + 1.0f;
    strip_b.x50 = *(f32 *)(data + 0x48) + 0.0f;
    strip_b.x54 = 0.0f;
    strip_b.x58 = *(f32 *)(data + 0x48) + 0.0f;
    strip_b.x5C = 1.0f;
    strip_b.x60 = *(f32 *)(data + 0x48) + 1.0f;
    strip_b.x64 = 0.0f;
    strip_b.x68 = *(f32 *)(data + 0x48) + 1.0f;
    strip_b.x6C = 1.0f;
    strip_c.x50 = *(f32 *)(data + 0x48) + 0.0f;
    strip_c.x54 = 0.0f;
    strip_c.x58 = *(f32 *)(data + 0x48) + 0.0f;
    strip_c.x5C = 1.0f;
    strip_c.x60 = *(f32 *)(data + 0x48) + 1.0f;
    strip_c.x64 = 0.0f;
    strip_c.x68 = *(f32 *)(data + 0x48) + 1.0f;
    strip_c.x6C = 1.0f;
    cur = *(vu0_v4 *)data;
    n = *(s32 *)(data + 0x38);
    next = *(vu0_v4 *)(*(u8 **)(data + 0x5C) + n * 0x40);
    vec_sub_ba(&matrix[0], &next, &cur);
    vec_set_length(&matrix[0], &matrix[0], 1.0f);
    vec_sub_ba(&matrix[1], player + 0x23A0, &cur);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    vec_set_length(&matrix[2], &matrix[2], 1.0f);
    vec3_cross(&matrix[1], &matrix[0], &matrix[2]);
    matrix[3] = cur;
    strip_a.m[0] = half_width;
    vec_scale(&strip_a.m[1], &strip_a.m[0], -1.0f);
    vec4_transform(&strip_a.m[0], &strip_a.m[0], &matrix[0]);
    vec4_transform(&strip_a.m[1], &strip_a.m[1], &matrix[0]);
    strip_b.m[0] = strip_a.m[0];
    strip_b.m[1] = strip_a.m[1];
    strip_c.m[0] = wide_half_width;
    vec_scale(&strip_c.m[1], &strip_c.m[0], -1.0f);
    vec4_transform(&strip_c.m[0], &strip_c.m[0], &matrix[0]);
    vec4_transform(&strip_c.m[1], &strip_c.m[1], &matrix[0]);
    for (; i < *(s32 *)(data + 0x34); i++) {
        strip_a.m[2] = half_width;
        vec_scale(&strip_a.m[3], &strip_a.m[2], -1.0f);
        scale *= 0.94f;
        half *= 0.94f;
        strip_c.m[2] = wide_half_width;
        vec_scale(&strip_c.m[3], &strip_c.m[2], -1.0f);
        cur = *(vu0_v4 *)(*(u8 **)(data + 0x5C) + n * 0x40);
        k = n - 1;
        if (k < 0) k = 0x22;
        next = *(vu0_v4 *)(*(u8 **)(data + 0x5C) + k * 0x40);
        vec_sub_ba(&matrix[0], &next, &cur);
        vec_set_length(&matrix[0], &matrix[0], 1.0f);
        vec_sub_ba(&matrix[1], player + 0x23A0, &cur);
        vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
        vec_set_length(&matrix[2], &matrix[2], 1.0f);
        vec3_cross(&matrix[1], &matrix[0], &matrix[2]);
        matrix[3] = cur;
        vec4_transform(&strip_a.m[2], &strip_a.m[2], &matrix[0]);
        vec4_transform(&strip_a.m[3], &strip_a.m[3], &matrix[0]);
        vec4_transform(&strip_c.m[2], &strip_c.m[2], &matrix[0]);
        vec4_transform(&strip_c.m[3], &strip_c.m[3], &matrix[0]);
        strip_b.m[2] = strip_a.m[2];
        strip_b.m[3] = strip_a.m[3];
        fx_quad_draw(&strip_a, 0, 0);
        fx_quad_draw(&strip_b, 0, 0);
        fx_quad_draw(&strip_c, 0, 0);
        n = (n - 1 >= 0) ? n - 1 : 0x22;
        strip_a.m[0] = strip_a.m[2];
        strip_a.m[1] = strip_a.m[3];
        strip_b.m[0] = strip_b.m[2];
        strip_b.m[1] = strip_b.m[3];
        strip_c.m[0] = strip_c.m[2];
        strip_c.m[1] = strip_c.m[3];
        strip_a.c[0] = strip_a.c[1] = strip_a.c[2];
        strip_b.c[0] = strip_b.c[1] = strip_b.c[2];
        strip_c.c[0] = strip_c.c[1] = strip_c.c[2];
        half_width.z = rand_range_mp(half, scale);
        wide_half_width.z = half_width.z * 6.0f;
    }
    matrix[3] = next;
    vec4_transform(&strip_a.m[2], &strip_a.m[2], &matrix[0]);
    vec4_transform(&strip_a.m[3], &strip_a.m[3], &matrix[0]);
}
/* localdecomp:end func_L39_00523D38 */
