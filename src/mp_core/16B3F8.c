#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B3F8();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void *func_0016C668(u32);
extern s32 func_00152418(u8 *, u16);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start func_0016B3F8 */
s32 func_0016B3F8(s32 id, s32 value) {
    TransportLink *conn;
    s32 result;
    u16 data;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }

    result = 2;
    conn = func_0016C668(id);
    if (conn != 0) {
        func_00152418((u8 *)&data, (u16)value);
        result = func_0016CA28(conn->endpoint, 14, 0xFFFF, &data, 2, 0);
    }
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B3F8 */
