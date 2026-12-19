#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00296050 */
typedef struct {
    s32 state;
    s32 timer;
    s32 f08;
    s32 f0C;
    s32 f10;
    f32 fade;
} Fade_002960C0;
extern Fade_002960C0 D_00244670 __attribute__((section(".sdata")));
extern s32 func_0027BCD0(s32, s32);
extern void func_00294A58(s32, s32);

s32 func_00296050(s32 value) {
    D_00244670.f08 = value;
    D_00244670.fade = 1.0f;
    D_00244670.timer = 75;
    D_00244670.state = 0;
    D_00244670.f0C = 0;
    D_00244670.f10 = func_0027BCD0(0x1A, 0x23);
    func_00294A58(0, 0);
    return 1;
}
/* localdecomp:end func_00296050 */
