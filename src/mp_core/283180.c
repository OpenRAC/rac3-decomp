#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002831A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00283180);
extern void func_00282438(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

/* localdecomp:start func_002831A0 */
void func_002831A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h)
{
    func_00282438(p, a, b, c, d, e, f, g, h);
}
/* localdecomp:end func_002831A0 */
LINKER_REMNANT("asm/mp_core/remnants", func_002831C0);

INCLUDE_ASM("asm/mp_core/nonmatchings/text", func_00283220);
LINKER_REMNANT("asm/mp_core/remnants", func_002833B0);
