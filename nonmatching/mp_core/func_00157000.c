/* Near miss of func_00157000 (src/mp_core/157000.c, the only function of that file).
   Committed flags of 157000.c (-O2 -G8 -fopt-stack -mno-check-zero-division): 144 diff
   (tools/check.py --target mp_core). The retail code is ee-gcc 2.96's (daddu moves, no $gp):
   with @ee296 @newas -O2 -G0 on the line this C gives 1 diff. The flags line was not changed,
   as the function does not match either way.
   Compiling the whole range from 155D00.c through this function with Sony 2.96 fixes
   the branch. It also packs two switch tables into 92 bytes. Retail places them at
   001B7980 and 001B7C40 with other data in between, so the combined object fails the
   read-only data check. Keep the separate files until that layout is accounted for.
   What differs (@ee296): the last test, `session->transfer` before func_00155D00, is `beql`
   here and `beqz` in retail (same slot, `move $v0, $s1`). Writing the tail as nested ifs, as
   an early `return status`, or returning func_00155D00's result directly does not change it
   (the last gives 3). Each finished step clears the transfer's callback before
   session->pending, as retail stores them. Needs "structs/mp_dme_item.h" for DmeRequest. */
#include "structs/mp_dme_item.h"

extern SocketApi *D_001A1B6C;
extern s32 D_001A27E4;
extern s32 D_001A27E8;
extern s32 D_001A27EC;
extern s32 D_001A27F0;
extern s32 D_001A27F4;
extern s32 D_001A27F8;
extern s32 D_001A27FC;
extern s32 D_001A2800;
extern s32 func_00154288(DmeRequest *, s32 *);
extern s32 func_00154898(DmeRequest *);
extern s32 func_001549D8(DmeRequest *);
extern s32 func_00154B88(DmeRequest *);
extern s32 func_00154EA8(DmeRequest *);
extern s32 func_00155120(DmeRequest *);
extern s32 func_00155608(DmeRequest *);
extern s32 func_001556E8(DmeRequest *);
extern s32 func_00155960(DmeRequest *);
extern s32 func_00155A60(DmeRequest *);
extern s32 func_00155C70(DmeRequest *);
extern s32 func_00155D00(DmeRequest *);

/* Advance the pending UPnP operation; when it has finished, start the next step. */
s32 func_00157000(DmeRequest *session) {
    s32 status = 0;
    s32 done;

    if (!session) {
        return 2;
    }
    switch (session->pending) {
    case 0:
        status = func_00155C70(session);
        break;
    case 1:
        if (!D_001A27E4) {
            done = 0;
            status = func_00154288(session, &done);
            if (status || done) {
                D_001A27F4 = status;
                D_001A27E4 = 1;
                D_001A1B6C->close(session->transfer->socket);
                session->transfer->socket = 0;
                session->transfer->onDiscovery(session, status, session->transfer->id);
                session->transfer->onDiscovery = 0;
                session->pending = 0;
            }
        } else {
            session->transfer->onDiscovery(session, D_001A27F4, session->transfer->id);
            session->transfer->onDiscovery = 0;
            session->pending = 0;
        }
        break;
    case 2:
        if (!D_001A27E8) {
            status = func_00154898(session);
        } else {
            session->transfer->onDevice(session, D_001A27F8, session->transfer->id);
            session->transfer->onDevice = 0;
            session->pending = 0;
        }
        break;
    case 3:
        if ((session->transfer->id & UPNP_WAN_IP) && !D_001A27EC) {
            status = func_001549D8(session);
        } else if ((session->transfer->id & UPNP_WAN_PPP) && !D_001A27F0) {
            status = func_001549D8(session);
        } else {
            if (session->transfer->id & UPNP_WAN_IP) {
                session->transfer->onService(session, D_001A27FC, session->transfer->id);
            } else {
                session->transfer->onService(session, D_001A2800, session->transfer->id);
            }
            session->transfer->onService = 0;
            session->pending = 0;
        }
        break;
    case 4:
        status = func_00154B88(session);
        break;
    case 5:
        status = func_00154EA8(session);
        break;
    case 6:
        status = func_00155120(session);
        break;
    case 7:
        status = func_00155608(session);
        break;
    case 8:
        status = func_001556E8(session);
        break;
    case 9:
        status = func_00155960(session);
        break;
    case 10:
        status = func_00155A60(session);
        break;
    }
    if (!status && session->transfer) {
        status = func_00155D00(session);
    }
    return status;
}
