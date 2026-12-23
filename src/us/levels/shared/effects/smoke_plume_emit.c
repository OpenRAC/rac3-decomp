/* NTSC-U counterpart of func_L41_0041BAF8 (src/levels/shared/L41_0041B9C8.c). */
#include "common.h"
#include "vu0.h"
extern s32 *D_L41_002412A0;
extern s32 func_L39_005BC958(void *, s32, f32);


/* localdecomp:start func_L41_0041B230 */
extern f32 D_L41_0024A280[];
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *func_L01_004633E8(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 func_L39_005B24C8(s32, s32);
extern f32 func_L39_005B2510(f32, f32);
extern f32 func_L39_005B2568(f32, f32);

void func_L41_0041B230(f32 *pos, s32 count, u32 arg2, f32 scale) {
    vu0_v4 probe;
    vu0_v4 p2;
    vu0_v4 dir;
    s32 sign = 1;
    s32 i;
    f32 ang;
    f32 r;
    f32 a;
    f32 b;
    u8 *p;
    u8 *q;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (func_L39_005BC958(&probe, 0, 128.0f) != -1) {
        ang = func_00388A28(D_L41_0024A280[0] - pos[0], D_L41_0024A280[1] - pos[1]);
        if (!(*D_L41_002412A0 < 3)) {
            count /= 3;
        }
        for (i = 0; i < count; i++) {
            sign = -sign;
            p2.x = pos[0] + func_L39_005B2568(0.0f, 1.0f) * scale;
            p2.y = pos[1] + func_L39_005B2568(0.0f, 1.0f) * scale;
            p2.z = pos[2] + func_L39_005B2568(0.0f, 1.0f) * scale;
            r = func_L39_005B2510(0.0166666675f, 0.0333333351f) * scale;
            a = func_L39_005B2568(0.0f, 1.3962634f);
            b = func_00389380(ang, func_L39_005B2568(0.0f, 1.5707964f));
            func_0037E4B8(&dir, r, b, a);
            p = func_L01_004633E8(&p2, 0.0f, 1.0f, 1.05f, scale * 1.5f * 210000.0f, sign, &dir, arg2, 0);
            if (p != 0) {
                q = p + 0x20;
                *(s16 *)(p + 0xA) = (func_L39_005B24C8(40, 70));
                p[9] = 0x44;
                *(s32 *)(q + 4) = 3;
                *(f32 *)(q + 0x1C) = (f32)((func_L39_005B24C8(1, 10)));
                q[0xA] = 0x40;
                p[3] = 0x44;
                q[0xB] = p[0xA];
            }
        }
    }
}
/* localdecomp:end func_L41_0041B230 */
