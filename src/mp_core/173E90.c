#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00173E90 */
typedef struct {
    u8 pad0[0x24];
    s32 (*fn24)(s32, s32);
} Api_173E90;
extern Api_173E90 *D_001A1B68;

s32 func_00173E90(s32 a0, s32 a1, u32 a2, s32 a3) {
    if (a0 == 0) {
        return -1;
    }
    if (a2 > 0xFF) {
        return -1;
    }
    D_001A1B68->fn24(a0, a3);
    return 0x1C;
}
/* localdecomp:end func_00173E90 */
