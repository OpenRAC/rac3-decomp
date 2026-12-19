#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00169C00(DmeEndpointState *);
extern void func_00169D20(DmeRequest *, s32, s32, s32, s32, void *);
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern DmeEndpointState *D_001D7DC8[8];
extern DmeItem *D_001A2A70;
extern u32 D_001A2A74;
extern void *D_001A2A78;
extern void *D_001A2A7C;
extern DmeRequest *D_001A2A80;
extern s32 D_001A2A84;
extern s32 func_001521C0(void *);
extern s32 func_001562E0(DmeRequest *);

/* localdecomp:start func_00169C00 */
s32 func_00169C00(DmeEndpointState *entry) {
    u32 i;
    s32 empty = 1;

    if (entry->slot.index < 8U) {
        D_001D7DC8[entry->slot.index] = 0;
        for (i = 0; i < 8U; i++) {
            if (D_001D7DC8[i] != 0)
                empty = 0;
        }
        if (empty) {
            D_001A1B6C->close(D_001A2A70);
            D_001A2A70 = 0;
            D_001A2A74 = 0;
            func_001521C0(&D_001A2A78);
            func_001521C0(&D_001A2A7C);
            if (D_001A2A80 != 0) {
                func_001562E0(D_001A2A80);
                D_001A2A80 = 0;
                D_001A2A84 = 0;
            }
        }
    } else {
        D_001A1B6C->close(entry->handle);
        func_001521C0(&entry->buffer);
        func_001521C0(&entry->receiveBuffer);
        if (entry->request != 0) {
            func_001562E0(entry->request);
            entry->request = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_00169C00 */

/* localdecomp:start func_00169D20 */
void func_00169D20(DmeRequest *arg0, s32 enabled, s32 arg2, s32 arg3, s32 arg4, void *user) {
    DmeEndpointState *entry = user;
    u32 i;
    DmeEndpointState *current;

    if (entry == 0) {
        return;
    }

    if (entry->slot.index < 8) {
        D_001A2A84 = 0;
        for (i = 0; i < 8; i++) {
            current = D_001D7DC8[i];
            if (current != 0 && current->active != 0) {
                current->active = 0;
                current->callback(entry, 0, 5, enabled ? 15 : 0, current->context);
            }
        }
    } else {
        entry->active = 0;
        entry->callback(entry, 0, 5, enabled ? 15 : 0, entry->context);
    }
}
/* localdecomp:end func_00169D20 */
