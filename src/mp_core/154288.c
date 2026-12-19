#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern DeviceDescription D_001D2348;
extern u32 D_001D3650;
extern u32 D_001D3658;
extern char D_001D2248[256];
extern s32 D_001A27E8;
extern s32 D_001A27EC;
extern s32 D_001A27F0;
extern s32 D_001A27F8;
extern s32 D_001A27FC;
extern s32 D_001A2800;
extern const char *D_001A2808[];
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *, const char *, ...);
extern u32 func_00120884(const char *);
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);
extern long func_001221D0(s32, s32, s32);
extern u32 func_00151FA8(const char *);
extern void func_00152028(char *, u32);
extern s32 func_001532C8(DmeTime *);
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_00153A40(char *, char *, u32 *, s32 *);
extern s32 func_00153BA0(char *, HttpHeaders *);
extern s32 func_00153F70(DeviceDescription *, u32, char *);
extern s32 func_001540C0(DmeRequest *, s32 *);
extern s32 func_00158C28(XmlParser **, s32, u32);
/* 00158F30 forwards data, length and finalChunk to 00159208. */
extern s32 func_00158F30(XmlParser *parser, const char *data, u32 length, s32 finalChunk);
extern s32 func_00158FA0(XmlParser *, void *);
extern s32 func_00158ED0(XmlParser *);
extern s32 func_00156FD0(DmeRequest *);
extern const char D_001B7370[];
extern const char D_001B73A0[];
extern const char D_001B73D8[];
extern const char D_001B7408[];
extern const char D_001B7438[];
extern const char D_001B7608[];
extern const char D_001B7618[];
extern const char D_001B7630[];
extern const char D_001B77E8[];
extern const char D_001B7858[];
extern const char D_001B7870[];
extern const char D_001B7898[];
extern const char D_001B78B0[];
extern const char D_001B78C8[];
extern const char D_001B78E0[];
extern const char D_001B78F0[];
extern const char D_001B7900[];
extern const char D_001B7908[];
extern const char D_001B7918[];
extern const char D_001B7948[];
extern const char D_001B7968[];

