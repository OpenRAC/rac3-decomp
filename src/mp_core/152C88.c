#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152C88(u32 capacity, u32 channels, u32 kinds, ObserveMessage observe);
/* --- end of declarations from other files --- */

extern u8 D_001A27C4;
extern u8 *D_001A27C8;
extern ReceiveHandler *D_001A27CC;
extern u32 *D_001A27D0;
extern u32 *D_001A27D4;
extern ObserveMessage D_001A27D8;
extern u32 D_001D21F0;
extern u32 D_001D21F4;
extern u32 D_001D21F8;
extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_00152C88 */
s32 func_00152C88(u32 capacity, u32 channels, u32 kinds, ObserveMessage observe) {
    if (D_001A27C4) {
        return 1;
    }
    if (channels > 256) {
        return 2;
    }
    if (kinds > 256) {
        return 2;
    }
    D_001D21F0 = channels;
    D_001D21F4 = kinds;
    D_001D21F8 = capacity;
    D_001A27D8 = observe;
    if (func_00152150(&D_001A27D0, kinds * sizeof(u32))) {
        return 6;
    }
    if (func_00152150(&D_001A27CC, kinds * channels * sizeof(ReceiveHandler))) {
        return 6;
    }
    if (func_00152150(&D_001A27C8, capacity)) {
        return 6;
    }
    if (func_00152150(&D_001A27D4, kinds * channels * sizeof(u32))) {
        return 6;
    }
    D_001A27C4 = 1;
    return 0;
}
/* localdecomp:end func_00152C88 */
