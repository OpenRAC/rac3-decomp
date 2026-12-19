#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 data[4];
} Record16;

typedef struct {
    u8 pad00[0x24];
    Record16 first;
    Record16 second;
} Records_147FA0;

/* localdecomp:start func_00147FA0 */
s32 func_00147FA0(Records_147FA0 *record, Record16 *out) {
    *out = record->first;
    return 0;
}
/* localdecomp:end func_00147FA0 */

/* localdecomp:start func_00147FC8 */
s32 func_00147FC8(Records_147FA0 *record, Record16 *src) {
    record->second = *src;
    return 0;
}
/* localdecomp:end func_00147FC8 */
