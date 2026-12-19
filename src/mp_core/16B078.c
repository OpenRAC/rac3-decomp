#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B078();
extern s32 func_0016B0D0();
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern s32 func_0016E578(s32 status);

/* localdecomp:start func_0016B078 */
s32 func_0016B078(u32 *value) {
    s32 status = func_0016A6F8();
    s32 result;

    if (status) {
        return status;
    }
    result = func_0016E578(D_001A1B6C->getAddress(value));
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B078 */

/* localdecomp:start func_0016B0D0 */
s32 func_0016B0D0(u32 *value) {
    s32 status = func_0016A6F8();
    s32 result;

    if (status) {
        return status;
    }
    result = func_0016E578(D_001A1B6C->query(value));
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B0D0 */
