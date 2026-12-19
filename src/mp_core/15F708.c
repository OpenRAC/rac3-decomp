#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u32 words[16]; } DmeBlock64;
typedef struct { u8 pad[0x184]; DmeBlock64 first; DmeBlock64 second; } DmeBlockPairStore;
extern DmeBlockPairStore *D_001A1DDC;

/* localdecomp:start func_0015F708 */
void func_0015F708(DmeBlock64 *first, DmeBlock64 *second) {
    *first = D_001A1DDC->first;
    *second = D_001A1DDC->second;
}
/* localdecomp:end func_0015F708 */
TEXT_FILL(1);
