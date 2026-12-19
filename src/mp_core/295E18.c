#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00295E18(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295E18 */
__asm__(".extern D_00243690, 4");
extern u32 *D_002446A8;
extern u8 D_00228C90[];
extern u8 D_00242940[];
extern s32 D_00243690;
void func_00295E18(void) {
    D_002446A8[0] = 0x30000002;
    D_002446A8[1] = (u32)&D_00243690;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000002;
    D_002446A8 += 4;
    D_002446A8[0] = 0x30000029;
    D_002446A8[1] = (u32)D_00228C90;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000029;
    D_002446A8 += 4;
    D_002446A8[0] = 0x30000003;
    D_002446A8[1] = (u32)D_00242940;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000003;
    D_002446A8 += 4;
}
/* localdecomp:end func_00295E18 */