/* localdecomp:start func_00154288 */
/* Check the service identifier in a discovery reply. */
s32 func_00154288(DmeRequest *session, s32 *done) {
    u32 address;
    s32 port = 0;
    u32 received = 0;
    u32 elapsed;

    address = 0;
    if (D_001A1B6C->receiveFrom(session->transfer->socket, &address, &port,
                                session->transfer->buffer, 2048, &received)) {
        *done = 1;
        return 5;
    }
    if (received) {
        *done = 1;
        session->transfer->buffer[received] = 0;
        received = func_00153BA0(session->transfer->buffer, &session->transfer->discovery);
        if (received == 200) {
            switch (session->transfer->id) {
            case UPNP_LAYER3_FORWARDING:
                if (func_00120B70(D_001B7370, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            case UPNP_WAN_COMMON:
                if (func_00120B70(D_001B73A0, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            case UPNP_WAN_IP:
                if (func_00120B70(D_001B73D8, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            case UPNP_WAN_PPP:
                if (func_00120B70(D_001B7408, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            default:
                return 13;
            }
        } else {
            return 11;
        }
    } else {
        func_001532E0(&session->transfer->timer, &elapsed);
        if (elapsed > 5000) {
            *done = 1;
            return 6;
        }
    }
    return 0;
}
/* localdecomp:end func_00154288 */

/* localdecomp:start func_00154418 */
/* Open a control connection and send a state variable query. */
s32 func_00154418(DmeRequest *session, u32 service, const char *body) {
    SocketOptions options;
    char host[16];
    u32 address = 0;
    s32 port;
    u32 sent;
    s32 status;

    session->transfer->soap = 0;
    session->transfer->hasHeaders = 0;
    session->transfer->received = 0;
    status = func_00153F70(&D_001D2348, service, session->transfer->buffer);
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
    if (service != UPNP_WAN_IP && !(service & UPNP_WAN_PPP)) {
        return 2;
    }
    if (func_00158C28(&session->transfer->parser, 10, session->context) ||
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
    func_00120048(session->transfer->buffer, D_001B7438, session->transfer->path,
                  host, port, func_00120884(body) + 284, body);
    if (D_001A1B6C->send(session->transfer->socket, session->transfer->buffer,
                         func_00120884(session->transfer->buffer), &sent) ||
        func_00120884(session->transfer->buffer) != sent) {
        D_001A1B6C->close(session->transfer->socket);
        func_00158ED0(session->transfer->parser);
        return 8;
    }
    return 0;
}
/* localdecomp:end func_00154418 */

/* localdecomp:start func_00154608 */
/* Build the SOAP action request and send its complete envelope. */
s32 func_00154608(DmeRequest *session, const char *action, const char *arguments) {
    SocketOptions options;
    SocketOptions *settings;
    char host[16];
    u32 address = 0;
    s32 port;
    u32 sent;
    u32 length;
    s32 status;

    session->transfer->soap = 1;
    session->transfer->hasHeaders = 0;
    session->transfer->received = 0;
    status = func_00153F70(&D_001D2348, session->transfer->id, session->transfer->buffer);
    if (status) {
        return status;
    }
    status = func_00153A40(session->transfer->buffer, session->transfer->path, &address, &port);
    if (status) {
        return status;
    }
    if (!(session->transfer->id & D_001D2348.services)) {
        return 12;
    }
    if (session->transfer->id != UPNP_WAN_IP && !(session->transfer->id & UPNP_WAN_PPP)) {
        return 2;
    }
    if (func_00158C28(&session->transfer->parser, 11, session->context) ||
        !session->transfer->parser) {
        return 4;
    }
    if (session->transfer->id == UPNP_WAN_IP) {
        func_00120D28(session->transfer->headerText, D_001B7608, 512);
    } else {
        func_00120D28(session->transfer->headerText, D_001B7618, 512);
    }
    settings = &options;
    func_0011D534(settings, 0, sizeof(options));
    options.flags = 0;
    options.capacity = 2048;
    if (D_001A1B6C->connect(&session->transfer->socket, address, port, settings)) {
        func_00158ED0(session->transfer->parser);
        return 5;
    }
    func_00152028(host, address);
    length = func_00120884(arguments) + 215;
    length += func_00120884(session->transfer->headerText) + 2 * func_00120884(action);
    func_00120048(session->transfer->buffer, D_001B7630, session->transfer->path, host, port,
                  length, session->transfer->headerText, action, action,
                  session->transfer->headerText, arguments, action);
    if (D_001A1B6C->send(session->transfer->socket, session->transfer->buffer,
                         func_00120884(session->transfer->buffer), &sent) ||
        func_00120884(session->transfer->buffer) != sent) {
        D_001A1B6C->close(session->transfer->socket);
        func_00158ED0(session->transfer->parser);
        return 8;
    }
    return 0;
}
/* localdecomp:end func_00154608 */

/* localdecomp:start func_00154898 */
/* Collect the device description and its supported services. */
s32 func_00154898(DmeRequest *session) {
    s32 done = 0;
    s32 status = func_001540C0(session, &done);

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            DeviceDescription *device = 0;

            if (!func_00158F30(session->transfer->parser, D_001B77E8, 0, 1) &&
                !func_00158FA0(session->transfer->parser, &device)) {
                func_0011D380(&D_001D2348, device, sizeof(D_001D2348));
                session->transfer->id = D_001D2348.services;
            }
        }
        D_001A27E8 = 1;
        D_001A27F8 = status;
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        session->transfer->onDevice(session, status, session->transfer->id);
        session->transfer->onDevice = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end func_00154898 */

/* localdecomp:start func_001549D8 */
/* Cache the selected WAN service description. */
s32 func_001549D8(DmeRequest *session) {
    s32 done = 0;
    s32 status = func_001540C0(session, &done);

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (session->transfer->id & UPNP_WAN_IP) {
                u32 *data = 0;

                if (!func_00158F30(session->transfer->parser, D_001B77E8, 0, 1) &&
                    !func_00158FA0(session->transfer->parser, &data)) {
                    func_0011D380(&D_001D3650, data, sizeof(D_001D3650));
                    D_001A27EC = 1;
                    D_001A27FC = status;
                }
            } else if (session->transfer->id & UPNP_WAN_PPP) {
                u32 *data = 0;

                if (!func_00158F30(session->transfer->parser, D_001B77E8, 0, 1) &&
                    !func_00158FA0(session->transfer->parser, &data)) {
                    func_0011D380(&D_001D3658, data, sizeof(D_001D3658));
                    D_001A27F0 = 1;
                    D_001A2800 = status;
                }
            }
        }
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        session->transfer->onService(session, status, session->transfer->id);
        session->transfer->onService = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end func_001549D8 */

/* localdecomp:start func_00154B88 */
/* Resolve the connection status, retrying the query as a SOAP action if needed. */
s32 func_00154B88(DmeRequest *session) {
    s32 done = 0;
    s32 status;
    s32 result;
    s32 state = 0;
    u32 i;

    status = func_001540C0(session, &done);
    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!session->transfer->soap) {
                char *text = 0;

                result = func_00158F30(session->transfer->parser, D_001B77E8, 0, 1);
                if (!result) {
                    result = func_00158FA0(session->transfer->parser, &text);
                    if (!result) {
                        func_00120D28(D_001D2248, text, sizeof(D_001D2248));
                    }
                }
            } else {
                SoapFields *fields = 0;

                result = func_00158F30(session->transfer->parser, D_001B77E8, 0, 1);
                if (!result) {
                    result = func_00158FA0(session->transfer->parser, &fields);
                    if (!result) {
                        for (i = 0; i < fields->count; i++) {
                            if (!func_00120B70(D_001B7858, fields->names[i], 256)) {
                                func_00120D28(D_001D2248, fields->values[i], sizeof(D_001D2248));
                            }
                        }
                    }
                }
            }
            if (!result) {
                for (i = 0; D_001A2808[i]; i++) {
                    if (!func_00120B70(D_001D2248, D_001A2808[i], 256)) {
                        break;
                    }
                }
                switch (i) {
                case 0: state = 0; break;
                case 1: state = 1; break;
                case 2: state = 2; break;
                case 3: state = 3; break;
                case 4: state = 4; break;
                case 5: state = 5; break;
                }
            } else {
                status = 4;
            }
        }
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        if (!session->transfer->soap) {
            if (status) {
                status = func_00154608(session, D_001B7870, D_001B77E8);
                if (!status) {
                    func_001532C8(&session->transfer->timer);
                } else {
                    session->transfer->onStatus(session, status, session->transfer->id, state);
                    session->transfer->onStatus = 0;
                    session->pending = 0;
                }
            } else {
                session->transfer->onStatus(session, 0, session->transfer->id, state);
                session->transfer->onStatus = 0;
                session->pending = 0;
            }
        } else {
            session->transfer->onStatus(session, status, session->transfer->id, state);
            session->transfer->onStatus = 0;
            session->pending = 0;
        }
    }
    return status;
}
/* localdecomp:end func_00154B88 */

/* localdecomp:start func_00154EA8 */
/* Read the external IPv4 address from a query or its SOAP fallback. */
s32 func_00154EA8(DmeRequest *session) {
    s32 done = 0;
    s32 status;
    s32 result;
    u32 i;

    status = func_001540C0(session, &done);
    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!session->transfer->soap) {
                char *text = 0;

                result = func_00158F30(session->transfer->parser, D_001B77E8, 0, 1);
                if (!result) {
                    result = func_00158FA0(session->transfer->parser, &text);
                    if (!result) {
                        session->externalAddress = func_00151FA8(text);
                    }
                }
            } else {
                SoapFields *fields = 0;

                result = func_00158F30(session->transfer->parser, D_001B77E8, 0, 1);
                if (!result) {
                    result = func_00158FA0(session->transfer->parser, &fields);
                    if (!result) {
                        for (i = 0; i < fields->count; i++) {
                            if (!func_00120B70(D_001B7898, fields->names[i], 256)) {
                                session->externalAddress = func_00151FA8(fields->values[i]);
                            }
                        }
                    }
                }
            }
            if (result) {
                status = 4;
            }
        }
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        if (!session->transfer->soap) {
            if (status) {
                status = func_00154608(session, D_001B78B0, D_001B77E8);
                if (!status) {
                    func_001532C8(&session->transfer->timer);
                } else {
                    session->transfer->onAddress(session, status, session->transfer->id, session->externalAddress);
                    session->transfer->onAddress = 0;
                    session->pending = 0;
                }
            } else {
                session->transfer->onAddress(session, 0, session->transfer->id, session->externalAddress);
                session->transfer->onAddress = 0;
                session->pending = 0;
            }
        } else {
            session->transfer->onAddress(session, status, session->transfer->id, session->externalAddress);
            session->transfer->onAddress = 0;
            session->pending = 0;
        }
    }
    return status;
}
/* localdecomp:end func_00154EA8 */

/* localdecomp:start func_00155120 */
/* Enumerate port mappings and prefer an existing mapping for this client. */
s32 func_00155120(DmeRequest *session) {
    s32 done = 0;
    s32 status = func_001540C0(session, &done);
    s32 result;

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!session->transfer->soap) {
                char *text = 0;

                result = func_00158F30(session->transfer->parser, D_001B77E8, 0, 1);
                if (!result) {
                    result = func_00158FA0(session->transfer->parser, &text);
                    if (!result) {
                        session->transfer->limit = func_001221D0((s32)text, 0, 10);
                        session->transfer->index = 0;
                        session->externalPort = 0;
                        session->transfer->soap = 1;
                        session->transfer->matched = 0;
                    }
                }
            } else {
                SoapFields *fields = 0;

                result = func_00158F30(session->transfer->parser, D_001B77E8, 0, 1);
                if (!result) {
                    result = func_00158FA0(session->transfer->parser, &fields);
                    if (!result) {
                        s32 addressMatch = 0;
                        s32 protocolMatch = 0;
                        s32 portMatch = 0;
                        u32 port = 0;
                        u32 i;

                        for (i = 0; i < fields->count; i++) {
                            if (!func_00120B70(fields->names[i], D_001B78C8, 256) &&
                                session->internalAddress == func_00151FA8(fields->values[i])) {
                                addressMatch = 1;
                            } else if (!func_00120B70(fields->names[i], D_001B78E0, 256)) {
                                if (session->internalPort == (u32)func_001221D0((s32)fields->values[i], 0, 10)) {
                                    portMatch = 1;
                                }
                            } else if (!func_00120B70(fields->names[i], D_001B78F0, 256) &&
                                       !func_00120B70(fields->values[i], D_001B7900, 256)) {
                                protocolMatch = 1;
                            } else if (!func_00120B70(fields->names[i], D_001B7908, 256)) {
                                port = func_001221D0((s32)fields->values[i], 0, 10);
                            }
                        }
                        if (addressMatch && protocolMatch && portMatch) {
                            session->externalPort = port;
                            session->transfer->matched = 1;
                        } else if (!session->transfer->matched && session->externalPort < port) {
                            session->externalPort = port;
                        }
                    }
                }
            }
            if (result) {
                if (!session->transfer->soap) {
                    session->transfer->limit = 32;
                    session->transfer->index = 0;
                    session->externalPort = 0;
                    session->transfer->soap = 1;
                    session->transfer->matched = 0;
                } else {
                    session->transfer->index = session->transfer->limit;
                }
                status = 0;
            }
        } else {
            if (!session->transfer->soap) {
                session->transfer->limit = 32;
                session->transfer->index = 0;
                session->externalPort = 0;
                session->transfer->soap = 1;
                session->transfer->matched = 0;
            } else {
                session->transfer->index = session->transfer->limit;
            }
        }
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        /* Continue with the next entry, or choose a free port after the last one. */
        if (session->transfer->soap) {
            if (session->transfer->index < session->transfer->limit) {
                func_00120048(session->transfer->arguments, D_001B7918, session->transfer->index);
                session->transfer->index++;
                status = func_00154608(session, D_001B7948, session->transfer->arguments);
                if (!status) {
                    func_001532C8(&session->transfer->timer);
                } else {
                    if (!session->transfer->matched) {
                        if (session->externalPort < session->internalPort) {
                            session->externalPort = session->internalPort;
                        } else {
                            session->externalPort++;
                        }
                    }
                    session->transfer->onPort(session, status, session->transfer->id, session->externalPort);
                    session->transfer->onPort = 0;
                    session->pending = 0;
                }
            } else {
                if (!session->transfer->matched) {
                    if (session->externalPort < session->internalPort) {
                        session->externalPort = session->internalPort;
                    } else {
                        session->externalPort++;
                    }
                }
                if (status == 11) {
                    status = 0;
                }
                session->transfer->onPort(session, status, session->transfer->id, session->externalPort);
                session->transfer->onPort = 0;
                session->pending = 0;
            }
        }
    }
    return status;
}
/* localdecomp:end func_00155120 */

