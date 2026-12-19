#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017AFF8 */
extern s32 func_00177CA0(const u32 *session, u32 *out);
extern s32 func_00179570(PeerRoom *room);
extern void func_00178E30(PeerState *session, LobbyRequest *request, u32 flags, u32 id);

void func_0017AFF8(PeerRoom *room) {
    u32 host = 0xFFFF;
    s32 i = 0;
    PeerState *transport;
    ChannelLink *link;
    ChannelLink *first;
    LobbyRequest *request;
    u32 id;

    if (room == 0 || room->enabled != 0) {
        return;
    }
    transport = room->transport;
    func_00177CA0((u32 *)transport, &host);
    link = room->chain.head;
    request = room->entries;
    first = link;
    while (link != 0) {
        id = link->info->payload.params.id;
        if (id != host) {
            if (i >= room->count) {
                func_00179570(room);
                request = &room->entries[i];
            }
            i++;
            func_00178E30(transport, request, 2, id);
            request++;
        }
        link = link->next;
        if (link == first) {
            link = 0;
        }
    }
}
/* localdecomp:end func_0017AFF8 */
