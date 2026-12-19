#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_002950A0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002950A0 */
extern void func_00299158(s32, unsigned long);
extern void func_0027EDA8(s32, s32, s32, s32);
__asm__(".extern D_00243680, 4");
extern f32 D_00243680;

void func_002950A0(void)
{
    func_00299158(0x42, 0x8000000044UL);
    func_0027EDA8(0, 0, 0, (s32)(D_00243680 * 128.0f));
}
/* localdecomp:end func_002950A0 */

/* localdecomp:start func_002950F0 */
typedef struct {
    u16 a, count;
} State_0060B4C8;
extern State_0060B4C8 D_001FC340[];
extern s32 D_00241128, D_0024112C;
__asm__(".extern D_00243648, 4");
__asm__(".extern D_0024364C, 4");
__asm__(".extern D_00243664, 4");
extern s32 (*D_00243648)(s32);
extern void (*D_0024364C)(s32);
extern u32 D_00243664;
extern void func_0028F020(void);

s32 func_002950F0(s32 value)
{
    s32 result;
    D_00241128 = 6;
    D_001FC340[8].count++;
    result = D_00243648(value);
    if (D_00243664 & 16)
        func_0028F020();
    if (D_0024364C)
        D_0024364C(value);
    D_0024112C++;
    return result;
}
/* localdecomp:end func_002950F0 */
