#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287D00 */
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_00242370_00287D00, 4");
extern s32 D_002403F8_00287D00;
extern s32 (*D_00242370_00287D00)();
typedef struct { u8 pad0[0x16C]; s32 f16C; u8 pad170[0xC]; s32 f17C; } S_00142430_00396248_00396248;
extern S_00142430_00396248_00396248 D_001A43E0_00287D00[];

void func_00287D00(void) {
    if (D_00242370_00287D00 != 0) {
        D_00242370_00287D00();
        D_00242370_00287D00 = 0;
    }
    if (D_001A43E0_00287D00->f16C == 0) {
        D_001A43E0_00287D00->f17C = 1;
    }
    D_002403F8_00287D00 = 1;
}
/* localdecomp:end func_00287D00 */
