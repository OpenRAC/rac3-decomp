#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;
extern void func_0014BDB0(DmeConnection *, s32);

/* localdecomp:start func_00173DE0 */
s32 func_00173DE0(DmeConnection *obj, s32 unused, u32 index, const u32 *data) {
    u32 value = 0x100;
    DmeClient *state;

    if (obj == 0) {
        return 4;
    }
    if (index >= 0x100) {
        return 4;
    }
    if (obj != D_001A1B70->connection) {
        return 4;
    }
    state = obj->local;
    if (state == 0) {
        return 4;
    }
    if (D_001A1B70->getHost((s32 *)&value, obj) != 0) {
        return 4;
    }
    if (value != 0x100) {
        state->joinOrder = *data;
        func_0014BDB0(obj, -1);
    }
    return 4;
}
/* localdecomp:end func_00173DE0 */
