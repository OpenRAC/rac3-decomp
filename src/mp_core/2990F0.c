#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002990F0(s32 a);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002990F0 */
#include "vu0.h"
__asm__(".extern D_00243B18_002990F0, 4");
/* PAL: retail reaches the flag word through $gp (lw $2, -0x489C($gp)), which Ps2EeAs
   only does for a symbol it already knows is small. D_00243B18_002990F0 is the same
   address (0x1D8014) and carries the .extern size hint earlier in this file. */
extern s32 D_00243B18_002990F0;
extern void func_00280108(s32);
void func_002990F0(s32 a) {
    while (D_00243B18_002990F0 & a) {
        func_00280108(0x400);
    }
}
/* localdecomp:end func_002990F0 */
