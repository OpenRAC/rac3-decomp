#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern LanResponder D_001A1B58;

/* localdecomp:start func_0014B4E8 */
void func_0014B4E8(LanResponder callback) {
    D_001A1B58 = callback;
}
/* localdecomp:end func_0014B4E8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B4F8);
