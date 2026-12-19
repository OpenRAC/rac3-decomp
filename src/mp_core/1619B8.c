#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001619B8();
extern s32 func_001619E8();
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern s32 D_001A2A5C;
extern s32 D_001A2A58;
extern s32 D_001A2A60;

/* localdecomp:start func_001619B8 */
s32 func_001619B8(s32 *out) {
    if (!D_001A2A58) {
        return 5;
    }
    *out = D_001A2A5C;
    return 0;
}
/* localdecomp:end func_001619B8 */

/* localdecomp:start func_001619E8 */
s32 func_001619E8(s32 *out) {
    if (!D_001A2A58) {
        return 5;
    }
    *out = D_001A2A60;
    return 0;
}
/* localdecomp:end func_001619E8 */
