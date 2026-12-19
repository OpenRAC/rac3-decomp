#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00156FD0(DmeRequest *);
extern s32 func_00156C68(DmeRequest *, u32, u32, void (*)(DmeRequest *, s32, u32));
extern s32 func_00156D50(DmeRequest *, u32, s32, void (*)(DmeRequest *, s32, s32, s32));
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern const char D_001B7A60[];
extern const char D_001B7B90[];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *, const char *, ...);
extern void func_00152028(char *, u32);
extern s32 func_001532C8(DmeTime *);
extern s32 func_00154608(DmeRequest *, const char *, const char *);

/* localdecomp:start func_00156C68 */
/* The caller passes a port in argument three. The request uses the port saved on the session. */
s32 func_00156C68(DmeRequest *session, u32 service, u32 port, void (*callback)(DmeRequest *, s32, u32)) {
    char address[16];
    s32 status;

    if (!session) {
        return 2;
    }
    if (session->pending) {
        return 7;
    }
    if (!callback) {
        return 2;
    }
    if (func_00156F98(session)) {
        return 3;
    }
    session->transfer->id = service;
    func_00152028(address, session->internalAddress);
    func_00120048(session->transfer->arguments, D_001B7A60,
                  session->externalPort, session->internalPort, address);
    status = func_00154608(session, D_001B7B90, session->transfer->arguments);
    if (!status) {
        session->pending = 7;
        func_001532C8(&session->transfer->timer);
        session->transfer->onAdd = callback;
    }
    return status;
}
/* localdecomp:end func_00156C68 */

/* localdecomp:start func_00156D50 */
/* Reset the endpoint state and send the initial four-byte probe. */
s32 func_00156D50(DmeRequest *session, u32 address, s32 port,
                  void (*callback)(DmeRequest *, s32, s32, s32)) {
    u8 packet[4];
    u32 sent = 0;

    if (!session) {
        return 2;
    }
    if (session->pending) {
        return 7;
    }
    if (!address) {
        return 2;
    }
    if (!callback) {
        return 2;
    }
    if (func_00156F98(session)) {
        return 3;
    }
    /* The endpoint block runs from serverAddress through connected. */
    func_0011D534(&session->serverAddress, 0, 28);
    session->serverAddress = address;
    session->serverPort = port;
    session->transfer->onEndpoint = callback;
    session->status = 0;
    /* Only the message byte is initialized on the wire. */
    packet[2] = 0xE4;
    if (D_001A1B6C->sendTo(session->socket, session->serverAddress, session->serverPort,
                           packet, 4, &sent) || sent != 4) {
        func_00156FD0(session);
        return 8;
    }
    func_001532C8(&session->timer);
    session->retries++;
    session->pending = 10;
    return 0;
}
/* localdecomp:end func_00156D50 */
