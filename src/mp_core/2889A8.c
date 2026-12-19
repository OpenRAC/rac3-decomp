#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002889A8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_002403FC_002889A8;
__asm__(".extern D_002403FC_002889A8, 16");
/* PAL candidate for func_002889A8 (frontbin).

   Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides:
   the load with the high half in the register it loads into (the assembler's
   expansion, as in func_0039BE90 / func_0039C060), the store with lui $at
   (the .extern size hint keeps the global out of the small data area, so the
   assembler expands the reference, as in func_0039BBB8 / func_0039BC70). */

extern void func_00288920_002889A8();
extern s32 D_002403FC_002889A8;
__asm__(".extern D_002403FC_002889A8, 16");
void func_002889A8(void *a, s32 b, void *c) {
    s32 t;
    func_00288920_002889A8(a, b, c);
    t = D_002403FC_002889A8;
    D_002403FC_002889A8 = t | 0x4000;
}
/* localdecomp:end func_002889A8 */
