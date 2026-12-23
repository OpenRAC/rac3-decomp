#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0038E150(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_0038E150(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E150 */
/* the copy of func_0038E530 */
extern u8 *D_001D5B3C_0038E150 __asm__("D_001D5B3C");
extern u8 *D_001D5B3C_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 D_001D55C8_0038E150 __asm__("D_001D55C8");
extern u8 *D_001D5B3C_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 D_001D55E8_0038E150 __asm__("D_001D55E8");
extern s32 D_001D55C8_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *D_001D5B38_0038E150 __asm__("D_001D5B38");
extern u8 D_0031CFD0_0038E150[] __asm__("D_0031CFD0");
extern u8 *D_001D5B3C_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 D_001D55E8_0038E150 __asm__("D_001D55E8_0038E150");
extern s32 D_001D55C8_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *D_001D5B38_0038E150 __asm__("D_001D5B38_0038E150");
extern u8 D_0031CFD0_0038E150[] __asm__("D_0031CFD0_0038E150");
extern u8 D_0031CF50_0038E150[] __asm__("D_0031CF50");
extern u8 *D_001D5B3C_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 D_001D55E8_0038E150 __asm__("D_001D55E8_0038E150");
extern s32 D_001D55C8_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *D_001D5B38_0038E150 __asm__("D_001D5B38_0038E150");
extern u8 D_0031CFD0_0038E150[] __asm__("D_0031CFD0_0038E150");
extern u8 D_0031CF50_0038E150[] __asm__("D_0031CF50_0038E150");
extern s32 D_001D55C0_0038E150 __asm__("D_001D55C0");
extern s32 D_001D55C0_0038E150 __asm__("D_001D55C0_0038E150");
extern s32 D_001D55E8_0038E150 __asm__("D_001D55E8_0038E150");
extern u8 D_0031CF50_0038E150[] __asm__("D_0031CF50_0038E150");
extern u8 *D_001D5B3C_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 D_001D55C8_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *D_001D5B38_0038E150 __asm__("D_001D5B38_0038E150");
extern u8 D_0031CFD0_0038E150[] __asm__("D_0031CFD0_0038E150");
extern s32 D_001D55C4_0038E150 __asm__("D_001D55C4");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001D55E8, 4");
extern s32 D_001D55D0_0038E150[2] __asm__("D_001D55D0");
extern s32 D_001D55D8_0038E150[2] __asm__("D_001D55D8");
extern s32 D_001D55E0_0038E150[2] __asm__("D_001D55E0");
/* Selects font index as current: copies its header, glyph table and kerning data pointers and
   points at its texture and palette block tables. */
void func_0038E150(s32 index) {
    D_001D55E8_0038E150 = index;
    D_001D55C0_0038E150 = D_001D55D0_0038E150[index];
    D_001D55C4_0038E150 = D_001D55D8_0038E150[index];
    D_001D55C8_0038E150 = D_001D55E0_0038E150[index];
    D_001D5B38_0038E150 = D_0031CF50_0038E150 + index * 64;
    D_001D5B3C_0038E150 = D_0031CFD0_0038E150 + index * 64;
}
/* localdecomp:end func_0038E150 */

extern s32 D_001D55D0[];
extern s32 D_001D55D8[];
extern s32 D_001D55E0[];
extern s32 D_001D55C0;
extern s32 D_001D55C4_0038E150;
extern s32 D_001D55C8;
extern u8 D_0031CF50[];
extern u8 D_0031CFD0[];
extern u8 *D_001D5B38;
extern u8 *D_001D5B3C;
extern s32 D_001D55E8;
