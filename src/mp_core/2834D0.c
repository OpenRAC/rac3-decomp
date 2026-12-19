#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002834D0 */
extern s32 D_002413A0;
typedef struct {
    u8 p0[0x150];
    s16 h150, h152, h154, h156, h158, h15A;
} E_38CC68;
extern unsigned long D_00228F20[];
extern E_38CC68 *D_00240408_002834D0;
extern u8 D_001A58BD[];
void func_002834D0(s32 a0, s32 a1) {
    unsigned long *b = D_00228F20;
    s32 s;
    s32 n;
    s32 i;
    b[0] = (0xC22DUL << 46) | 1;
    b[1] = 0xEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = (0x8000UL << 17) | 0x261;
    b[5] = 0x14;
    b[6] = ((long)D_00240408_002834D0->h156 << 5) | ((long)(((u16)D_00240408_002834D0->h150 >> 6) & 0x3F) << 14) | ((long)D_00240408_002834D0->h154 << 20) | (0xEA80UL << 20);
    b[7] = 6;
    b[8] = (0x8800UL << 47) | 0x8010;
    b[9] = 0x5353;
    if (a0 == 0) a1 = D_001A58BD[0] != 0;
    if (a1) s = D_00240408_002834D0->h15A;
    else s = D_00240408_002834D0->h15A * 0x73 / 0xA0;
    n = 10;
    for (i = 0; i < 16; i++) {
        if (D_002413A0 != 0) {
            b[n++] = i * D_00240408_002834D0->h150;
            b[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - s * 8) << 16);
            b[n++] = ((i + 1) * D_00240408_002834D0->h150) | (0x1A0L << 20);
            b[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)(s * 8 + 0x7FF8) << 16);
        } else {
            b[n++] = i * D_00240408_002834D0->h150;
            b[n++] = (i * 0x200 + 0x6FF8) | ((long)(0x7FF8 - s * 8) << 16);
            b[n++] = ((i + 1) * D_00240408_002834D0->h150) | (0x1A0L << 20);
            b[n++] = ((i + 1) * 0x200 + 0x6FF8) | ((long)(s * 8 + 0x7FF8) << 16);
        }
    }
}
/* localdecomp:end func_002834D0 */
