#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad[0xF5D0];
    s32 flags[256];
} EntryTable;
extern DmeConnection *D_001D8788;
extern EntryTable *D_001A1B70;
extern ObjectSlot *func_0016F110(u32);
extern s32 func_0016F1E0(s32 *, DmeConnection *);
extern s32 func_0014CE08(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start func_00171710 */
void func_00171710(s32 target, s32 id) {
    DmeConnection *session;
    ObjectSlot *entry;
    s32 owner;
    u8 payload[1];

    if ((u32)id < 0x1000) {
        session = D_001D8788;
        if (session != 0) {
            entry = func_0016F110(id);
            if (entry != 0 && func_0016F1E0(&owner, session) == 0 && (u32)owner < 256) {
                if (D_001A1B70->flags[entry->type] != 0) {
                    if (session->index != owner && target == -1)
                        target = owner;
                }
                payload[0] = (u8)id;
                func_0014CE08(session, target, 5, 1, payload);
            }
        }
    }
}
/* localdecomp:end func_00171710 */
