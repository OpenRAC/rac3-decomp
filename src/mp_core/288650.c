#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00288650 */
typedef struct { u8 pad[0x15C]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } S_396BC0;
extern S_396BC0 D_001A43E0_00288650;
extern s32 D_002403FC_00288650;
extern s32 D_002403F8_00288650;
void func_00288650(void) {
    S_396BC0 *s = &D_001A43E0_00288650;
    D_002403FC_00288650 &= ~4;
    if (s->f15C == 2 && s->f164 < 0) {
        if (s->f16C != 0) {
            D_002403FC_00288650 |= 0x40;
            D_002403F8_00288650 = 0x16;
        } else {
            D_002403F8_00288650 = s->f15C;
        }
    }
}
/* localdecomp:end func_00288650 */
