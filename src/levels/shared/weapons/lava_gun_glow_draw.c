#include "common.h"

/* localdecomp:start func_L39_00523B68 */
#include "vu0.h"
/* layout from L05_003619F0.c's func_L05_003622D0 */
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_00523B68;
extern void func_L01_00305C50(void *);
extern long func_L39_00589890(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_L39_005B44C8(void);
extern void func_0038D328(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws one glow quad a quarter of the way from pos to the player's camera position (+0x23A0),
   turned toward it with a random roll, in the given color and scale. */
void func_L39_00523B68(u8 *moby, f32 *pos, s32 color, f32 scale) {
    S_00523B68 quad;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 to_camera;
    u8 *player;

    player = *(u8 **)(*(u8 **)(moby + 0x68) + 0x2C);
    func_L01_00305C50(&quad);
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.x50 = 0.0f;
    quad.x54 = 0.0f;
    quad.x58 = 0.0f;
    quad.x64 = 0.0f;
    quad.x78 = func_L39_00589890(0x2C);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    angles.w = 0.0f;
    angles.z = func_0038D160(*(f32 *)(player + 0x23A0) - pos[0], *(f32 *)(player + 0x23A4) - pos[1]);
    angles.y = -func_0038D160(func_0038CF38(pos, player + 0x23A0), *(f32 *)(player + 0x23A8) - pos[2]);
    angles.x = func_L39_005B44C8();
    func_0038D328(matrix, &angles);
    vec_sub_ba(&to_camera, player + 0x23A0, pos);
    func_0038CF68(&to_camera, &to_camera, 0.25f);
    matrix[3].x = pos[0] + to_camera.x;
    matrix[3].y = pos[1] + to_camera.y;
    matrix[3].z = pos[2] + to_camera.z;
    matrix[3].w = 1.0f;
    func_0038CE20(&quad.m[0], &quad.m[0], scale);
    func_0038CE20(&quad.m[1], &quad.m[1], scale);
    func_0038CE20(&quad.m[2], &quad.m[2], scale);
    func_0038CE20(&quad.m[3], &quad.m[3], scale);
    func_003D2DA0(&quad, matrix, 0);
}
/* localdecomp:end func_L39_00523B68 */

/* localdecomp:start func_L39_00523D38 */
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);

/* Draws the weapon's stream as three layers of textured strips through the ring of stream
   points, newest to oldest, turned toward the camera. The half-width varies at random between
   half of scale and scale and narrows by 6% per segment; the third layer is six times wider. */
void func_L39_00523D38(u8 *moby, f32 scale) {
    S_00523B68 strip_a;
    S_00523B68 strip_b;
    S_00523B68 strip_c;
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
    strip_a.x78 = func_L39_00589890(0xA);
    strip_a.x80 = 0xFF9000000260L;
    strip_a.x88 = 0x4000000064L;
    strip_a.x70 = 0;
    strip_a.c[3] = 0x609F9F9F;
    strip_a.c[2] = 0x609F9F9F;
    strip_a.c[1] = 0x609F9F9F;
    strip_a.c[0] = 0x609F9F9F;
    i = 1;
    strip_b.x78 = func_L39_00589890(0xE);
    strip_b.x80 = 0xFF9000000260L;
    strip_b.x88 = 0x4000000068L;
    strip_b.x70 = 0;
    strip_b.c[3] = 0x507F7F7F;
    strip_b.c[2] = 0x507F7F7F;
    strip_b.c[1] = 0x507F7F7F;
    strip_b.c[0] = 0x507F7F7F;
    strip_c.x78 = func_L39_00589890(0x2B);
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
    r = func_L39_005B4410(half, scale);
    *(vu0_q *)&wide_half_width = 0;
    half_width.z = r;
    wide_half_width.w = 1.0f;
    wide_half_width.z = r * 6.0f;
    func_L01_00305C50(&strip_a);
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
    func_0038CF68(&matrix[0], &matrix[0], 1.0f);
    vec_sub_ba(&matrix[1], player + 0x23A0, &cur);
    func_0038CE90(&matrix[2], &matrix[1], &matrix[0]);
    func_0038CF68(&matrix[2], &matrix[2], 1.0f);
    func_0038CE90(&matrix[1], &matrix[0], &matrix[2]);
    matrix[3] = cur;
    strip_a.m[0] = half_width;
    func_0038CE20(&strip_a.m[1], &strip_a.m[0], -1.0f);
    func_0038D028(&strip_a.m[0], &strip_a.m[0], &matrix[0]);
    func_0038D028(&strip_a.m[1], &strip_a.m[1], &matrix[0]);
    strip_b.m[0] = strip_a.m[0];
    strip_b.m[1] = strip_a.m[1];
    strip_c.m[0] = wide_half_width;
    func_0038CE20(&strip_c.m[1], &strip_c.m[0], -1.0f);
    func_0038D028(&strip_c.m[0], &strip_c.m[0], &matrix[0]);
    func_0038D028(&strip_c.m[1], &strip_c.m[1], &matrix[0]);
    for (; i < *(s32 *)(data + 0x34); i++) {
        strip_a.m[2] = half_width;
        func_0038CE20(&strip_a.m[3], &strip_a.m[2], -1.0f);
        scale *= 0.94f;
        half *= 0.94f;
        strip_c.m[2] = wide_half_width;
        func_0038CE20(&strip_c.m[3], &strip_c.m[2], -1.0f);
        cur = *(vu0_v4 *)(*(u8 **)(data + 0x5C) + n * 0x40);
        k = n - 1;
        if (k < 0) k = 0x22;
        next = *(vu0_v4 *)(*(u8 **)(data + 0x5C) + k * 0x40);
        vec_sub_ba(&matrix[0], &next, &cur);
        func_0038CF68(&matrix[0], &matrix[0], 1.0f);
        vec_sub_ba(&matrix[1], player + 0x23A0, &cur);
        func_0038CE90(&matrix[2], &matrix[1], &matrix[0]);
        func_0038CF68(&matrix[2], &matrix[2], 1.0f);
        func_0038CE90(&matrix[1], &matrix[0], &matrix[2]);
        matrix[3] = cur;
        func_0038D028(&strip_a.m[2], &strip_a.m[2], &matrix[0]);
        func_0038D028(&strip_a.m[3], &strip_a.m[3], &matrix[0]);
        func_0038D028(&strip_c.m[2], &strip_c.m[2], &matrix[0]);
        func_0038D028(&strip_c.m[3], &strip_c.m[3], &matrix[0]);
        strip_b.m[2] = strip_a.m[2];
        strip_b.m[3] = strip_a.m[3];
        func_003D2DA0(&strip_a, 0, 0);
        func_003D2DA0(&strip_b, 0, 0);
        func_003D2DA0(&strip_c, 0, 0);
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
        half_width.z = func_L39_005B4410(half, scale);
        wide_half_width.z = half_width.z * 6.0f;
    }
    matrix[3] = next;
    func_0038D028(&strip_a.m[2], &strip_a.m[2], &matrix[0]);
    func_0038D028(&strip_a.m[3], &strip_a.m[3], &matrix[0]);
}
/* localdecomp:end func_L39_00523D38 */
