#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0015FAA8();
/* --- end of declarations from other files --- */

extern s32 D_001A2A50;
extern u8 D_001D3A18[0x220];
extern s32 func_00160668(void *);
extern s32 func_00161108(void);
extern s32 func_00160740(void *);

/* localdecomp:start func_0015FAA8 */
s32 func_0015FAA8(void) {
    s32 result;

    if (D_001A2A50) {
        result = func_00160668(D_001D3A18);
        if (result) {
            return result;
        }
        result = func_00161108();
        if (result) {
            return result;
        }
        result = func_00160740(D_001D3A18);
        if (result) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end func_0015FAA8 */
