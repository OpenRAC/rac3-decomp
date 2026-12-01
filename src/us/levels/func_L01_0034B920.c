/* NTSC-U counterpart of func_L01_0034C378 (src/levels/shared/L01_00348620.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x228];
    s32 w228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} G_0034C300;
extern G_0034C300 D_L01_001E7600;

/* localdecomp:start func_L01_0034B920 */
extern u8 D_L01_001DFA64_0034B920;
extern u8 D_L01_001DFA65;
extern u8 D_L01_001DFA66;
extern f32 D_L01_001DFA68_0034B920;
extern f32 D_L01_001DFA6C;
extern f32 D_L01_001DFA70;
extern f32 D_L01_001DFA74;
void func_L01_0034B920(u8 *obj)
{
    extern void func_00388398(s32 *);
    extern void func_L01_003FFAC8_0034B920(void);
    f32 t, r, g, b, a, x, y, z;
    if (*(s32 *)(obj + 0x4C) > 0) {
        func_00388398((s32 *)(obj + 0x4C));
        t = (f32)*(s32 *)(obj + 0x4C) / 30.0f;
        r = D_L01_001DFA64_0034B920;
        g = D_L01_001DFA65;
        b = D_L01_001DFA66;
        a = D_L01_001DFA68_0034B920;
        x = D_L01_001DFA6C;
        y = D_L01_001DFA70;
        z = D_L01_001DFA74;
        r += (255.0f - r) * t;
        g += (255.0f - g) * t;
        b += (255.0f - b) * t;
        a += (0.0f - a) * t;
        D_L01_001E7600.w250 = (s32)r;
        D_L01_001E7600.w254 = (s32)g;
        D_L01_001E7600.w258 = (s32)b;
        *(f32 *)&D_L01_001E7600.w228 = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (*(f32 *)(obj + 0x48) * 1024.0f * 0.4f - x) * t;
        D_L01_001E7600.f238 = y;
        D_L01_001E7600.f23C = z;
        D_L01_001E7600.f22C = x;
        func_L01_003FFAC8_0034B920();
    }
}
/* localdecomp:end func_L01_0034B920 */
