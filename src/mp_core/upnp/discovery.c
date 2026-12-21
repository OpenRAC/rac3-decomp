#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SocketApi *dme_socket_api;
extern DeviceDescription upnp_device_description;
extern u32 upnp_ip_actions;
extern u32 upnp_ppp_actions;
extern char upnp_status_text[256];
extern s32 upnp_device_cached;
extern s32 upnp_ip_cached;
extern s32 upnp_ppp_cached;
extern s32 upnp_device_status;
extern s32 upnp_ip_status;
extern s32 upnp_ppp_status;
extern const char *upnp_status_names[];
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *, const char *, ...);
extern u32 func_00120884(const char *);
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);
extern long func_001221D0(s32, s32, s32);
extern u32 dme_pack_ipv4(const char *);
extern void dme_print_ipv4(char *, u32);
extern s32 dme_timer_reset(DmeTime *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 upnp_split_url(char *, char *, u32 *, s32 *);
extern s32 upnp_parse_headers(char *, HttpHeaders *);
extern s32 upnp_control_url(DeviceDescription *, u32, char *);
extern s32 upnp_receive_http(DmeRequest *, s32 *);
extern s32 upnp_parser_create(XmlParser **, s32, u32);
/* 00158F30 forwards data, length and finalChunk to 00159208. */
extern s32 upnp_parser_feed(XmlParser *parser, const char *data, u32 length, s32 finalChunk);
extern s32 upnp_parser_result(XmlParser *, void *);
extern s32 upnp_parser_destroy(XmlParser *);
extern s32 net_release_transfer(DmeRequest *);
extern const char upnp_layer3_target[];
extern const char upnp_wan_common_target[];
extern const char upnp_wan_ip_target[];
extern const char upnp_wan_ppp_target[];
extern const char upnp_query_format[];
extern const char upnp_ip_service_name[];
extern const char upnp_ppp_service_name[];
extern const char upnp_action_format[];
extern const char upnp_empty_text[];
extern const char upnp_status_field[];
extern const char upnp_status_action[];
extern const char upnp_external_ip_field[];
extern const char upnp_external_ip_action[];
extern const char upnp_internal_client_field[];
extern const char upnp_internal_port_field[];
extern const char upnp_protocol_field[];
extern const char upnp_mapping_protocol[];
extern const char upnp_external_port_field[];
extern const char upnp_index_format[];
extern const char upnp_mapping_entry_action[];
extern const char upnp_enabled_field[];

/* localdecomp:start upnp_poll_discovery */
/* upnp_poll_discovery: Check the session's SSDP reply against the requested service. Set done
 * on a reply, failure or five-second timeout. Return zero or a discovery error. */
s32 upnp_poll_discovery(DmeRequest *session, s32 *done) {
    u32 address;
    s32 port = 0;
    u32 received = 0;
    u32 elapsed;

    address = 0;
    if (dme_socket_api->receiveFrom(session->transfer->socket, &address, &port,
                                session->transfer->buffer, 2048, &received)) {
        *done = 1;
        return 5;
    }
    if (received) {
        *done = 1;
        session->transfer->buffer[received] = 0;
        received = upnp_parse_headers(session->transfer->buffer, &session->transfer->discovery);
        if (received == 200) {
            switch (session->transfer->id) {
            case UPNP_LAYER3_FORWARDING:
                if (func_00120B70(upnp_layer3_target, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            case UPNP_WAN_COMMON:
                if (func_00120B70(upnp_wan_common_target, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            case UPNP_WAN_IP:
                if (func_00120B70(upnp_wan_ip_target, session->transfer->discovery.target, 512)) {
                    return 10;
                }
                break;
            case UPNP_WAN_PPP:
                if (func_00120B70(upnp_wan_ppp_target, session->transfer->discovery.target, 512)) {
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
        dme_timer_elapsed(&session->transfer->timer, &elapsed);
        if (elapsed > 5000) {
            *done = 1;
            return 6;
        }
    }
    return 0;
}
/* localdecomp:end upnp_poll_discovery */

/* localdecomp:start upnp_send_query */
/* upnp_send_query: Open the control URL for service and send a state variable query with body.
 * Keep the parser and socket on session. Return zero or a setup or send error. */
s32 upnp_send_query(DmeRequest *session, u32 service, const char *body) {
    SocketOptions options;
    char host[16];
    u32 address = 0;
    s32 port;
    u32 sent;
    s32 status;

    session->transfer->soap = 0;
    session->transfer->hasHeaders = 0;
    session->transfer->received = 0;
    status = upnp_control_url(&upnp_device_description, service, session->transfer->buffer);
    if (status) {
        return status;
    }
    status = upnp_split_url(session->transfer->buffer, session->transfer->path, &address, &port);
    if (status) {
        return status;
    }
    if (!(service & upnp_device_description.services)) {
        return 12;
    }
    if (service != UPNP_WAN_IP && !(service & UPNP_WAN_PPP)) {
        return 2;
    }
    if (upnp_parser_create(&session->transfer->parser, 10, session->context) ||
        !session->transfer->parser) {
        return 4;
    }
    func_0011D534(&options, 0, sizeof(options));
    options.flags = 0;
    options.capacity = 2048;
    if (dme_socket_api->connect(&session->transfer->socket, address, port, &options)) {
        upnp_parser_destroy(session->transfer->parser);
        return 5;
    }
    dme_print_ipv4(host, address);
    func_00120048(session->transfer->buffer, upnp_query_format, session->transfer->path,
                  host, port, func_00120884(body) + 284, body);
    if (dme_socket_api->send(session->transfer->socket, session->transfer->buffer,
                         func_00120884(session->transfer->buffer), &sent) ||
        func_00120884(session->transfer->buffer) != sent) {
        dme_socket_api->close(session->transfer->socket);
        upnp_parser_destroy(session->transfer->parser);
        return 8;
    }
    return 0;
}
/* localdecomp:end upnp_send_query */

/* localdecomp:start upnp_send_action */
/* upnp_send_action: Send a SOAP action and arguments to the WAN service selected on session.
 * Return zero or a setup or send error. */
s32 upnp_send_action(DmeRequest *session, const char *action, const char *arguments) {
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
    status = upnp_control_url(&upnp_device_description, session->transfer->id, session->transfer->buffer);
    if (status) {
        return status;
    }
    status = upnp_split_url(session->transfer->buffer, session->transfer->path, &address, &port);
    if (status) {
        return status;
    }
    if (!(session->transfer->id & upnp_device_description.services)) {
        return 12;
    }
    if (session->transfer->id != UPNP_WAN_IP && !(session->transfer->id & UPNP_WAN_PPP)) {
        return 2;
    }
    if (upnp_parser_create(&session->transfer->parser, 11, session->context) ||
        !session->transfer->parser) {
        return 4;
    }
    if (session->transfer->id == UPNP_WAN_IP) {
        func_00120D28(session->transfer->headerText, upnp_ip_service_name, 512);
    } else {
        func_00120D28(session->transfer->headerText, upnp_ppp_service_name, 512);
    }
    settings = &options;
    func_0011D534(settings, 0, sizeof(options));
    options.flags = 0;
    options.capacity = 2048;
    if (dme_socket_api->connect(&session->transfer->socket, address, port, settings)) {
        upnp_parser_destroy(session->transfer->parser);
        return 5;
    }
    dme_print_ipv4(host, address);
    /* The body length includes fixed XML, the service name and both action tags. */
    length = func_00120884(arguments) + 215;
    length += func_00120884(session->transfer->headerText) + 2 * func_00120884(action);
    func_00120048(session->transfer->buffer, upnp_action_format, session->transfer->path, host, port,
                  length, session->transfer->headerText, action, action,
                  session->transfer->headerText, arguments, action);
    if (dme_socket_api->send(session->transfer->socket, session->transfer->buffer,
                         func_00120884(session->transfer->buffer), &sent) ||
        func_00120884(session->transfer->buffer) != sent) {
        dme_socket_api->close(session->transfer->socket);
        upnp_parser_destroy(session->transfer->parser);
        return 8;
    }
    return 0;
}
/* localdecomp:end upnp_send_action */

/* localdecomp:start upnp_poll_device */
/* upnp_poll_device: Finish the session's device description, cache advertised services and
 * notify onDevice. Return HTTP receive status. */
s32 upnp_poll_device(DmeRequest *session) {
    s32 done = 0;
    s32 status = upnp_receive_http(session, &done);

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            DeviceDescription *device = 0;

            if (!upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1) &&
                !upnp_parser_result(session->transfer->parser, &device)) {
                func_0011D380(&upnp_device_description, device, sizeof(upnp_device_description));
                session->transfer->id = upnp_device_description.services;
            }
        }
        upnp_device_cached = 1;
        upnp_device_status = status;
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        session->transfer->onDevice(session, status, session->transfer->id);
        session->transfer->onDevice = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end upnp_poll_device */

/* localdecomp:start upnp_poll_service */
/* upnp_poll_service: Finish the session's WAN IP or PPP description and cache the supported
 * actions. Notify onService and return receive status. */
s32 upnp_poll_service(DmeRequest *session) {
    s32 done = 0;
    s32 status = upnp_receive_http(session, &done);

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (session->transfer->id & UPNP_WAN_IP) {
                u32 *data = 0;

                if (!upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1) &&
                    !upnp_parser_result(session->transfer->parser, &data)) {
                    func_0011D380(&upnp_ip_actions, data, sizeof(upnp_ip_actions));
                    upnp_ip_cached = 1;
                    upnp_ip_status = status;
                }
            } else if (session->transfer->id & UPNP_WAN_PPP) {
                u32 *data = 0;

                if (!upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1) &&
                    !upnp_parser_result(session->transfer->parser, &data)) {
                    func_0011D380(&upnp_ppp_actions, data, sizeof(upnp_ppp_actions));
                    upnp_ppp_cached = 1;
                    upnp_ppp_status = status;
                }
            }
        }
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        session->transfer->onService(session, status, session->transfer->id);
        session->transfer->onService = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end upnp_poll_service */

/* localdecomp:start upnp_poll_status */
/* upnp_poll_status: Translate the session's connection status text into a state for onStatus.
 * Retry a failed plain query with SOAP. Return transfer status. */
s32 upnp_poll_status(DmeRequest *session) {
    s32 done = 0;
    s32 status;
    s32 result;
    s32 state = 0;
    u32 i;

    status = upnp_receive_http(session, &done);
    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!session->transfer->soap) {
                char *text = 0;

                result = upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1);
                if (!result) {
                    result = upnp_parser_result(session->transfer->parser, &text);
                    if (!result) {
                        func_00120D28(upnp_status_text, text, sizeof(upnp_status_text));
                    }
                }
            } else {
                SoapFields *fields = 0;

                result = upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1);
                if (!result) {
                    result = upnp_parser_result(session->transfer->parser, &fields);
                    if (!result) {
                        for (i = 0; i < fields->count; i++) {
                            if (!func_00120B70(upnp_status_field, fields->names[i], 256)) {
                                func_00120D28(upnp_status_text, fields->values[i], sizeof(upnp_status_text));
                            }
                        }
                    }
                }
            }
            if (!result) {
                for (i = 0; upnp_status_names[i]; i++) {
                    if (!func_00120B70(upnp_status_text, upnp_status_names[i], 256)) {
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
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        if (!session->transfer->soap) {
            if (status) {
                status = upnp_send_action(session, upnp_status_action, upnp_empty_text);
                if (!status) {
                    dme_timer_reset(&session->transfer->timer);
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
/* localdecomp:end upnp_poll_status */

/* localdecomp:start upnp_poll_external_address */
/* upnp_poll_external_address: Read the public IPv4 address into session and notify onAddress.
 * Fall back to SOAP on a failed plain query. Return transfer status. */
s32 upnp_poll_external_address(DmeRequest *session) {
    s32 done = 0;
    s32 status;
    s32 result;
    u32 i;

    status = upnp_receive_http(session, &done);
    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!session->transfer->soap) {
                char *text = 0;

                result = upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1);
                if (!result) {
                    result = upnp_parser_result(session->transfer->parser, &text);
                    if (!result) {
                        session->externalAddress = dme_pack_ipv4(text);
                    }
                }
            } else {
                SoapFields *fields = 0;

                result = upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1);
                if (!result) {
                    result = upnp_parser_result(session->transfer->parser, &fields);
                    if (!result) {
                        for (i = 0; i < fields->count; i++) {
                            if (!func_00120B70(upnp_external_ip_field, fields->names[i], 256)) {
                                session->externalAddress = dme_pack_ipv4(fields->values[i]);
                            }
                        }
                    }
                }
            }
            if (result) {
                status = 4;
            }
        }
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        if (!session->transfer->soap) {
            if (status) {
                status = upnp_send_action(session, upnp_external_ip_action, upnp_empty_text);
                if (!status) {
                    dme_timer_reset(&session->transfer->timer);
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
/* localdecomp:end upnp_poll_external_address */

/* localdecomp:start upnp_poll_port_list */
/* upnp_poll_port_list: Scan session mappings for the internal address, port and protocol. Reuse
 * a match or select a new external port. Return transfer status. */
s32 upnp_poll_port_list(DmeRequest *session) {
    s32 done = 0;
    s32 status = upnp_receive_http(session, &done);
    s32 result;

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!session->transfer->soap) {
                char *text = 0;

                result = upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1);
                if (!result) {
                    result = upnp_parser_result(session->transfer->parser, &text);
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

                result = upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1);
                if (!result) {
                    result = upnp_parser_result(session->transfer->parser, &fields);
                    if (!result) {
                        s32 addressMatch = 0;
                        s32 protocolMatch = 0;
                        s32 portMatch = 0;
                        u32 port = 0;
                        u32 i;

                        for (i = 0; i < fields->count; i++) {
                            if (!func_00120B70(fields->names[i], upnp_internal_client_field, 256) &&
                                session->internalAddress == dme_pack_ipv4(fields->values[i])) {
                                addressMatch = 1;
                            } else if (!func_00120B70(fields->names[i], upnp_internal_port_field, 256)) {
                                if (session->internalPort == (u32)func_001221D0((s32)fields->values[i], 0, 10)) {
                                    portMatch = 1;
                                }
                            } else if (!func_00120B70(fields->names[i], upnp_protocol_field, 256) &&
                                       !func_00120B70(fields->values[i], upnp_mapping_protocol, 256)) {
                                protocolMatch = 1;
                            } else if (!func_00120B70(fields->names[i], upnp_external_port_field, 256)) {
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
                    /* Fall back to scanning 32 entries if the router omitted the count. */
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
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        /* Continue with the next entry, or choose a free port after the last one. */
        if (session->transfer->soap) {
            if (session->transfer->index < session->transfer->limit) {
                func_00120048(session->transfer->arguments, upnp_index_format, session->transfer->index);
                session->transfer->index++;
                status = upnp_send_action(session, upnp_mapping_entry_action, session->transfer->arguments);
                if (!status) {
                    dme_timer_reset(&session->transfer->timer);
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
/* localdecomp:end upnp_poll_port_list */

/* localdecomp:start upnp_poll_add_mapping */
/* upnp_poll_add_mapping: Mark session mapped on a complete HTTP 200 reply and notify onAdd.
 * Return transfer status or 11 for a bad response. */
s32 upnp_poll_add_mapping(DmeRequest *session) {
    s32 done = 0;
    s32 status = upnp_receive_http(session, &done);

    if (status || done) {
        session->mapped = 1;
        if (session->transfer->response.status != 200 || !done) {
            session->mapped = 0;
            status = 11;
        }
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->transfer->onAdd(session, status, session->transfer->id);
        session->transfer->onAdd = 0;
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end upnp_poll_add_mapping */

/* localdecomp:start upnp_poll_verify_mapping */
/* upnp_poll_verify_mapping: Check the session's mapping for the expected client, port and
 * enabled flag. Notify onVerify and return status, including 13 for a mismatch. */
s32 upnp_poll_verify_mapping(DmeRequest *session) {
    s32 done = 0;
    s32 status = upnp_receive_http(session, &done);

    if (status || done) {
        if (session->transfer->response.status == 200 && done) {
            if (!upnp_parser_feed(session->transfer->parser, upnp_empty_text, 0, 1)) {
                SoapFields *fields = 0;

                if (!upnp_parser_result(session->transfer->parser, &fields)) {
                    s32 addressMatch = 0;
                    s32 portMatch = 0;
                    s32 enabled = 0;
                    u32 i;

                    for (i = 0; i < fields->count; i++) {
                        if (!func_00120B70(fields->names[i], upnp_internal_client_field, 256) &&
                            session->internalAddress == dme_pack_ipv4(fields->values[i])) {
                            addressMatch = 1;
                        } else if (!func_00120B70(fields->names[i], upnp_internal_port_field, 256)) {
                            if (session->internalPort == (u32)func_001221D0((s32)fields->values[i], 0, 10)) {
                                portMatch = 1;
                            }
                        } else if (!func_00120B70(fields->names[i], upnp_enabled_field, 256)) {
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
        upnp_parser_destroy(session->transfer->parser);
        session->transfer->parser = 0;
        dme_socket_api->close(session->transfer->socket);
        session->transfer->socket = 0;
        func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
        session->transfer->onVerify(session, status, session->transfer->id);
        session->transfer->onVerify = 0;
        session->pending = 0;
    }
    return status;
}
/* localdecomp:end upnp_poll_verify_mapping */

/* localdecomp:start upnp_poll_delete_mapping */
/* upnp_poll_delete_mapping: Complete immediately for an unmapped session or wait for the delete
 * response. Notify onDelete and return status. */
s32 upnp_poll_delete_mapping(DmeRequest *session) {
    s32 done = 0;
    s32 status = 0;

    if (!session->mapped) {
        session->transfer->onDelete(session, 0, session->transfer->id);
        session->transfer->onDelete = 0;
        session->pending = 0;
    } else {
        status = upnp_receive_http(session, &done);
        if (status || done) {
            if (session->transfer->response.status != 200 || !done) {
                status = 11;
            }
            upnp_parser_destroy(session->transfer->parser);
            session->transfer->parser = 0;
            dme_socket_api->close(session->transfer->socket);
            session->transfer->socket = 0;
            func_0011D534(&session->transfer->response, 0, sizeof(HttpHeaders));
            session->transfer->onDelete(session, status, session->transfer->id);
            session->transfer->onDelete = 0;
            session->pending = 0;
        }
    }
    return status;
}
/* localdecomp:end upnp_poll_delete_mapping */

/* localdecomp:start net_poll_external_endpoint */
/* net_poll_external_endpoint: Accept a six-byte address and port reply from the session server
 * and notify onEndpoint. Retry the probe on timeout. Return 9 for an unexpected sender or zero. */
s32 net_poll_external_endpoint(DmeRequest *session) {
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
    if (!dme_socket_api->receiveFrom(session->socket, &source, &sourcePort, &reply, 6, &received) &&
        received == 6) {
        if (session->serverAddress == source && sourcePort == session->serverPort) {
            session->externalAddress = reply.address;
            *decoded = (reply.port << 8) | (reply.port >> 8);
            session->externalPort = port;
            session->connected = 1;
            session->status = 0;
            dme_timer_reset(&session->timer);
            session->pending = 0;
            session->transfer->onEndpoint(session, session->status, session->externalAddress, session->externalPort);
            net_release_transfer(session);
        } else {
            status = 9;
        }
    }
    if (session->pending) {
        dme_timer_elapsed(&session->timer, &elapsed);
        /* Retry at 800 ms intervals up to five times. */
        if (elapsed > 800) {
            if (session->retries < 5) {
                u32 sent = 0;

                packet[2] = 0xE4;
                if (!dme_socket_api->sendTo(session->socket, session->serverAddress,
                                        session->serverPort, packet, 4, &sent) && sent == 4) {
                    dme_timer_reset(&session->timer);
                    session->retries++;
                } else {
                    session->status = 8;
                    session->pending = 0;
                    session->transfer->onEndpoint(session, 8, session->externalAddress, session->externalPort);
                    net_release_transfer(session);
                }
            } else {
                session->status = 6;
                session->pending = 0;
                session->transfer->onEndpoint(session, 6, session->externalAddress, session->externalPort);
                net_release_transfer(session);
            }
        }
    }
    return status;
}
/* localdecomp:end net_poll_external_endpoint */

/* localdecomp:start net_keep_endpoint_alive */
/* net_keep_endpoint_alive: Send a four-byte keepalive every five seconds while session is
 * connected. Return zero. */
s32 net_keep_endpoint_alive(DmeRequest *session) {
    /* Only the message type byte is written before the send. */
    u8 packet[4];
    u32 elapsed;
    u32 sent = 0;

    if (session->connected) {
        dme_timer_elapsed(&session->timer, &elapsed);
        if (elapsed > 5000) {
            packet[3] = 0xD4;
            dme_socket_api->sendTo(session->socket, session->serverAddress,
                               session->serverPort, packet, 4, &sent);
            dme_timer_reset(&session->timer);
        }
    }
    return 0;
}
/* localdecomp:end net_keep_endpoint_alive */