/* localdecomp:start func_00155608 */
/* Report the result of adding a port mapping. */
s32 func_00155608(DmeRequest *session) {
    s32 done = 0;
    s32 status = func_001540C0(session, &done);

    if (status || done) {
        session->mapped = 1;
        if (session->transfer->response.status != 200 || !done) {
            session->mapped = 0;
            status = 11;
        }
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->transfer->onAdd(session, status, session->transfer->id);
        session->transfer->onAdd = 0;
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end func_00155608 */

/* localdecomp:start func_001556E8 */
/* Check that the mapping is enabled for the requested internal address and port. */
s32 func_001556E8(DmeRequest *session) {
    s32 done = 0;
    s32 status = func_001540C0(session, &done);

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!func_00158F30(session->transfer->parser, D_001B77E8, 0, 1)) {
                SoapFields *fields = 0;

                if (!func_00158FA0(session->transfer->parser, &fields)) {
                    s32 addressMatch = 0;
                    s32 portMatch = 0;
                    s32 enabled = 0;
                    u32 i;

                    for (i = 0; i < fields->count; i++) {
                        if (!func_00120B70(fields->names[i], D_001B78C8, 256) &&
                            session->internalAddress == func_00151FA8(fields->values[i])) {
                            addressMatch = 1;
                        } else if (!func_00120B70(fields->names[i], D_001B78E0, 256)) {
                            if (session->internalPort == (u32)func_001221D0((s32)fields->values[i], 0, 10)) {
                                portMatch = 1;
                            }
                        } else if (!func_00120B70(fields->names[i], D_001B7968, 256)) {
                            enabled = func_001221D0((s32)fields->values[i], 0, 10);
                        }
                    }
                    if (addressMatch && portMatch && enabled) {
                        status = 0;
                    } else {
                        status = 13;
                    }
                }
            }
        } else {
            status = 11;
        }
        func_00158ED0(session->transfer->parser);
        session->transfer->parser = 0;
        D_001A1B6C->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->transfer->onVerify(session, status, session->transfer->id);
        session->transfer->onVerify = 0;
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end func_001556E8 */

/* localdecomp:start func_00155960 */
/* Skip the delete request if this session has no active mapping. */
s32 func_00155960(DmeRequest *session) {
    s32 done = 0;
    s32 status = 0;

    if (!session->mapped) {
        session->transfer->onDelete(session, 0, session->transfer->id);
        session->transfer->onDelete = 0;
        session->pending = 0;
    } else {
        status = func_001540C0(session, &done);
        if (status || done) {
            if (session->transfer->response.status != 200 || !done) {
                status = 11;
            }
            func_00158ED0(session->transfer->parser);
            session->transfer->parser = 0;
            D_001A1B6C->close(session->transfer->socket);
            session->transfer->socket = 0;
            func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
            session->transfer->onDelete(session, status, session->transfer->id);
            session->transfer->onDelete = 0;
            session->pending = 0;
        }
    }
    return status;
}
/* localdecomp:end func_00155960 */

/* localdecomp:start func_00155A60 */
/* Read the public endpoint or retry the four-byte probe after a timeout. */
s32 func_00155A60(DmeRequest *session) {
    struct {
        u32 address;
        u16 port;
    } reply;
    u16 port;
    u16 *decoded = &port;
    /* Only the message type byte is written before the send. */
    u8 packet[4];
    u32 source;
    s32 sourcePort;
    u32 received = 0;
    u32 elapsed;
    s32 status = 0;

    port = 0;
    if (!D_001A1B6C->receiveFrom(session->socket, &source, &sourcePort, &reply, 6, &received) &&
        received == 6) {
        if (session->serverAddress == source && sourcePort == session->serverPort) {
            session->externalAddress = reply.address;
            *decoded = (reply.port << 8) | (reply.port >> 8);
            session->externalPort = port;
            session->connected = 1;
            session->status = 0;
            func_001532C8(&session->timer);
            session->pending = 0;
            session->transfer->onEndpoint(session, session->status, session->externalAddress, session->externalPort);
            func_00156FD0(session);
        } else {
            status = 9;
        }
    }
    if (session->pending) {
        func_001532E0(&session->timer, &elapsed);
        if (elapsed > 800) {
            if (session->retries < 5) {
                u32 sent = 0;

                packet[2] = 0xE4;
                if (!D_001A1B6C->sendTo(session->socket, session->serverAddress,
                                        session->serverPort, packet, 4, &sent) && sent == 4) {
                    func_001532C8(&session->timer);
                    session->retries++;
                } else {
                    session->status = 8;
                    session->pending = 0;
                    session->transfer->onEndpoint(session, 8, session->externalAddress, session->externalPort);
                    func_00156FD0(session);
                }
            } else {
                session->status = 6;
                session->pending = 0;
                session->transfer->onEndpoint(session, 6, session->externalAddress, session->externalPort);
                func_00156FD0(session);
            }
        }
    }
    return status;
}
/* localdecomp:end func_00155A60 */

/* localdecomp:start func_00155C70 */
/* Refresh the public endpoint while connected. */
s32 func_00155C70(DmeRequest *session) {
    /* Only the message type byte is written before the send. */
    u8 packet[4];
    u32 elapsed;
    u32 sent = 0;

    if (session->connected) {
        func_001532E0(&session->timer, &elapsed);
        if (elapsed > 5000) {
            packet[3] = 0xD4;
            D_001A1B6C->sendTo(session->socket, session->serverAddress,
                               session->serverPort, packet, 4, &sent);
            func_001532C8(&session->timer);
        }
    }
    return 0;
}
/* localdecomp:end func_00155C70 */
