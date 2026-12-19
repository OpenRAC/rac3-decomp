#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 value;
    u32 time;
} TimePacket;

extern u32 func_0017C370(void);
extern void func_00178E30(PeerState *, LobbyRequest *, u32, u32);
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern u32 func_00177CB0(const u32 *);
extern void func_00178E10(u32 *);
extern void func_001773B8(u32 *, u32);
extern s32 func_0017AC70(PeerRoom *);
extern s32 func_00177CA0(const u32 *, u32 *);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);
extern void func_001773C8(u32 *, u32);
extern s32 func_00177908(PeerState *, s32);

/* localdecomp:start func_001796D0 */
s32 func_001796D0(PeerRoom *session) {
    u8 pendingHeader[16];
    u8 header[16];
    TimePacket packet;
    u16 port;
    u32 address;
    s32 i;
    s32 active = 0;
    u32 now = func_0017C370();
    LobbyRequest *peer;

    if (session->pendingTime != 0 && now - session->pendingTime > 2000U) {
        for (i = 0; i < session->count; i++) {
            if (session->entries[i].flags == 0)
                break;
        }
        if (i < session->count) {
            func_00178E30(session->transport, &session->entries[i], 1, session->pending.address);
            func_001794F0(session, pendingHeader, 8, 0);
            func_00176F48(session->transport, session->pending.address, pendingHeader, 0, 0);
        }
        session->pendingTime = 0;
        func_0011D534(&session->pending, 0, 12);
    }

    for (i = 0; i < session->count; i++) {
        peer = &session->entries[i];
        if (peer->flags != 2)
            continue;
        if ((s32)(now - peer->time) >= 1500) {
            if (peer->status++ < 16U) {
                peer->time = now;
                port = func_00177CB0((u32 *)session->transport);
                func_001794F0(session, header, 1, 2);
                func_00176F48(session->transport, peer->id, header, &port, 2);
            } else {
                func_00178E10((u32 *)peer);
                continue;
            }
        }
        active++;
    }

    if (session->id > 0) {
        if (active > 0) {
            func_001773B8((u32 *)session->transport, 4);
            if (active < session->count && session->enabled && (s32)(now - session->lastRefresh) > 6000) {
                func_0017AC70(session);
                session->lastRefresh = now;
            }
            if (now - session->lastBroadcast > 1500U) {
                address = 0xFFFF;
                packet.value = 0;
                packet.time = now;
                func_00177CA0((u32 *)session->transport, &address);
                func_001794F0(session, header, 3, 8);
                func_00179128(session, address, header, &packet, 8);
                session->lastBroadcast = now;
            }
        } else {
            func_001773C8((u32 *)session->transport, 4);
            if ((s32)(now - session->lastRefresh) > 3000) {
                func_00177908(session->transport, session->id);
                session->lastRefresh = now;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_001796D0 */
