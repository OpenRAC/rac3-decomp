#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001274C8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } S_120038;
extern S_120038 D_001C3340;
S_120038 *func_001274C8(s32 a) {
    D_001C3340.x0 = a;
    D_001C3340.x4 = 0;
    D_001C3340.xC = (s32)D_001C3340.x10;
    D_001C3340.x8 = (s32)D_001C3340.x10;
    return &D_001C3340;
}
/* localdecomp:end func_001274C8 */
