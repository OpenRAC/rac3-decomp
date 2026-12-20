#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017B1E8(PeerRoom *);
extern void func_0017B158(ChannelOwner *list, s32 id, s32 key);
/* --- end of declarations from other files --- */

typedef struct {
    u16 id;
    s16 value;
} Payload;

extern u32 func_00177CB8(const u32 *);
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);

/* localdecomp:start func_0017B158 */
void func_0017B158(ChannelOwner *list, s32 id, s32 key) {
    ChannelLink *entry = list->chain.head;
    ChannelLink *head = entry;
    s32 i;
    s32 first;

    while (entry) {
        if (entry->info->payload.params.id == key)
            break;
        entry = entry->next;
        if (entry == head)
            entry = 0;
    }
    if (!entry) {
        return;
    }

    first = -1;
    for (i = 0; i < 4; i++) {
        if (entry->slots[i] == id)
            entry->slots[i] = 0xFFFF;
        if (entry->slots[i] == 0xFFFF && first < 0) {
            entry->slots[i] = id;
            first = i;
        }
    }
}
/* localdecomp:end func_0017B158 */

/* localdecomp:start func_0017B1E8 */
void func_0017B1E8(PeerRoom *session) {
    u8 header[16];
    Payload payload;
    s32 i;
    LobbyNode *peer;

    if (!session) {
        return;
    }
    if (!session->enabled) {
        return;
    }
    payload.id = session->id;
    payload.value = -1;
    func_001794F0((void *)func_00177CB8((u32 *)session->transport), header, 18, sizeof(Payload));
    for (i = 0; i < session->count; i++) {
        peer = session->entries[i].entry;
        if (!peer)
            continue;
        if (session->entries[i].flags != 2)
            continue;
        func_00176F48(session->transport, peer->payload.params.id, header, &payload, sizeof(Payload));
    }
}
/* localdecomp:end func_0017B1E8 */
TEXT_FILL(1);
