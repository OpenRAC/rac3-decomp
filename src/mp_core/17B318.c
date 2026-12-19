#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017B450(LobbyNode *obj, s32 id);
extern void func_0017B450(LobbyNode *, s32);
extern LobbyNode *func_0017B318(PeerState *, const PeerParamsBlock *);
/* --- end of declarations from other files --- */

extern LobbyNode *func_0017B2C0(PeerState *);
extern PeerResourceApi *D_001A1B88;
extern void func_0017C920(void *);
extern u32 func_00175F58(const u32 *);
extern void func_0017C058(u32, void *);
extern void func_0017BDD8(u32, void *);
extern s32 func_001521C0(void *);
extern void *func_00177330(s32 *, s32);
extern void func_0017AF38(PeerRoom *, s32);
extern void func_0017AE08(PeerRoom *, LobbyNode *);

/* localdecomp:start func_0017B318 */
LobbyNode *func_0017B318(PeerState *context, const PeerParamsBlock *src) {
    LobbyNode *entry = func_0017B2C0(context);
    if (entry != 0) {
        entry->payload.params = *src;
        entry->mode = 0;
    }
    return entry;
}
/* localdecomp:end func_0017B318 */

/* localdecomp:start func_0017B390 */
void func_0017B390(LobbyNode *obj) {
    if (obj == 0) {
        return;
    }

    if (obj->resource != 0) {
        D_001A1B88->release(obj->resource);
        obj->resource = 0;
    }
    if (obj->component != 0) {
        func_0017C920(obj->component);
        obj->component = 0;
    }
    if (obj->attachment != 0) {
        func_0017C058(func_00175F58((u32 *)obj->context), obj->attachment);
        obj->attachment = 0;
    }
    if (obj->binding != 0) {
        func_0017BDD8(func_00175F58((u32 *)obj->context), obj->binding);
        obj->binding = 0;
    }
    func_001521C0(&obj);
}
/* localdecomp:end func_0017B390 */

/* localdecomp:start func_0017B450 */
void func_0017B450(LobbyNode *obj, s32 id) {
    s32 oldId = obj->payload.params.field10;
    PeerRoom *entry;

    if (oldId != id) {
        if (oldId > 0) {
            entry = func_00177330((s32 *)obj->context, oldId);
            func_0017AF38(entry, obj->payload.params.id);
        }
        obj->payload.params.field10 = id;
        if (id > 0) {
            entry = func_00177330((s32 *)obj->context, id);
            func_0017AE08(entry, obj);
        }
    }
}
/* localdecomp:end func_0017B450 */
