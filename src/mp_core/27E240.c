#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027E240 */
extern u32 *D_002446A8_0027E240;
extern u32 *D_002441B4_0027E240;
extern u32 *D_002441B8_0027E240;
extern void func_0028B9A8();
extern s32 func_00299330_0027E240();
void func_0027E240(void) {
    D_002441B8_0027E240 = D_002446A8_0027E240;
    D_002446A8_0027E240 += 4;
    D_002441B4_0027E240[0] = 0x20000000;
    D_002441B4_0027E240[1] = (u32)D_002446A8_0027E240;
    D_002441B4_0027E240[2] = 0;
    D_002441B4_0027E240[3] = 0;
    func_0028B9A8();
    func_00299330_0027E240();
    D_002446A8_0027E240[0] = 0x20000000;
    D_002446A8_0027E240[1] = (u32)(D_002441B4_0027E240 + 4);
    D_002446A8_0027E240[2] = 0;
    D_002446A8_0027E240[3] = 0;
    D_002446A8_0027E240 += 4;
    D_002441B8_0027E240[0] = 0x20000000;
    D_002441B8_0027E240[1] = (u32)D_002446A8_0027E240;
    D_002441B8_0027E240[2] = 0;
    D_002441B8_0027E240[3] = 0;
}
/* localdecomp:end func_0027E240 */
TEXT_PADDING(2);
