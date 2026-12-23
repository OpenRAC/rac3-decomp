#include "common.h"

/* localdecomp:start func_L11_003BDED0 */
typedef int q_3BDED0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BDED0;
/* No size hint for the three level tables: gcc treats them as small data (one-insn `la`),
   Ps2EeAs does not know their size and expands each `la` to lui/addiu. */
extern V4_3BDED0 D_L11_001E1120[] __attribute__((section(".sdata")));
extern q_3BDED0 D_L11_001E1150[] __attribute__((section(".sdata")));
extern s32 D_L11_001E1168[] __attribute__((section(".sdata")));
extern u8 D_L11_001E1720[];
extern s32 D_L11_001E1160;
extern s32 D_L11_001E5AF4[];
extern q_3BDED0 D_001DE3C0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DE3C0_sda, 4");
extern void func_0038D570(void *, void *);
extern s32 func_00382468(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D9740(void *, s32, s32, f32, s32, s32);

/* Draw callback: draws ten domes spreading out from a fixed point, each growing and fading over
   120 frames, 12 frames apart, in a random red to green tint picked anew each cycle. */
void func_L11_003BDED0(void *unused)
{
    s32 i, j, k, phase, next_phase, age, scene_frame, frame, red;
    f32 growth, alpha;

    func_0038D570(D_L11_001E1120, D_L11_001E1720);
    scene_frame = D_L11_001E5AF4[0];
    if (scene_frame == 1) {
        D_L11_001E1160 = 1;
        for (j = 0; j < 10; j++)
            D_L11_001E1168[j] = func_00382468(0x14) * 12;
    }
    frame = D_L11_001E1160;
    frame++;
    D_L11_001E1160 = frame;
    if (frame >= 120)
        D_L11_001E1160 = 0;

    phase = D_L11_001E1160;
    for (i = 0; i < 10; i++) {
        next_phase = phase + 12;
        age = phase % 120;
        alpha = (f32)(120 - age) * 0.2f;
        growth = (f32)age * 0.1f;
        for (k = 0; k < 3; k++)
            func_0038CF68(&D_L11_001E1120[k], &D_L11_001E1120[k], growth + 76.0f);
        D_L11_001E1150[0] = D_001DE3C0_sda[0];
        red = D_L11_001E1168[i];
        func_003D9740(D_L11_001E1120, 0x1E, ((s32)alpha << 24) | ((240 - red) << 8) | red, 0.0f, 10, 1);
        phase = next_phase;
        if (next_phase >= 120) {
            phase = next_phase - 120;
            D_L11_001E1168[i] = func_00382468(0x14) * 12;
        }
    }
}
/* localdecomp:end func_L11_003BDED0 */

/* localdecomp:start func_L11_003BE100 */
__asm__(".extern D_L11_001DEA50, 16");
__asm__(".extern D_L11_001DE3D0_003BE100, 16");
__asm__(".extern D_L11_001DE3D0, 4");
extern f32 D_L11_001DEA50[] __attribute__((section(".sdata")));
extern f32 D_L11_001DE3D0;
extern f32 D_L11_001DE3D0_003BE100[] __attribute__((section(".sdata")));
extern void func_L11_003BDED0(void *);
extern void func_L01_00404808(void (*)(void *), s32);

/* Moby update: keeps the draw distance at its maximum and queues the dome effect while the first
   two words at D_L11_001DEA50 match those at D_L11_001DE3D0. */
void func_L11_003BE100(u8 *moby)
{
    if (moby[0x30] != 0xFF) {
        moby[0x30] = 0xFF;
    }
    if (D_L11_001DEA50[0] == D_L11_001DE3D0 && D_L11_001DEA50[1] == D_L11_001DE3D0_003BE100[1]) {
        func_L01_00404808(func_L11_003BDED0, 0);
    }
}
/* localdecomp:end func_L11_003BE100 */
