#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00284400(void);
extern void func_00284380(s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00284380 */
extern u32 *D_002446A8;
extern u8 D_00229170[], D_002292C0[];
void func_00284380(s32 a) {
    if (D_002446A8 != 0) {
        D_002446A8[0] = 0x30000015;
        if (a == 0) D_002446A8[1] = (u32)D_00229170;
        else D_002446A8[1] = (u32)D_002292C0;
        D_002446A8[2] = 0;
        D_002446A8[3] = 0x50000015;
        D_002446A8 += 4;
    }
}
/* localdecomp:end func_00284380 */

/* localdecomp:start func_00284400 */
extern u32 *D_002446A8;
extern s32 D_00240408_00284400;
void func_00284400(void) {
    D_002446A8[0] = 0x30000009;
    D_002446A8[1] = (D_00240408_00284400 + 0xC0) & 0xFFFFFFF;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000009;
    D_002446A8 += 4;
}
/* localdecomp:end func_00284400 */
