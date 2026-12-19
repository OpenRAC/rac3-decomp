#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00292D88(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292CB0 */
#include "vu0.h"
extern u32 *D_002446A8;
extern s32 D_00241480;
extern s32 D_00241484;
extern u8 D_0022C010[];
extern u8 D_0022C8B0[];
void func_00292CB0(void) {
    D_002446A8[0] = (D_00241480 >> 4) | 0x30000000;
    D_002446A8[1] = (u32)D_0022C010;
    D_002446A8[2] = 0;
    D_002446A8[3] = (D_00241480 >> 4) | 0x50000000;
    D_002446A8 += 4;
    D_002446A8[0] = (D_00241484 >> 4) | 0x30000000;
    D_002446A8[1] = (u32)D_0022C8B0;
    D_002446A8[2] = 0;
    D_002446A8[3] = (D_00241484 >> 4) | 0x50000000;
    D_002446A8 += 4;
}
/* localdecomp:end func_00292CB0 */

/* localdecomp:start func_00292D88 */
typedef struct { u8 pad[0x150]; s16 h150; s16 h152; } S_1CFEC0;
extern S_1CFEC0 D_00228580;
extern s32 D_0024148C;
extern s32 D_00241488;
extern void func_00291780();
extern void func_00292C40();
void func_00292D88(void) {
    S_1CFEC0 *p = &D_00228580;
    D_00241488 = p->h150;
    D_0024148C = p->h152;
    func_00291780();
    func_00292C40();
}
/* localdecomp:end func_00292D88 */
