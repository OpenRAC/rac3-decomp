#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001202D8();
extern s32 func_001202D8(void *);
extern s32 func_00120884();
/* --- end of declarations from other files --- */

/* localdecomp:start func_001202D8 */
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;

extern s32 func_001191E0(void *, s32);

s32 func_001202D8(void *cookie) {
    F_118838 *ptr = cookie;
    return func_001191E0(ptr->data, ptr->file);
}
/* localdecomp:end func_001202D8 */
ASM_FUNC("asm/mp_core/handwritten", func_001202F4);
/* MMI byte search using pcpyld, pxor, psubb and packed masks. */
ASM_FUNC("asm/mp_core/handwritten", func_00120420);
ASM_FUNC("asm/mp_core/handwritten", func_001205B0);
ASM_FUNC("asm/mp_core/handwritten", func_001206F4);
/* localdecomp:start func_00120808 */
u32 func_00120808(const char *s1, const char *s2) {
    const char *s = s1;
    const char *c;

    while (*s1) {
        for (c = s2; *c; c++) {
            if (*s1 == *c)
                break;
        }
        if (*c)
            break;
        s1++;
    }
    return s1 - s;
}
/* localdecomp:end func_00120808 */
ASM_FUNC("asm/mp_core/handwritten", func_00120884);
TEXT_FILL(1);
/* MMI string scan using quadword loads, pcpyld, psubb and pnor. */
ASM_FUNC("asm/mp_core/handwritten", func_001209C0);
TEXT_FILL(1);
