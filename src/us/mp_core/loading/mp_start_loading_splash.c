#include "common.h"

/* NTSC-U version of func_00296050 (src/mp_core/loading/start_loading_splash.c): 75 -> 90 */

/* localdecomp:start func_U_00296040 */
typedef struct {
    s32 state;
    s32 timer;
    s32 f08;
    s32 f0C;
    s32 f10;
    f32 fade;
} Fade_002960C0;
extern Fade_002960C0 D_U_00244870 __attribute__((section(".sdata")));
extern s32 func_U_0027BD10(s32, s32);
extern void func_U_00294A48(s32, s32);

s32 func_U_00296040(s32 value) {
    D_U_00244870.f08 = value;
    D_U_00244870.fade = 1.0f;
    D_U_00244870.timer = 90;
    D_U_00244870.state = 0;
    D_U_00244870.f0C = 0;
    D_U_00244870.f10 = func_U_0027BD10(0x1A, 0x23);
    func_U_00294A48(0, 0);
    return 1;
}
/* localdecomp:end func_U_00296040 */
