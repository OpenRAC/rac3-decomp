#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00183BE8 */
typedef struct {
    u8 b[64];
} Blob_00183BE8;

extern Blob_00183BE8 D_001A3360;
extern Blob_00183BE8 D_001A33A0;

s32 func_00183BE8(Blob_00183BE8 *a, Blob_00183BE8 *b) {
    *a = D_001A3360;
    *b = D_001A33A0;
    return 0;
}
/* localdecomp:end func_00183BE8 */
LINKER_REMNANT("asm/mp_core/remnants", func_00183D00);
