#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_00240B8C;
typedef struct {
    s32 status;
    u8 pad04[12];
    s32 result;
} DiscStatus;

extern DiscStatus D_002400C0 __attribute__((section(".sdata")));
extern s32 func_00139048(void);

/* localdecomp:start func_00194B40 */
s32 func_00194B40(void)
{
    if (!D_00240B8C) {
        return func_00139048();
    }
    return D_002400C0.result;
}
/* localdecomp:end func_00194B40 */
