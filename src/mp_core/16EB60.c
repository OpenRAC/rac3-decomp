#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x54];
    s32 (*invoke6)(s32, s32, s32, s32, s32, s32);
    u8 pad58[12];
    s32 (*invoke10)(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
} SessionDispatch;

extern SessionDispatch *D_001A1B70;
extern s32 func_00150550(void);
extern s32 func_00150590(void);

/* localdecomp:start func_0016EB60 */
s32 func_0016EB60(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    s32 result;

    if (func_00150550() != 0) {
        return 43;
    }

    result = D_001A1B70->invoke6(a, b, c, d, e, f);
    if (func_00150590() != 0) {
        return 43;
    }

    return result;
}
/* localdecomp:end func_0016EB60 */
