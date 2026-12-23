#include "common.h"

/* NTSC-U counterpart of func_L39_0053D838 (src/levels/shared/L39_0053D7E0.c). */
/* localdecomp:start func_L39_0053D098 */
typedef struct {
    u8 pad0[0x40];
    s32 f40[2];
    u8 pad48[0x88 - 0x48];
    s32 f88[2];
} E_0053D838;

typedef struct {
    u8 pad[0x20C];
    E_0053D838 *f20C;
} T_0053D838;

extern T_0053D838 D_L39_00352A40;
extern s32 func_L39_0053D048(s32 a0);
extern s32 func_L39_0053D070(u8 *a0);
__asm__(".extern D_L39_0024C05C, 16");
extern u8 *D_L39_0024C05C;

s32 func_L39_0053D098(u8 *a0) {
    s32 r = 90;
    u8 *p = 0;
    s32 a;
    s32 b;

    if (D_L39_00352A40.f20C->f88[0] == *(s32 *)(a0 + 0x2548)) {
        p = D_L39_0024C05C + (D_L39_00352A40.f20C->f40[0] << 8);
    } else if (D_L39_00352A40.f20C->f88[1] == *(s32 *)(a0 + 0x2548)) {
        p = D_L39_0024C05C + (D_L39_00352A40.f20C->f40[1] << 8);
    }
    if (p != 0) {
        a = func_L39_0053D070(p);
        b = func_L39_0053D048((s32)p);
        if (b) {
            r = 210;
        }
        if (a) {
            r += 120;
        }
        if (a && b) {
            r += 120;
        }
    }
    return r;
}
/* localdecomp:end func_L39_0053D098 */
