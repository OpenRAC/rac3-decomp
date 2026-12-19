#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0029F780(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0029ECD0(void *, s32, void *, s32, f32);
extern void func_0029E078(u8 *, s32, s32 *, u8 *);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_0029D3C8);
ASM_FUNC("asm/mp_core/handwritten", func_0029E078);
ASM_FUNC("asm/mp_core/handwritten", func_0029E1E0);
ASM_FUNC("asm/mp_core/handwritten", func_0029EC28);
ASM_FUNC("asm/mp_core/handwritten", func_0029ECD0);
LINKER_REMNANT("asm/mp_core/remnants", func_0029F600);
/* localdecomp:start func_0029F780 */
extern f32 D_00244930[];
extern s32 D_00244940[];
extern f32 D_00246230[];
extern f32 D_0027A530[];
extern void func_00280158(void *, s32);

/* Port of frontbin's func_003CEDF8 (the projection setup). */
void func_0029F780(void)
{
    f32 *v = D_00244930;
    f32 s = D_00246230[0];
    f32 a, ar1, b, c, r1, r2;
    b = v[1] * s;
    a = v[0] * s;
    r1 = 1.0f / (a - b);
    ar1 = a * r1;
    D_00244940[0] = (s32)(v[0] * 1024.0f);
    D_00244940[1] = (s32)(v[1] * 1024.0f);
    c = v[2] * s;
    D_00244940[2] = (s32)(v[2] * 1024.0f);
    r2 = 1.0f / (b - c);
    func_00280158(D_0027A530, 0x40);
    D_0027A530[13] = b * r2;
    D_0027A530[3] = a;
    D_0027A530[9] = ar1;
    D_0027A530[0] = r1 * 0.5f;
    D_0027A530[1] = -r1;
    D_0027A530[8] = b * r1 * -0.5f;
    D_0027A530[4] = r2 * 0.5f;
    D_0027A530[7] = b;
    D_0027A530[5] = -r2;
    D_0027A530[12] = c * r2 * -0.5f;
}
/* localdecomp:end func_0029F780 */
LINKER_REMNANT("asm/mp_core/remnants", func_0029F8C8);
