#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292FF0 */
extern u32 *D_002446A8_00292FF0;
extern u32 *D_00244570_00292FF0;
extern u32 *D_00244574_00292FF0;
extern s32 D_002402F0_00292FF0;
extern s32 D_002402F4_00292FF0;
extern void func_0028B9A8();
extern void func_00299330();
/* from frontbin's func_00389370 */
__asm__(".extern D_00244570_00292FF0, 16");
__asm__(".extern D_002446A8_00292FF0, 16");
__asm__(".extern D_00244574_00292FF0, 16");
__asm__(".extern D_002402F0_00292FF0, 16");
__asm__(".extern D_002402F4_00292FF0, 16");
void func_00292FF0(void) {
    u32 *p = D_002446A8_00292FF0;
    D_00244574_00292FF0 = p;
    p += 4;
    D_002446A8_00292FF0 = p;
    D_00244570_00292FF0[0] = 0x20000000;
    D_00244570_00292FF0[1] = (u32)D_002446A8_00292FF0;
    D_00244570_00292FF0[2] = 0;
    D_00244570_00292FF0[3] = 0;
    func_0028B9A8();
    func_00299330();
    D_002446A8_00292FF0[0] = 0x20000000;
    D_002446A8_00292FF0[1] = (u32)(D_00244570_00292FF0 + 4);
    D_002446A8_00292FF0[2] = 0;
    D_002446A8_00292FF0[3] = 0;
    D_002446A8_00292FF0 += 4;
    D_00244574_00292FF0[0] = 0x20000000;
    D_00244574_00292FF0[1] = (u32)D_002446A8_00292FF0;
    D_00244574_00292FF0[2] = 0;
    D_00244574_00292FF0[3] = 0;
    D_002402F0_00292FF0 = D_002402F4_00292FF0;
}
/* localdecomp:end func_00292FF0 */
