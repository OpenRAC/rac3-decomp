#include "common.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_3A25C0;

/* localdecomp:start func_L21_003A3BA0 */
#include "vu0.h"
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Emits two sprays of particles from a random point on a small ring in front of the moby, then
   uses up one of the remaining bursts and sets a random delay until the next. */
void func_L21_003A3BA0(u8 *moby)
{
    vu0_v4 offset;
    vu0_v4 velocity;
    vu0_v4 axis;
    f32 inverse_scale;
    f32 scale;
    f32 angle;
    u8 *pvars;
    s32 i;

    inverse_scale = 1.0f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    pvars = *(u8 **)(moby + 0x68);
    scale = inverse_scale * *(f32 *)(moby + 0x2C);
    angle = func_00382538();
    qzero(&offset);
    offset.x = func_0038D098(angle) * 1.1f;
    offset.y = func_0038D0B0(angle) * 1.1f + 1.1f;
    func_0038CE20(&offset, &offset, inverse_scale);
    for (i = 0; i < 2; i++) {
        func_0038CE20(&velocity, moby + 0xE0, func_003824E0(0.0f, 2.0f));
        func_0038CE20(&axis, moby + 0xC0, func_003824E0(-1.0f, 1.0f));
        vec_add_ab(&velocity, &axis, &velocity);
        func_0038CE20(&axis, moby + 0xD0, func_003824E0(-1.0f, 1.0f));
        vec_add_ab(&velocity, &axis, &velocity);
        func_0038CF68(&velocity, &velocity, func_003824E0(1.5f, 3.0f) * 0.020000001f);
        ((void (*)(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32))func_L02_003E2E38)(moby, &offset, 0.0f, &velocity, func_00382498(3, 6), i & 1, 0.040000003f, scale, 15.0f, 1.0f, 0);
    }
    *(s32 *)(pvars + 4) -= 1;
    *(s32 *)pvars = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L21_003A3BA0 */
