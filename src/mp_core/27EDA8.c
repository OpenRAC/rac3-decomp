#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027EDA8 */
extern void func_00299158(s32, unsigned long);
extern s32 D_001FC450[];
extern u32 *D_002446A8_0027EDA8;
extern u8 D_001A3800[];
void func_0027EDA8(s32 a0, s32 a1, s32 a2, s32 a3) {
    func_00299158(0x4E, ((D_001FC450[2] >> 13) | 0x31000000) | (0x8000UL << 17));
    func_00299158(1, (long)a0 | ((long)a1 << 8) | ((long)a2 << 16) | ((long)a3 << 24));
    D_002446A8_0027EDA8[0] = 0x30000014;
    D_002446A8_0027EDA8[1] = (u32)D_001A3800;
    D_002446A8_0027EDA8[2] = 0;
    D_002446A8_0027EDA8[3] = 0x50000014;
    D_002446A8_0027EDA8 += 4;
    func_00299158(0x4E, 0x31000000 | (D_001FC450[2] >> 13));
}
/* localdecomp:end func_0027EDA8 */
