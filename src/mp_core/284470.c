#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002844D0(s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00284470 */
extern u32 *D_002446A8;
extern u8 D_00228A30[];
void func_00284470(void) {
    D_002446A8[0] = 0x30000026;
    D_002446A8[1] = (u32)D_00228A30;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000026;
    D_002446A8 += 4;
}
/* localdecomp:end func_00284470 */

/* localdecomp:start func_002844D0 */
extern u32 *D_002446A8;
extern u8 D_002429B0[];
extern u8 D_002429D0[];
extern u8 D_00228C90[];
extern u8 D_00242940[];
void func_002844D0(s32 a0) {
    D_002446A8[0] = 0x30000002;
    if (a0 != 0) {
        D_002446A8[1] = (u32)D_002429B0;
    } else {
        D_002446A8[1] = (u32)D_002429D0;
    }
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
/* localdecomp:end func_002844D0 */
