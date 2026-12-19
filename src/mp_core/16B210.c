#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B210();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void *func_0016C668(u32);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start func_0016B210 */
s32 func_0016B210(u32 id, s32 enable)
{
    TransportConnection *entry;
    u8 message[2];
    s32 result;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }
    entry = func_0016C668(id);
    if (entry == 0) {
        result = 2;
    } else {
        message[0] = 2;
        message[1] = enable != 0;
        result = func_0016CA28(entry->session, 0xD, 0xFFFF, message, sizeof(message), 0);
    }
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B210 */
