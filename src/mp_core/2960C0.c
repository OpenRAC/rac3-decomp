#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002960C0 */
typedef struct {
    s32 state;
    s32 timer;
    s32 f08;
    s32 f0C;
    s32 f10;
    f32 fade;
} Fade_002960C0;
extern Fade_002960C0 D_00244670 __attribute__((section(".sdata")));
extern s32 D_00240288[] __attribute__((section(".sdata")));
extern s32 D_0024E7D0[];
extern s32 func_00295BD8(void);
extern s32 func_00280088(s32 *);
extern void func_00295CB0(f32);

s32 func_002960C0(s32 a0)
{
    s32 r = 0;

    if (func_00295BD8() != 0)
        D_00240288[1] = 0;
    switch (D_00244670.state) {
    case 0:
        if (func_00280088(&D_00244670.timer) != 0) {
            D_00244670.state = 1;
            D_00244670.timer = 75;
        } else {
            D_00244670.fade = (f32)D_00244670.timer / 75.0f;
        }
        break;
    case 1:
        if (func_00280088(&D_00244670.timer) != 0) {
            D_00244670.state = 2;
            D_00244670.timer = 25;
        }
        D_00244670.fade = 0.0f;
        break;
    case 2:
        r = 0;
        if (func_00280088(&D_00244670.timer) != 0)
            r = a0;
        D_00244670.fade = 1.0f - (f32)D_0024E7D0[0] / 25.0f;
        break;
    }
    func_00295CB0(0.0f);
    return r;
}
/* localdecomp:end func_002960C0 */
