#include "common.h"

/* localdecomp:start func_L03_003D0598 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L03_003D02A0(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If func_L01_00447490 returns a record for the moby (probably a hit on it), breaks it apart
   with func_L03_003D02A0, leaving class 7888. */
void func_L03_003D0598(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0)) {
        func_L03_003D02A0(moby, 31, 1, 7888, 1, 1, 1, 0, 0xC050C020, -1.0f, 2.5f);
    }
}
/* localdecomp:end func_L03_003D0598 */

/* localdecomp:start func_L03_003D0608 */
#include "vu0.h"
typedef int Q_3D0608 __attribute__((mode(TI)));
typedef union { f32 f[4]; Q_3D0608 q; } V_3D0608_003D0608;
extern void func_003C4C18(void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00470668_003D0608(void *, void *, s32, f32);

static inline void copy_3D0608(V_3D0608_003D0608 *d, V_3D0608_003D0608 *s) { d->q = s->q; }

/* Throws count glares from a point offset along one axis of the moby's matrix (offsets scale
   with the moby), with the point jittered and each velocity along that axis plus a random
   sideways spread. The argument e is not used. */
void func_L03_003D0608(u8 *moby, s32 axis_row, s32 count, f32 forward_offset, f32 height_offset, f32 jitter, f32 spread, f32 e, f32 speed, f32 gravity) {
    V_3D0608_003D0608 velocity;
    V_3D0608_003D0608 pos;
    V_3D0608_003D0608 offset;
    s16 r = axis_row;
    s32 i;

    for (i = 0; i < count; i++) {
        pos.q = ((Q_3D0608 *)moby)[1];
        func_003C4C18(&pos, jitter);
        copy_3D0608(&offset, &((V_3D0608_003D0608 *)moby)[r + 12]);
        func_0038CF68(&offset, &offset, *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24/4] * forward_offset);
        pos.f[2] += *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24/4] * height_offset;
        vec_add_ab(&pos, &pos, &offset);
        copy_3D0608(&velocity, &((V_3D0608_003D0608 *)moby)[r + 12]);
        func_0038CE20(&velocity, &velocity, func_003824E0(speed * 0.5f, speed) * 0.0200000014f);
        velocity.f[0] += func_003824E0(-spread, spread);
        velocity.f[1] += func_003824E0(-spread, spread);
        func_L01_00470668_003D0608(&pos, &velocity, 0x32, gravity * 0.000400000019f);
    }
}
/* localdecomp:end func_L03_003D0608 */

/* localdecomp:start func_L03_003D07E0 */
extern void func_L03_003D0608(u8 *, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00382498(s32, s32);

/* Every 50 to 400 frames, throws a burst of 3 glares from the moby; the countdown is the
   halfword at +0x96. */
void func_L03_003D07E0(u8 *moby)
{
    if (*(u16 *)(moby + 150) == 0) {
        func_L03_003D0608(moby, 1, 3, -0.3f, 2.5f, 0.15f, 0.03f, 1.0f, -8.0f, 7.0f);
        *(u16 *)(moby + 150) = func_00382498(50, 400);
    }
    *(u16 *)(moby + 150) -= 1;
}
/* localdecomp:end func_L03_003D07E0 */
