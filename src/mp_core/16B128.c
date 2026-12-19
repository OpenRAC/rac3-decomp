#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B128();
extern s32 func_0016B1A0();
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern s32 func_0016E578(s32);

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void *func_0016C668(u32);

/* localdecomp:start func_0016B128 */
s32 func_0016B128(void *object, s32 arg) {
    s32 status;
    s32 result;

    status = func_0016A6F8();
    if (status != 0) {
        return status;
    }

    result = 2;
    if (object != 0)
        result = func_0016E578(D_001A1B6C->operation(object, arg));

    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B128 */

/* localdecomp:start func_0016B1A0 */
s32 func_0016B1A0(s32 id, s32 *out) {
    s32 result;
    TransportLink *entry;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }

    result = 2;
    entry = func_0016C668(id);
    if (entry != 0) {
        if (entry->type == 8) {
            *out = entry->value;
            result = 0;
        } else {
            result = 23;
        }
    }
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B1A0 */
