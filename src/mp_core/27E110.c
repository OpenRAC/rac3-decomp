#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027E110 */
extern s32 D_002441B4_0027E110;
extern s32 D_002446A8_0027E110;
extern s32 D_002441C0;
extern long D_00246700_0027E110[];
extern s32 D_00244420_0027E110;
extern s32 D_0024442C_0027E110;
extern volatile s32 D_00244430_0027E110;
extern s32 D_002441BC;
extern s32 D_002402F4_0027E110;
extern s32 D_002402F0_0027E110;
extern unsigned long D_00241B30, D_00241B38;
extern s32 D_00241B40;
extern s32 D_001FC450_0027E110[];
__asm__(".extern D_002441BC, 4");
__asm__(".extern D_00241B30, 8");
__asm__(".extern D_00241B38, 8");
__asm__(".extern D_00241B40, 4");
extern void func_00280D80(void);
void func_0027E110(s32 a) {
    s32 n;
    s32 t;
    s32 u;
    s32 i;
    s32 c;
    s32 j;
    long *p;
    t = D_002446A8_0027E110;
    D_002441B4_0027E110 = t;
    t += 0x10;
    D_002446A8_0027E110 = t;
    u = D_002402F4_0027E110;
    n = D_002441C0;
    D_002402F0_0027E110 = u;
    D_002441BC = 0;
    if (n > 0) {
        p = D_00246700_0027E110;
        for (c = n; c != 0; c--) {
            *p = 0;
            p += 2;
        }
    }
    D_00241B30 = 0;
    D_00241B38 = 0;
    D_00241B40 = 0;
    if (a == 0) {
        for (i = 0; i < *(s32 *)(D_00244420_0027E110 + 0x44); i++) {
            u16 *h = (u16 *)((i << 3) + D_0024442C_0027E110 + 4);
            if (*h >= (D_001FC450_0027E110[1] >> 8)) {
                *h = 0;
            }
        }
        for (j = 0; j < *(s32 *)(D_00244420_0027E110 + 0x24); j++) {
            *(u16 *)(D_00244430_0027E110 + j * 8 + 4) = 0;
        }
    }
    func_00280D80();
}
/* localdecomp:end func_0027E110 */
