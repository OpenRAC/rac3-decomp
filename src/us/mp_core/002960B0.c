#include "common.h"

/* NTSC-U counterpart of func_002960C0 (src/mp_core/loading/splash.c), which config/us/map.tsv does not pair: 75 -> 90, 25 -> 30 (75.0f -> 90.0f, 25.0f -> 30.0f) */

/* localdecomp:start func_U_002960B0 */
typedef struct {
    s32 state;
    s32 timer;
    s32 f08;
    s32 f0C;
    s32 f10;
    f32 fade;
} Fade_002960C0;
extern Fade_002960C0 D_U_00244870 __attribute__((section(".sdata")));
extern s32 D_U_00240408[] __attribute__((section(".sdata")));
extern s32 D_U_0024E9D0[];
extern s32 func_U_00295BC8(void);
extern s32 func_U_002800C8(s32 *);
extern void func_U_00295CA0(f32);

s32 func_U_002960B0(s32 a0)
{
    s32 r = 0;

    if (func_U_00295BC8() != 0)
        D_U_00240408[1] = 0;
    switch (D_U_00244870.state) {
    case 0:
        if (func_U_002800C8(&D_U_00244870.timer) != 0) {
            D_U_00244870.state = 1;
            D_U_00244870.timer = 90;
        } else {
            D_U_00244870.fade = (f32)D_U_00244870.timer / 90.0f;
        }
        break;
    case 1:
        if (func_U_002800C8(&D_U_00244870.timer) != 0) {
            D_U_00244870.state = 2;
            D_U_00244870.timer = 30;
        }
        D_U_00244870.fade = 0.0f;
        break;
    case 2:
        r = 0;
        if (func_U_002800C8(&D_U_00244870.timer) != 0)
            r = a0;
        D_U_00244870.fade = 1.0f - (f32)D_U_0024E9D0[0] / 30.0f;
        break;
    }
    func_U_00295CA0(0.0f);
    return r;
}
/* localdecomp:end func_U_002960B0 */
