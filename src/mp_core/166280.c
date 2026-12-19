#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166280();
/* --- end of declarations from other files --- */

extern s32 func_00156EB8(s32 *);

/* localdecomp:start func_00166280 */
s32 func_00166280(s32 **record) {
    if (!record) {
        return 2;
    }
    func_00156EB8(record[2]);
    return 0;
}
/* localdecomp:end func_00166280 */
