#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016A778();
/* --- end of declarations from other files --- */

extern AddressOps *D_001A1B6C;
extern u32 D_001A2AA8;
extern u32 D_001A2AAC;
extern s32 D_001A2AB0;
extern s32 D_001A2ABC;
extern ClientApi *D_001A1DE0;
extern AddressState D_001D7E08;
extern DmeLock D_001D7E18;
extern s32 func_0016E578(s32);
extern s32 func_00152968(DmeLock *);
extern void *func_0011D534(void *, s32, u32);
extern void func_00151D30(s32, const void *);

/* localdecomp:start func_0016A778 */
s32 func_0016A778(const void *key) {
    s32 result;

    if (D_001A2AA8 == 0) {
        result = func_0016E578(D_001A1B6C->getValue());
        if (result != 0) {
            return result;
        }

        if (func_00152968(&D_001D7E18) != 0) {
            return 26;
        }

        D_001A2ABC = 1;
        D_001A2AB0 = 0;
        D_001A2AAC = 0;
        func_0011D534(&D_001D7E08, 0, 12);

        if (D_001A1DE0 != 0) {
            func_00151D30(0, key);
        }
    }

    D_001A2AA8++;
    return 0;
}
/* localdecomp:end func_0016A778 */
