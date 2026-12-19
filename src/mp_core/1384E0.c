#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00128BF0(const char *, ...);
extern s32 func_001384E0(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001384E0 */
extern volatile int D_0019FC34;
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;
extern s32 D_0019FC10;
extern S_12AEA8 D_001A0DD0;
extern u8 D_001B5BC8[];
extern s32 func_0012A018(void *);
extern s32 func_00127108(s32);
s32 func_001384E0(s32 mode) {
    if (mode == 0) {
        if (D_0019FC10 > 0) {
            func_00128BF0(D_001B5BC8);
        }
        while (D_0019FC34 != 0 || func_0012A018(&D_001A0DD0) != 0) {
            func_00127108(0xFA0);
        }
        return 0;
    }
    if (D_0019FC34 != 0 || func_0012A018(&D_001A0DD0) != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_001384E0 */
