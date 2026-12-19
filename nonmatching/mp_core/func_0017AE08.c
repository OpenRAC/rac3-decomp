/* PAL mp_core near miss for src/mp_core/17AE08.c. With the file's flags (its SN placeholder
 * line) 60 differing words (tools/check.py); its code is ee-gcc 2.96's, and with
 * `@ee296 @newas -O2 -G0` 4 differing words: the delay slot of the `beqz` on a free entry
 * (`request->flags == 0`) takes the `slt` from the branch target here, where retail fills
 * it with `move $a0, $v1`. The line is left unchanged as the function does not match. */
#include "structs/mp_dme_item.h"

extern s32 func_00177CA0(const u32 *session, u32 *out);
extern void func_0017B6B0(ChannelChain *list, LobbyNode *item);
extern u32 func_00177CB0(const u32 *session);
extern s32 func_00179570(PeerRoom *room);
extern void func_00178E30(PeerState *session, LobbyRequest *request, u32 flags, u32 id);

void func_0017AE08(PeerRoom *room, LobbyNode *node) {
    u32 host = 0xFFFF;
    s32 i;
    u32 id;
    LobbyRequest *request;

    if (room == 0) {
        return;
    }
    func_00177CA0((u32 *)room->transport, &host);
    func_0017B6B0(&room->chain, node);
    if (room->id <= 0) {
        return;
    }
    if (node->payload.params.id == host) {
        return;
    }
    if (room->id != func_00177CB0((u32 *)room->transport)) {
        return;
    }
    if (room->enabled != 0) {
        return;
    }
    i = 0;
    id = node->payload.params.id;
    request = room->entries;
    while (i < room->count) {
        if (request->id == id || request->flags == 0) {
            break;
        }
        i++;
        request++;
    }
    if (i >= room->count) {
        func_00179570(room);
        request = &room->entries[i];
    }
    func_00178E30(room->transport, request, 2, id);
}
