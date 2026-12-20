#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017AB18(PeerRoom *room, u32 target, s32 force);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017AB18 */
typedef struct {
    u32 words[4];
} RoomHeader_0017AB18;

typedef struct {
    u16 type;
    u16 current;
    u16 count;
    u16 pad;
    u32 localId;
} RoomCount_0017AB18;

extern s32 func_00177CA0(const u32 *session, u32 *out);
extern u32 func_00177CB0(const u32 *session);
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);

s32 func_0017AB18(PeerRoom *room, u32 target, s32 force) {
    RoomHeader_0017AB18 header;
    RoomCount_0017AB18 payload;
    u32 localId = 0xFFFF;
    s32 i;
    s32 count;

    func_00177CA0((u32 *)room->transport, &localId);
    payload.localId = localId;
    payload.current = func_00177CB0((u32 *)room->transport);
    payload.type = 0xC;
    payload.count = 0;
    if ((i = room->count) > 0) {
        LobbyRequest *entry = room->entries;
        count = 0;
        for (; i != 0; i--, entry++) {
            if (entry->flags == 0 || entry->id == target) {
                count++;
            }
        }
        payload.count = count;
    }
    if (payload.count == 0 && room->enabled == 0) {
        payload.count++;
    }
    if (force != 0 || payload.count != 0) {
        func_001794F0(room, (u8 *)&header, 5, 0xC);
        return func_00176F48(room->transport, target, &header, &payload, 0xC);
    }
    return 0;
}
/* localdecomp:end func_0017AB18 */
