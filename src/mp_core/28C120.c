#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_0028C120);
ASM_FUNC("asm/mp_core/handwritten", func_0028C148);
ASM_FUNC("asm/mp_core/handwritten", func_0028C188);

/* localdecomp:start func_0028C1C0 */
void func_0028C1C0(void) {
}
/* localdecomp:end func_0028C1C0 */

/* localdecomp:start func_0028C1C8 */
extern s32 D_00241128;
extern s32 D_00241D60;
extern s32 D_00241D5C;
extern s32 D_002424B0;
extern s32 D_002424B4;
extern s32 D_002424B8;
extern u8 *D_002424C0;
extern f32 D_002460B0[];
extern void func_00298C78(void);
extern void func_0027BD90(s32, s32, s32, f32, f32, f32, f32);
extern void func_0027D2E8(void);
extern void func_00298AD8(s32);
extern void func_00299658(s32);
void func_0028C1C8(void) {
    s32 a = D_00241128;
    s32 t;
    u8 *v;
    s32 s;
    D_00241D5C = a;
    if (D_00241D60 == -2) return;
    t = D_002424B0;
    if (t > 0) {
        D_002424B0 = t - 1;
        return;
    }
    switch (a) {
    case 1:
        func_00298C78();
        D_002460B0[0] = 0.62f;
        func_0027BD90(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_0027D2E8();
        break;
    case 0:
    case 2:
    case 4:
    case 18:
        break;
    }
    switch (D_00241D60) {
    case 1:
        func_00298AD8(D_002424B8);
        v = D_002424C0;
        break;
    case 18:
        func_00299658(D_002424B4);
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    default:
        v = D_002424C0;
        break;
    }
    if (v) *v = 1;
    s = D_00241D60;
    D_00241D60 = -2;
    D_00241128 = s;
    D_002424C0 = 0;
}
/* localdecomp:end func_0028C1C8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0028C310);
