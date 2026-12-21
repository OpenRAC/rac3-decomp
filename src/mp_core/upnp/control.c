#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 upnp_parser_create(XmlParser **, s32, u32);
extern s32 upnp_parser_destroy(XmlParser *);
extern s32 net_release_transfer(DmeRequest *);
extern s32 upnp_fetch_device(DmeRequest *, void (*)(DmeRequest *, s32, u32));
extern s32 upnp_fetch_service(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32));
extern s32 upnp_request_status(DmeRequest *, u32, void (*)(DmeRequest *, s32, s32, s32));
extern s32 upnp_request_address(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 upnp_request_port_list(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 upnp_add_mapping(DmeRequest *, u32, u32, void (*)(DmeRequest *, s32, u32));
extern s32 net_request_endpoint(DmeRequest *, u32, s32, void (*)(DmeRequest *, s32, s32, s32));
/* --- end of declarations from other files --- */

extern SocketApi *dme_socket_api;
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);

/* localdecomp:start net_create_discovery */
/* net_create_discovery: Allocate a discovery session and transfer block for socket and port.
 * Record the local address and write the session to out. Return zero or an argument, allocation
 * or address error. */
s32 net_create_discovery(DmeRequest **out, DmeItem *socket, u32 port) {
    DmeRequest *session = 0;

    if (!out) {
        return 2;
    }
    *out = 0;
    if (!socket) {
        return 2;
    }
    if (dme_heap_calloc(&session, sizeof(DmeRequest))) {
        return 3;
    }
    if (dme_heap_calloc(&session->transfer, sizeof(DmeTransfer))) {
        dme_heap_free(&session);
        return 3;
    }
    if (dme_socket_api->getAddress(&session->internalAddress)) {
        dme_heap_free(&session->transfer);
        dme_heap_free(&session);
        return 5;
    }
    session->internalPort = port;
    session->socket = socket;
    *out = session;
    return 0;
}
/* localdecomp:end net_create_discovery */

extern SocketApi *dme_socket_api;
extern s32 dme_heap_free(void *);

/* localdecomp:start net_destroy_discovery */
/* net_destroy_discovery: Close any transfer socket and release the transfer and session at
 * handle. Return zero or 2 for null. */
s32 net_destroy_discovery(DmeRequest *handle) {
    DmeRequest *request = 0;

    if (!handle) {
        return 2;
    }
    request = handle;
    if (request->transfer) {
        dme_socket_api->close(request->transfer->socket);
        dme_heap_free(&request->transfer);
    }
    dme_heap_free(&request);
    return 0;
}
/* localdecomp:end net_destroy_discovery */

extern SocketApi *dme_socket_api;
extern s32 upnp_discovery_cached;
extern s32 upnp_device_cached;
extern s32 upnp_ip_cached;
extern s32 upnp_ppp_cached;
extern const char upnp_layer3_target[];
extern const char upnp_wan_common_target[];
extern const char upnp_wan_ip_target[];
extern const char upnp_wan_ppp_target[];
extern const char upnp_search_format[];
extern const char upnp_multicast_address[];
extern const char upnp_get_format[];
extern DeviceDescription upnp_device_description;
extern u32 upnp_ip_actions;
extern u32 upnp_ppp_actions;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *, const char *, ...);
extern u32 func_00120884(const char *);
extern char *func_00120D28(char *, const char *, u32);
extern u32 dme_pack_ipv4(const char *);
extern void dme_print_ipv4(char *, u32);
extern s32 dme_timer_reset(DmeTime *);
extern s32 upnp_split_url(char *, char *, u32 *, s32 *);
extern s32 upnp_description_url(DeviceDescription *, u32, char *);

/* localdecomp:start upnp_start_discovery */
/* upnp_start_discovery: Schedule service discovery on session and save callback. Send to port
 * 1900 if uncached. Return zero or a start error. */
