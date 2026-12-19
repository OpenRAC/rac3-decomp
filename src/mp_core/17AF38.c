#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017AF38(PeerRoom *, s32);
/* --- end of declarations from other files --- */

extern u32 func_00177CB0(const u32 *);
extern LobbyRequest *func_0017AC28(PeerRoom *, s32);
extern void func_00178E10(u32 *);
extern void func_0017B1E8(PeerRoom *);
extern s32 func_0017AC70(PeerRoom *);
extern void func_0017B0F8(ChannelOwner *, u32);
extern void func_0017B780(ChannelChain *, s32);

/* localdecomp:start func_0017AF38 */
void func_0017AF38(PeerRoom *obj, s32 index) {
    void *entry;

    if (obj == 0) {
        return;
    }

    if (func_00177CB0((u32 *)obj->transport) == obj->id) {
        entry = func_0017AC28(obj, index);
        if (entry != 0) {
            func_00178E10(entry);
            if (obj->enabled != 0) {
                func_0017B1E8(obj);
                func_0017AC70(obj);
                func_0017B0F8((ChannelOwner *)obj, index);
            }
        }
    }
    func_0017B780(&obj->chain, index);
}
/* localdecomp:end func_0017AF38 */
