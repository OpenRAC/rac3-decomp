#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00158C28(XmlParser **, s32, u32);
extern s32 func_00158ED0(XmlParser *);
extern s32 func_00156588(DmeRequest *, void (*)(DmeRequest *, s32, u32));
extern s32 func_001567A0(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32));
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern s32 D_001A27E4;
extern s32 D_001A27E8;
extern s32 D_001A27EC;
extern s32 D_001A27F0;
extern const char D_001B7370[];
extern const char D_001B73A0[];
extern const char D_001B73D8[];
extern const char D_001B7408[];
extern const char D_001B79A8[];
extern const char D_001B79F8[];
extern const char D_001B7A08[];
extern DeviceDescription D_001D2348;
extern u32 D_001D3650;
extern u32 D_001D3658;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *, const char *, ...);
extern u32 func_00120884(const char *);
extern char *func_00120D28(char *, const char *, u32);
extern u32 func_00151FA8(const char *);
extern void func_00152028(char *, u32);
extern s32 func_001532C8(DmeTime *);
extern s32 func_00153A40(char *, char *, u32 *, s32 *);
extern s32 func_00153EB8(DeviceDescription *, u32, char *);

/* localdecomp:start func_00156340 */
/* Send the discovery datagram once, then use the shared discovery result. */
s32 func_00156340(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32)) {
    SocketOptions options;
    u32 sent = 0;
    u32 address;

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
    if (!D_001A27E4) {
        func_0011D534(&session->transfer->discovery, 0, sizeof(HttpHeaders));
        switch (service) {
        case UPNP_LAYER3_FORWARDING:
            func_00120048(session->transfer->buffer, D_001B79A8, D_001B79F8, 1900, D_001B7370);
            break;
        case UPNP_WAN_COMMON:
            func_00120048(session->transfer->buffer, D_001B79A8, D_001B79F8, 1900, D_001B73A0);
            break;
        case UPNP_WAN_IP:
            func_00120048(session->transfer->buffer, D_001B79A8, D_001B79F8, 1900, D_001B73D8);
            break;
        case UPNP_WAN_PPP:
            func_00120048(session->transfer->buffer, D_001B79A8, D_001B79F8, 1900, D_001B7408);
            break;
        default:
            return 2;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.flags = 1;
        options.capacity = 2048;
        if (D_001A1B6C->connect(&session->transfer->socket, 0, 1900, &options)) {
            return 5;
        }
        address = func_00151FA8(D_001B79F8);
        if (D_001A1B6C->sendTo(session->transfer->socket, address, 1900, session->transfer->buffer,
                               func_00120884(session->transfer->buffer), &sent) ||
            func_00120884(session->transfer->buffer) != sent) {
            D_001A1B6C->close(session->transfer->socket);
            return 8;
        }
    }
    session->pending = 1;
    func_001532C8(&session->transfer->timer);
    session->transfer->onDiscovery = callback;
    session->transfer->id = service;
    return 0;
}
/* localdecomp:end func_00156340 */

/* localdecomp:start func_00156588 */
/* Fetch the device document at the discovered location. */
s32 func_00156588(DmeRequest *session, void (*callback)(DmeRequest *, s32, u32)) {
    SocketOptions options;
    char host[16];
    u32 address = 0;
    s32 port;
    u32 sent;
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
    if (!D_001A27E8) {
        func_0011D534(&D_001D2348, 0, sizeof(DeviceDescription));
        session->transfer->hasHeaders = 0;
        session->transfer->received = 0;
        func_00120D28(session->transfer->buffer, session->transfer->discovery.location, 512);
        status = func_00153A40(session->transfer->buffer, session->transfer->path, &address, &port);
        if (status) {
            return status;
        }
        if (func_00158C28(&session->transfer->parser, 0, session->context) ||
            !session->transfer->parser) {
            return 4;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.flags = 0;
        options.capacity = 2048;
        if (D_001A1B6C->connect(&session->transfer->socket, address, port, &options)) {
            func_00158ED0(session->transfer->parser);
            return 5;
        }
        func_00152028(host, address);
        func_00120048(session->transfer->buffer, D_001B7A08, session->transfer->path, host, port);
        if (D_001A1B6C->send(session->transfer->socket, session->transfer->buffer,
                             func_00120884(session->transfer->buffer), &sent) ||
            func_00120884(session->transfer->buffer) != sent) {
            D_001A1B6C->close(session->transfer->socket);
            func_00158ED0(session->transfer->parser);
            return 8;
        }
    }
    session->pending = 2;
    func_001532C8(&session->transfer->timer);
    session->transfer->onDevice = callback;
    return 0;
}
/* localdecomp:end func_00156588 */

/* localdecomp:start func_001567A0 */
/* Load the description of the requested WAN service and reset its action mask. */
s32 func_001567A0(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32)) {
    SocketOptions options;
    char host[16];
    u32 address = 0;
    s32 port;
    u32 sent;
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
    if (((service & UPNP_WAN_IP) && !D_001A27EC) || ((service & UPNP_WAN_PPP) && !D_001A27F0)) {
        status = func_00153EB8(&D_001D2348, service, session->transfer->buffer);
        if (status) {
            return status;
        }
        status = func_00153A40(session->transfer->buffer, session->transfer->path, &address, &port);
        if (status) {
            return status;
        }
        if (!(service & D_001D2348.services)) {
            return 12;
        }
        if (service == UPNP_WAN_IP) {
            D_001D3650 = 0;
            session->transfer->hasHeaders = 0;
            session->transfer->received = 0;
            if (func_00158C28(&session->transfer->parser, 8, session->context) ||
                !session->transfer->parser) {
                return 4;
            }
        } else if (service == UPNP_WAN_PPP) {
            D_001D3658 = 0;
            session->transfer->hasHeaders = 0;
            session->transfer->received = 0;
            if (func_00158C28(&session->transfer->parser, 7, session->context) ||
                !session->transfer->parser) {
                return 4;
            }
        } else {
            return 2;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.flags = 0;
        options.capacity = 2048;
        if (D_001A1B6C->connect(&session->transfer->socket, address, port, &options)) {
            func_00158ED0(session->transfer->parser);
            return 5;
        }
        func_00152028(host, address);
        func_00120048(session->transfer->buffer, D_001B7A08, session->transfer->path, host, port);
        if (D_001A1B6C->send(session->transfer->socket, session->transfer->buffer,
                             func_00120884(session->transfer->buffer), &sent) ||
            func_00120884(session->transfer->buffer) != sent) {
            D_001A1B6C->close(session->transfer->socket);
            func_00158ED0(session->transfer->parser);
            return 8;
        }
    }
    session->pending = 3;
    func_001532C8(&session->transfer->timer);
    session->transfer->onService = callback;
    session->transfer->id = service;
    return 0;
}
/* localdecomp:end func_001567A0 */
