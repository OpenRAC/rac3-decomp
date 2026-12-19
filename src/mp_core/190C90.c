#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 field00;
    u16 id;
} DeviceInfo;
extern u8 D_001A34A8[8];

/* localdecomp:start func_00190C90 */
s32 func_00190C90(const DeviceInfo *device) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (device->id == D_001A34A8[i]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_00190C90 */
