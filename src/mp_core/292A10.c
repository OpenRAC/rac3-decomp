#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292A10 */
#include "vu0.h"
__asm__(".extern D_002414BC_00292A10, 4");
extern s32 D_00241488_00292A10;
extern s32 D_0024148C_00292A10;
extern s32 D_002414B0_00292A10;
extern s32 D_002414B8_00292A10;
extern s32 D_002414BC_00292A10;
extern s32 D_00241480_00292A10;
extern u8 D_0022C010_00292A10[];
extern void func_00290D00(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_002912A0();
void func_00292A10(void) {
    u8 *p;
    unsigned long *q = (unsigned long *)D_0022C010_00292A10;
    q[0] = 0x5000000000000001UL;
    q[1] = 0xEEEEEEEEEEEEEEEEUL;
    q[2] = 0;
    q[3] = 0x3F;
    q[4] = 0xA0000000A0UL;
    q[5] = 0x19;
    q[6] = 0x100000000UL;
    q[7] = 0x4F;
    q[8] = 0x60;
    q[9] = 0x15;
    q[10] = 5;
    q[11] = 9;
    p = D_0022C010_00292A10 + 0x60;
    func_00290D00(&p, D_002414B8_00292A10, D_00241488_00292A10, D_0024148C_00292A10, D_002414B0_00292A10, 0x100, 0x100);
    func_002912A0((s32)&p, D_002414B0_00292A10, D_002414BC_00292A10);
    func_002912A0((s32)&p, D_002414B0_00292A10, D_002414BC_00292A10);
    D_00241480_00292A10 = p - D_0022C010_00292A10;
}
/* localdecomp:end func_00292A10 */
