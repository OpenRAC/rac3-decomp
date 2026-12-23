#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031FC60 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"
#include "vu0.h"
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void bouncing_bomb_tint(u8 *a0);

/* localdecomp:start func_L01_0031F768 */
typedef int Q_0031FC60 __attribute__((mode(TI)));
typedef union { Q_0031FC60 q; f32 f[4]; } V_0031FC60;
void bouncing_bomb_tint(u8 *m) {
    extern s32 func_00388398(s32);
    V_0031FC60 color;
    u8 *p = *(u8 **)(m + 0x68);
    f32 t;
    f32 r, g, b;
    u32 c, d;
    if (p != 0) {
        color.q = 0;
        color.f[0] = 128.0f;
        color.f[1] = 128.0f;
        color.f[2] = 128.0f;
        color.f[3] = 255.0f;
        func_00388398((s32)(p + 0x10));
        t = (f32)*(s32 *)(p + 0x10) / 30.0f;
        r = (color.f[0] - 255.0f) * t + 255.0f;
        g = (color.f[1] - 64.0f) * t + 64.0f;
        b = (color.f[2] - 64.0f) * t + 64.0f;
        c = ((s32)g << 8) | 0xFF000000;
        d = ((s32)b << 16) | c;
        *(u32 *)(m + 0x78) = d | (s32)r;
    }
}
/* localdecomp:end func_L01_0031F768 */
