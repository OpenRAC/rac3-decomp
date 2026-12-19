#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00179028(PeerLink *);
extern void *func_00178E70(void **, void *, void *, u32);
/* --- end of declarations from other files --- */

typedef struct {
    PeerLink link;
    void *transport;
    s32 id;
    u8 flag;
    u8 pad11[0x3F];
    ChannelChain chain;
    s32 enabled;
    s32 count;
    LobbyRequest *entries;
    s32 field64;
    s32 active;
    u32 lastBroadcast;
    u32 lastRefresh;
    u32 pendingTime;
    u32 pending[3];
} Room_178E70;

extern s32 func_001521C0(void *);
extern void func_0017B7F0(ChannelChain *);
extern s32 func_00152150(void *, unsigned long);
extern u32 func_0017C370(void);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00178E70 */
void *func_00178E70(void **transport, void *head, void *id, u32 count) {
    Room_178E70 *room = 0;
    u32 now;
    s32 i;

    func_00152150(&room, sizeof(Room_178E70));
    if (room != 0) {
        now = func_0017C370();
        room->transport = transport;
        room->id = (s32)id;
        room->link.next = 0;
        room->link.prev = 0;
        room->field64 = 0;
        room->lastRefresh = 0;
        room->lastBroadcast = now;
        room->pendingTime = 0;
        room->active = 0;
        room->flag = 0;
        room->enabled = count;
        room->count = room->enabled ? room->enabled : 0x20;
        func_00152150(&room->entries, room->count * sizeof(LobbyRequest));
        for (i = 0; i < room->count; i++) {
            room->entries[i].time = now;
        }
        func_0011D534(room->pending, 0, sizeof(room->pending));
        room->chain.head = 0;
        room->chain.count = 0;
        if (head != 0) {
            room->link.prev = head;
            room->link.next = ((PeerLink *)head)->next;
            room->link.prev->next = &room->link;
            room->link.next->prev = &room->link;
        } else {
            room->link.prev = &room->link;
            room->link.next = &room->link;
        }
    }
    return room;
}
/* localdecomp:end func_00178E70 */
/* localdecomp:start func_00179028 */
void func_00179028(PeerLink *room) {
    if (room != 0) {
        func_0017B7F0(&((PeerRoom *)room)->chain);
        if (((PeerRoom *)room)->entries != 0) {
            func_001521C0(&((PeerRoom *)room)->entries);
            ((PeerRoom *)room)->entries = 0;
            ((PeerRoom *)room)->count = 0;
        }
        func_001521C0(&room);
    }
}
/* localdecomp:end func_00179028 */