s32 upnp_start_discovery(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    if (!upnp_discovery_cached) {
        func_0011D534(&session->transfer->discovery, 0, sizeof(HttpHeaders));
        switch (service) {
        case UPNP_LAYER3_FORWARDING:
            func_00120048(session->transfer->buffer, upnp_search_format, upnp_multicast_address, 1900, upnp_layer3_target);
            break;
        case UPNP_WAN_COMMON:
            func_00120048(session->transfer->buffer, upnp_search_format, upnp_multicast_address, 1900, upnp_wan_common_target);
            break;
        case UPNP_WAN_IP:
            func_00120048(session->transfer->buffer, upnp_search_format, upnp_multicast_address, 1900, upnp_wan_ip_target);
            break;
        case UPNP_WAN_PPP:
            func_00120048(session->transfer->buffer, upnp_search_format, upnp_multicast_address, 1900, upnp_wan_ppp_target);
            break;
        default:
            return 2;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.flags = 1;
        options.capacity = 2048;
        if (dme_socket_api->connect(&session->transfer->socket, 0, 1900, &options)) {
            return 5;
        }
        address = dme_pack_ipv4(upnp_multicast_address);
        if (dme_socket_api->sendTo(session->transfer->socket, address, 1900, session->transfer->buffer,
                               func_00120884(session->transfer->buffer), &sent) ||
            func_00120884(session->transfer->buffer) != sent) {
            dme_socket_api->close(session->transfer->socket);
            return 8;
        }
    }
    session->pending = 1;
    dme_timer_reset(&session->transfer->timer);
    session->transfer->onDiscovery = callback;
    session->transfer->id = service;
    return 0;
}
/* localdecomp:end upnp_start_discovery */

/* localdecomp:start upnp_fetch_device */
/* upnp_fetch_device: Request the device at the discovery location unless cached. Arm callback
 * on session and return zero or a setup error. */
s32 upnp_fetch_device(DmeRequest *session, void (*callback)(DmeRequest *, s32, u32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    if (!upnp_device_cached) {
        func_0011D534(&upnp_device_description, 0, sizeof(DeviceDescription));
        session->transfer->hasHeaders = 0;
        session->transfer->received = 0;
        func_00120D28(session->transfer->buffer, session->transfer->discovery.location, 512);
        status = upnp_split_url(session->transfer->buffer, session->transfer->path, &address, &port);
        if (status) {
            return status;
        }
        if (upnp_parser_create(&session->transfer->parser, 0, session->context) ||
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
        func_00120048(session->transfer->buffer, upnp_get_format, session->transfer->path, host, port);
        if (dme_socket_api->send(session->transfer->socket, session->transfer->buffer,
                             func_00120884(session->transfer->buffer), &sent) ||
            func_00120884(session->transfer->buffer) != sent) {
            dme_socket_api->close(session->transfer->socket);
            upnp_parser_destroy(session->transfer->parser);
            return 8;
        }
    }
    session->pending = 2;
    dme_timer_reset(&session->transfer->timer);
    session->transfer->onDevice = callback;
    return 0;
}
/* localdecomp:end upnp_fetch_device */

/* localdecomp:start upnp_fetch_service */
/* upnp_fetch_service: Request the selected WAN service description and clear its action mask
 * unless cached. Save callback on session and return zero or a setup error. */
s32 upnp_fetch_service(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    if (((service & UPNP_WAN_IP) && !upnp_ip_cached) || ((service & UPNP_WAN_PPP) && !upnp_ppp_cached)) {
        status = upnp_description_url(&upnp_device_description, service, session->transfer->buffer);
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
        if (service == UPNP_WAN_IP) {
            upnp_ip_actions = 0;
            session->transfer->hasHeaders = 0;
            session->transfer->received = 0;
            if (upnp_parser_create(&session->transfer->parser, 8, session->context) ||
                !session->transfer->parser) {
                return 4;
            }
        } else if (service == UPNP_WAN_PPP) {
            upnp_ppp_actions = 0;
            session->transfer->hasHeaders = 0;
            session->transfer->received = 0;
            if (upnp_parser_create(&session->transfer->parser, 7, session->context) ||
                !session->transfer->parser) {
                return 4;
            }
        } else {
            return 2;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.flags = 0;
        options.capacity = 2048;
        if (dme_socket_api->connect(&session->transfer->socket, address, port, &options)) {
            upnp_parser_destroy(session->transfer->parser);
            return 5;
        }
        dme_print_ipv4(host, address);
        func_00120048(session->transfer->buffer, upnp_get_format, session->transfer->path, host, port);
        if (dme_socket_api->send(session->transfer->socket, session->transfer->buffer,
                             func_00120884(session->transfer->buffer), &sent) ||
            func_00120884(session->transfer->buffer) != sent) {
            dme_socket_api->close(session->transfer->socket);
            upnp_parser_destroy(session->transfer->parser);
            return 8;
        }
    }
    session->pending = 3;
    dme_timer_reset(&session->transfer->timer);
    session->transfer->onService = callback;
    session->transfer->id = service;
    return 0;
}
/* localdecomp:end upnp_fetch_service */

extern const char upnp_empty_text[];
extern const char upnp_status_action[];
extern s32 dme_timer_reset(DmeTime *);
extern s32 upnp_send_action(DmeRequest *, const char *, const char *);

/* localdecomp:start upnp_request_status */
/* upnp_request_status: Start a WAN status query on session for service and save callback.
 * Return the start status. */
s32 upnp_request_status(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, s32, s32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    status = upnp_send_action(session, upnp_status_action, upnp_empty_text);
    if (!status) {
        session->pending = 4;
        dme_timer_reset(&session->transfer->timer);
        session->transfer->onStatus = callback;
        session->transfer->id = service;
    }
    return status;
}
/* localdecomp:end upnp_request_status */

extern const char upnp_empty_text[];
extern const char upnp_external_ip_action[];
extern const char upnp_mapping_count_variable[];
extern s32 upnp_send_query(DmeRequest *, u32, const char *);
extern s32 dme_timer_reset(DmeTime *);
extern s32 upnp_send_action(DmeRequest *, const char *, const char *);

/* localdecomp:start upnp_request_address */
/* upnp_request_address: Request the public IP for service on session and save callback. Return
 * the start status. */
s32 upnp_request_address(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32, u32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    status = upnp_send_action(session, upnp_external_ip_action, upnp_empty_text);
    if (!status) {
        session->pending = 5;
        dme_timer_reset(&session->transfer->timer);
        session->transfer->onAddress = callback;
        session->transfer->id = service;
    }
    return status;
}
/* localdecomp:end upnp_request_address */
/* localdecomp:start upnp_request_port_list */
/* upnp_request_port_list: Query the number of port mappings for service on session before
 * enumeration. Save callback and return the start status. */
s32 upnp_request_port_list(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32, u32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    status = upnp_send_query(session, service, upnp_mapping_count_variable);
    if (!status) {
        session->pending = 6;
        dme_timer_reset(&session->transfer->timer);
        session->transfer->onPort = callback;
        session->transfer->id = service;
    }
    return status;
}
/* localdecomp:end upnp_request_port_list */

extern SocketApi *dme_socket_api;
extern const char upnp_mapping_arguments[];
extern const char upnp_add_action[];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *, const char *, ...);
extern void dme_print_ipv4(char *, u32);
extern s32 dme_timer_reset(DmeTime *);
extern s32 upnp_send_action(DmeRequest *, const char *, const char *);

/* localdecomp:start upnp_add_mapping */
/* upnp_add_mapping: Ask service to map the session's external port to its local endpoint. The
 * port argument is unused. Save callback and return the request status. */
s32 upnp_add_mapping(DmeRequest *session, u32 service, u32 port, void (*callback)(DmeRequest *, s32, u32)) {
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
    if (net_ensure_transfer(session)) {
        return 3;
    }
    session->transfer->id = service;
    dme_print_ipv4(address, session->internalAddress);
    func_00120048(session->transfer->arguments, upnp_mapping_arguments,
                  session->externalPort, session->internalPort, address);
    status = upnp_send_action(session, upnp_add_action, session->transfer->arguments);
    if (!status) {
        session->pending = 7;
        dme_timer_reset(&session->transfer->timer);
        session->transfer->onAdd = callback;
    }
    return status;
}
/* localdecomp:end upnp_add_mapping */

/* localdecomp:start net_request_endpoint */
/* net_request_endpoint: Reset the session's endpoint state. Send a four-byte probe to address
 * and port and save callback. Return zero or a setup or send error. */
s32 net_request_endpoint(DmeRequest *session, u32 address, s32 port,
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
    if (net_ensure_transfer(session)) {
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
    if (dme_socket_api->sendTo(session->socket, session->serverAddress, session->serverPort,
                           packet, 4, &sent) || sent != 4) {
        net_release_transfer(session);
        return 8;
    }
    dme_timer_reset(&session->timer);
    session->retries++;
    session->pending = 10;
    return 0;
}
/* localdecomp:end net_request_endpoint */

/* localdecomp:start net_get_external_endpoint */
/* net_get_external_endpoint: Read the peer's external address and port when idle. Return 7 if
 * pending, 2 for bad arguments or zero. */
s32 net_get_external_endpoint(DmeRequest *peer, u32 *address, u32 *port) {
    if (!peer) {
        return 2;
    }
    if (peer->pending) {
        return 7;
    }
    if (!address) {
        return 2;
    }
    if (!port) {
        return 2;
    }
    *address = peer->externalAddress;
    *port = peer->externalPort;
    return 0;
}
/* localdecomp:end net_get_external_endpoint */

/* localdecomp:start net_mark_endpoint_connected */
/* net_mark_endpoint_connected: Mark state connected when no operation is pending. Return zero,
 * 2 for null or 7 if busy. */
s32 net_mark_endpoint_connected(s32 *state) {
    if (!state) {
        return 2;
    }
    if (state[12]) {
        return 7;
    }
    state[11] = 1;
    return 0;
}
/* localdecomp:end net_mark_endpoint_connected */

/* localdecomp:start net_start_endpoint_discovery */
extern s32 net_ensure_transfer(DmeRequest *);
extern s32 upnp_start_discovery(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32));
extern void upnp_on_discovery(s32 **, s32);

/* net_start_endpoint_discovery: Begin WAN IP discovery on request. Retain server address and
 * port plus complete and user for the final probe. Return start status. */
s32 net_start_endpoint_discovery(DmeRequest *request, u32 address, s32 port,
                  void (*complete)(DmeRequest *, s32, s32, s32, s32, void *), void *user) {
    s32 result;

    if (request == 0) {
        return 2;
    }
    if (request->pending != 0) {
        return 7;
    }
    if (net_ensure_transfer(request) != 0) {
        return 3;
    }
    result = upnp_start_discovery(request, 0x1000, (void (*)(DmeRequest *, s32, u32))upnp_on_discovery);
    if (result == 0) {
        request->serverAddress = address;
        request->transfer->state = 1;
        request->transfer->complete = complete;
        request->user = user;
        request->serverPort = port;
    }
    return result;
}
/* localdecomp:end net_start_endpoint_discovery */

extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start net_ensure_transfer */
/* net_ensure_transfer: Allocate the transfer block on state if missing. Return zero or 3 on
 * allocation failure. */
s32 net_ensure_transfer(DmeRequest *state) {
    if (!state->transfer && dme_heap_calloc(&state->transfer, sizeof(DmeTransfer))) {
        return 3;
    }
    return 0;
}
/* localdecomp:end net_ensure_transfer */

extern s32 dme_heap_free(void *);

/* localdecomp:start net_release_transfer */
/* net_release_transfer: Free the transfer block held by state and return zero. */
s32 net_release_transfer(DmeRequest *state) {
    dme_heap_free(&state->transfer);
    state->transfer = 0;
    return 0;
}
/* localdecomp:end net_release_transfer */
