#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L21_003AFCF0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003AFCF0;
typedef struct {
    V4_003AFCF0 m[4];
    s32 c[4];
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_003AFCF0;
extern long func_00389598(s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback: draws a flat additive square (texture 0x65, half-diagonal 1.8) centered under
   the moby at the height of its joint 1, with its corners turned toward that joint. */
void func_L21_003AFCF0(u8 *moby) {
    S_003AFCF0 quad;
    V4_003AFCF0 joint_pos;
    V4_003AFCF0 center;
    V4_003AFCF0 corners[4];
    V4_003AFCF0 offset;
    s32 i;

    quad.x78 = func_00389598(0x65);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0xFF00000048L;
    quad.x70 = 0;
    quad.c[3] = 0xFFFF004F;
    quad.c[2] = 0xFFFF004F;
    quad.c[1] = 0xFFFF004F;
    quad.c[0] = 0xFFFF004F;
    quad.x50 = 0.0f;
    quad.x54 = 0.0f;
    quad.x58 = 1.0f;
    quad.x5C = 0.0f;
    quad.x60 = 0.0f;
    quad.x64 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    func_003C2F58(moby, 1, &joint_pos);
    *(u128_t *)&center = *(u128_t *)(moby + 0x10);
    center.z = joint_pos.z;
    for (i = 0; i < 4; i++) {
        f32 r = func_0038D160(joint_pos.x - *(f32 *)(moby + 0x10), joint_pos.y - *(f32 *)(moby + 0x14));
        f32 a = (f32)(i * 90) * 0.017453292f;
        offset.x = func_0038D098(func_0038DAB8(r, a)) * 1.8f;
        offset.y = func_0038D0B0(func_0038DAB8(func_0038D160(joint_pos.x - *(f32 *)(moby + 0x10), joint_pos.y - *(f32 *)(moby + 0x14)), a)) * 1.8f;
        offset.z = 0;
        vec_add_ab(&corners[i], &center, &offset);
    }
    quad.m[0] = corners[0];
    quad.m[2] = corners[1];
    quad.m[3] = corners[2];
    quad.m[1] = corners[3];
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L21_003AFCF0 */
