#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00177A10(PeerState *, s32);
/* --- end of declarations from other files --- */

extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);
extern void *func_00177330(s32 *, s32);
extern void func_0017AF38(PeerRoom *, s32);
extern void func_0017ADA0(PeerRoom *);
extern void func_0017B450(LobbyNode *, s32);
extern void func_001773C8(u32 *, u32);
extern void *func_00179088(void *);
extern void func_00179498(ChannelOwner *, ChannelSummary *);

/* localdecomp:start func_00177A10 */
s32 func_00177A10(PeerState *session, s32 id) {
    u8 header[16];
    u16 payload;
    void *entry;
    s32 result;

    if (!id || id != session->current) {
        return -1;
    }

    payload = (u16)id;
    func_001794F0(session->channels, header, 10, 2);
    result = func_00179128(session->channels, session->localId, header, &payload, 2);
    entry = func_00177330((s32 *)session, session->current);
    if (entry) {
        func_0017AF38(entry, session->localId);
        func_0017ADA0(entry);
    }
    session->current = 0;
    func_0017B450(session->record, 0);
    func_001773C8((u32 *)session, 4);
    return result;
}
/* localdecomp:end func_00177A10 */

/* localdecomp:start func_00177AD8 */
s32 func_00177AD8(PeerState *collection, ChannelVisitor callback, PeerSlot *context) {
    ChannelOwner *entry = collection->channels;
    ChannelSummary info;
    s32 result = -1;

    if (callback) {
        while (entry != 0) {
            func_00179498(entry, &info);
            if (!callback(collection, context, &info))
                break;
            entry = func_00179088(entry);
            entry = entry == collection->channels ? 0 : entry;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_00177AD8 */
