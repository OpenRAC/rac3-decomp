#include "common.h"

/* NTSC-U counterpart of func_L39_006B7658 (src/levels/39_multiplayer_menu/L39_006B6A80.c): needs the SN assembler (@ps2as) for its float constants */
extern s32 D_001DDA34_sda;
extern s32 D_001DDA34_sda;
extern s32 D_001A4560[];
extern s32 D_001DDA34_sda;

/* localdecomp:start func_L39_006B4C30 */
typedef struct V_006B7658 {
    char _p0[0x14];
    void (*f14)(void *, s32);
    char _p1[0x4C];
    s32 (*f64)(void *);
    char _p2[0x5C];
    u8 *(*fC4)(void *);
} V_006B7658;
typedef struct O_006B7658 {
    char _p0[0x60];
    V_006B7658 *f60;
} O_006B7658;
typedef struct S_006B7658 {
    char _p0[0x110];
    O_006B7658 *f110;
    char _p1[0x4];
    O_006B7658 *f118;
    O_006B7658 *f11C;
} S_006B7658;

extern s32 D_001A4560[];
extern s32 D_001DDA34_sda;
__asm__(".extern D_L39_00247A74_006B4C30, 16");
extern s32 *D_L39_00247A74_006B4C30;
extern u8 D_L39_002492B0[];
s32 func_L39_00685798(s32, s32, s32);
s32 func_L39_006847C8(s32 *, s32, s32, s32, s32, f32);
extern s32 func_0037DF98(s32);
s32 func_00120884(u8 *);
void func_L39_00688750(void *, s32, s32);
s32 func_L39_006B4B08(void *);
extern void func_L01_0047D2B0(s32);

s32 func_L39_006B4C30(S_006B7658 *arg0) {
    s32 ret = 0;
    u8 *s1;
    u8 *s3;
    s32 r;
    s32 msg;

    if (D_001A4560[2] != 2) {
        s32 *d;
        func_L39_00685798(5, 0, 0);
        d = D_L39_00247A74_006B4C30;
        func_L39_006847C8(d, func_0037DF98(0x19D), 0, 4, 0, 0.4f);
    } else {
        s1 = arg0->f110->f60->fC4(arg0->f110);
        s3 = arg0->f11C->f60->fC4(arg0->f11C);
        r = arg0->f118->f60->f64(arg0->f118);
        if (func_00120884(s1) == 0) {
            func_L39_00688750(arg0, 0, 0);
            func_L39_006B4B08(arg0);
            msg = func_0037DF98(0x1B9D);
            func_L39_006847C8(D_L39_00247A74_006B4C30, (s32)D_L39_002492B0, msg, 4, 0, 0.6f);
            arg0->f110->f60->f14(arg0->f110, 7);
        } else if (r != 0 && func_00120884(s3) == 0) {
            func_L39_00688750(arg0, 3, 0);
            func_L39_006B4B08(arg0);
            msg = func_0037DF98(0x1B9E);
            func_L39_006847C8(D_L39_00247A74_006B4C30, (s32)D_L39_002492B0, msg, 4, 0, 0.6f);
            arg0->f11C->f60->f14(arg0->f11C, 7);
        } else {
            ret = 1;
            func_L39_00685798(4, 0, 0);
            D_001DDA34_sda = 6;
            func_L01_0047D2B0(10);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_006B4C30 */
