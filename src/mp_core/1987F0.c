#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00198820(s32 *);
extern s32 func_001987F0(void);
/* --- end of declarations from other files --- */

extern s32 func_00198868(void);
extern s32 func_00199180(void);

/* localdecomp:start func_001987F0 */
s32 func_001987F0(void) {
    s32 status = func_00198868();

    if (status != 0) {
        return status;
    }
    return func_00199180();
}
/* localdecomp:end func_001987F0 */

/* localdecomp:start func_00198820 */
s32 func_00198820(s32 *settings) {
    if (settings == 0) {
        return 1;
    }
    settings[2] = 1;
    settings[0] = 0;
    settings[1] = 0;
    settings[3] = 0;
    settings[4] = 0;
    settings[5] = 0;
    settings[7] = 0;
    settings[8] = 0;
    settings[9] = 0;
    settings[6] = 0;
    return 0;
}
/* localdecomp:end func_00198820 */

LINKER_REMNANT("asm/mp_core/remnants", func_00198860);
