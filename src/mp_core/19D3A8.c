#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0019D500(u32 seed);
extern s32 func_0019D510(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s32 func_0019D3A8(void);
extern s32 func_0019D420(s32 decoder);
extern void func_0019D490(void);
/* --- end of declarations from other files --- */

extern u8 D_002406E0[];
extern u8 D_002406E8[] __attribute__((section(".sdata")));
/* Linker name of the first of the three decoder state words. */
extern s32 D_002417A8;

/* localdecomp:start func_0019D3A8 */
s32 func_0019D3A8(void)
{
    s32 i;
    s32 decoder = -1;

    for (i = 0; i < 3; i++) {
        if (!D_002406E0[i] && !D_002406E8[i]) {
            decoder = i;
            break;
        }
    }
    return decoder;
}
/* localdecomp:end func_0019D3A8 */

/* localdecomp:start func_0019D420 */
s32 func_0019D420(s32 decoder)
{
    if ((&D_002417A8)[decoder] == 1) {
        if (!D_002406E0[decoder] && !D_002406E8[decoder]) {
            return 1;
        }
        return 0;
    }
    if (!D_002406E0[decoder]) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0019D420 */

/* localdecomp:start func_0019D490 */
void func_0019D490(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((&D_002417A8)[i] == 1 && D_002406E0[i] == 0) {
            if (D_002406E8[i] == 0) {
                (&D_002417A8)[i] = 0;
            } else {
                D_002406E8[i]--;
            }
        }
    }
}
/* localdecomp:end func_0019D490 */

ASM_FUNC("asm/mp_core/handwritten", func_0019D500);
ASM_FUNC("asm/mp_core/handwritten", func_0019D510);
