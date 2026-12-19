#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00288A60 */
/* func_00288A60 (boot_elf), PAL.
   The only change from the US draft is the `.extern` size hint below: retail stores the
   argument through $gp (sw $4, -0x65C0($gp)), and with @ps2as the file is assembled by
   SN's Ps2EeAs, which reaches a global through $gp only when it knows the global's size
   (the same idiom the neighbouring blocks of src/boot_elf/text/39BE18.c use for
   D_001D62F4, D_001D62F8, D_001D6300, ...). Without the hint the store is
   lui $at, 0x1d / sw $a0, 0x62f0($at) (hi/lo), which is one instruction too many and
   shifts the branch offset. It declares a size; it generates no code. */

extern s32 D_002403FC_00288A60;
extern s32 D_00242360;
__asm__(".extern D_00242360, 4");
s32 func_00288A60(u32 a) {
    if (a >= 4) return 0;
    D_00242360 = a;
    D_002403FC_00288A60 |= 0x1000;
    return 1;
}
/* localdecomp:end func_00288A60 */
