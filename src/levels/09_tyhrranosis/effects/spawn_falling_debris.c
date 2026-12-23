#include "common.h"

/* localdecomp:start func_L09_003F1840 */
#include "vu0.h"
/* func_L09_003F1840: log
 * - first wording after func_L01_003E32F8's call of func_L01_003298C8: 124 (with --as ps2as)
 * - v.z = 345, b.z = random, qzero for the bare sq $0: 123; &b in a temporary (retail keeps it in $s4): 21
 * - s *= random; v.x += s: 13; separate sin and cos variables: MATCH (with --as ps2as)
 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003F1840;
typedef struct { f32 x, y, z, w; } W4_003F1840;

extern W4_003F1840 D_L09_001DF570;
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_003298C8(V4_003F1840 *a, V4_003F1840 *b, s32 c, s32 d, s32 e, s32 f, W4_003F1840 *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns one falling piece of debris at a random point around the moby, always from height 345,
   with a random downward speed, color, life and scale. */
void func_L09_003F1840(u8 *moby) {
    V4_003F1840 velocity;
    V4_003F1840 position;
    W4_003F1840 w;
    f32 scale;
    f32 angle;
    f32 min_radius;
    f32 x_offset;
    f32 y_offset;
    s32 colour;
    s32 flag;
    s32 n;
    u8 *debris;
    V4_003F1840 *velocity_ptr;

    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    colour = 0x44925;
    angle = func_00382538();
    position = *(V4_003F1840 *)(moby + 0x10);
    x_offset = func_0038D098(angle);
    scale = scale * 8.0f;
    min_radius = scale * 0.5f;
    x_offset *= func_003824E0(min_radius, scale);
    position.x += x_offset;
    y_offset = func_0038D0B0(angle);
    y_offset *= func_003824E0(min_radius, scale);
    position.y += y_offset;
    velocity_ptr = &velocity;
    qzero(velocity_ptr);
    position.z = 345.0f;
    velocity.z = func_003824E0(-3.0f, -0.5f) * 0.020000001f;
    if (func_00382468(3) != 0) {
        colour = 0xC3F24;
    }
    w = D_L09_001DF570;
    flag = func_00382468(5) == 0;
    n = func_00382498(0x4B, 0x7D);
    debris = func_L01_003298C8(&position, velocity_ptr, n, flag, 0, colour, &w, 0, 0x96, 0x96, 1.0f, func_003824E0(3.0f, 18.0f));
    if (debris != 0) {
        *(f32 *)(debris + 0x2C) = *(f32 *)(*(u8 **)(debris + 0x24) + 0x24) * func_003824E0(2.0f, 4.0f);
    }
}
/* localdecomp:end func_L09_003F1840 */
