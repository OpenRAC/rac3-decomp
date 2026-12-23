#include "common.h"

/* localdecomp:start func_L16_003E8330 */
typedef int q_003E8330 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E8330;

extern f32 D_L16_001DF60C;
extern f32 D_L16_001DF610;
extern f32 D_L16_001DF614;
__asm__(".extern D_L16_001DF60C, 4");
__asm__(".extern D_L16_001DF610, 4");
__asm__(".extern D_L16_001DF614, 4");

extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Sends two sprays of particles from the moby in opposite z directions with some random sideways
   velocity, then stores a random delay of 90 to 180 sixtieths, converted to frames, in its
   private data. */
void func_L16_003E8330(u8 *moby) {
    V4_003E8330 point;
    V4_003E8330 velocity;
    V4_003E8330 velocity_local;
    q_003E8330 zero;
    f32 scale;
    s32 *delay;
    s32 count;
    u8 *matrix;

    scale = 1.0f / D_L16_001DF614;
    zero = 0;
    *(q_003E8330 *)&velocity_local = zero;
    *(q_003E8330 *)&velocity = zero;
    matrix = moby + 0xC0;
    delay = *(s32 **)(moby + 0x68);
    velocity_local.x = 0.040000003f;
    velocity.y = D_L16_001DF60C * scale;
    velocity.z = D_L16_001DF610 * scale;
    point = velocity;
    velocity_local.y = func_003824E0(-1.0f, 1.0f) * 0.020000001f;
    velocity_local.z = -0.040000003f;
    velocity = velocity_local;
    func_0038D000(&velocity, &velocity, matrix);
    count = func_00382498(3, 6);
    func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, 0, 0, 0.040000003f, 2.5f, 15.0f, 1.0f);
    velocity.x = 0.040000003f;
    velocity.y = func_003824E0(-1.0f, 1.0f) * 0.020000001f;
    velocity.z = -0.048000004f;
    func_0038D000(&velocity, &velocity, matrix);
    count = func_00382498(3, 6);
    func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, 3, 0, 0.040000003f, 2.5f, 15.0f, 1.0f);
    count = func_00382498(0x5A, 0xB4);
    *delay = (count * 5 + 2) / 6;
}
/* localdecomp:end func_L16_003E8330 */
