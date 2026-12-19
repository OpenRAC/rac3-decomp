#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00299158(s32, unsigned long);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299158 */
#include "vu0.h"
extern u32 *D_002446A8_00299158;
void func_00299158(s32 a0, unsigned long a1) {
    D_002446A8_00299158[0] = 0x10000002;
    D_002446A8_00299158[1] = 0;
    D_002446A8_00299158[2] = 0;
    D_002446A8_00299158[3] = 0x50000002;
    D_002446A8_00299158[4] = 0x8001;
    D_002446A8_00299158[5] = 0x10000000;
    D_002446A8_00299158[6] = 0xE;
    D_002446A8_00299158[7] = 0;
    *(unsigned long *)(D_002446A8_00299158 + 8) = a1;
    D_002446A8_00299158[10] = a0;
    D_002446A8_00299158[11] = 0;
    D_002446A8_00299158 += 12;
}
/* localdecomp:end func_00299158 */
