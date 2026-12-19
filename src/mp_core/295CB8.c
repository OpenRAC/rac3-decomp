#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295CB8 */
extern u32 D_001A4B50[];
extern s32 D_00242770;
extern s32 func_00294A40();
extern s32 func_00294A38();
s32 func_00295CB8(s32 a, s32 b, u32 c) {
    u32 w;
    if (a == -1 || func_00294A40() == a) {
        if (b == -1 || func_00294A38() == b) {
            w = c >> 2;
            if (!(D_001A4B50[w] & (1 << (c & 0x1F)))) {
                D_00242770 = c;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00295CB8 */
