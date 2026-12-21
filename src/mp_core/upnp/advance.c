#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Callback signatures include the values supplied by the completion paths. */
extern void upnp_on_device(DmeRequest *, s32, u32);
extern void upnp_on_service(DmeRequest *, s32, u32);
extern void upnp_on_status(DmeRequest *, s32, s32, s32);
extern void upnp_on_address(DmeRequest *, s32, u32, u32);
extern void upnp_on_port(DmeRequest *, s32, u32, u32);
extern void upnp_on_add(DmeRequest *, s32, u32);
extern void net_on_endpoint(DmeRequest *, s32, s32, s32);
extern s32 upnp_fetch_device(DmeRequest *, void (*)(DmeRequest *, s32, u32));
extern s32 upnp_fetch_service(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32));
extern s32 upnp_request_status(DmeRequest *, u32, void (*)(DmeRequest *, s32, s32, s32));
extern s32 upnp_request_address(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 upnp_request_port_list(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 upnp_add_mapping(DmeRequest *, u32, u32, void (*)(DmeRequest *, s32, u32));
extern s32 net_request_endpoint(DmeRequest *, u32, s32, void (*)(DmeRequest *, s32, s32, s32));

/* localdecomp:start upnp_advance */
/* upnp_advance: Start the next session operation. Its callback selects the following step.
 * Prefer WAN IP, try PPP on retry and finish with the endpoint probe. Return the operation
 * status. */
s32 upnp_advance(DmeRequest *session) {
    s32 status = 0;

    switch (session->transfer->state) {
    case UPNP_IDLE:
    case UPNP_WAITING:
        break;
    case UPNP_DEVICE:
        status = upnp_fetch_device(session, upnp_on_device);
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_SERVICE:
        if (!session->transfer->retried) {
            status = upnp_fetch_service(session, UPNP_WAN_IP, upnp_on_service);
        } else {
            status = upnp_fetch_service(session, UPNP_WAN_PPP, upnp_on_service);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_STATUS:
        if (!session->transfer->retried) {
            status = upnp_request_status(session, UPNP_WAN_IP, upnp_on_status);
        } else {
            status = upnp_request_status(session, UPNP_WAN_PPP, upnp_on_status);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_ADDRESS:
        if (!session->transfer->retried) {
            status = upnp_request_address(session, UPNP_WAN_IP, upnp_on_address);
        } else {
            status = upnp_request_address(session, UPNP_WAN_PPP, upnp_on_address);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_PORT:
        if (!session->transfer->retried) {
            status = upnp_request_port_list(session, UPNP_WAN_IP, upnp_on_port);
        } else {
            status = upnp_request_port_list(session, UPNP_WAN_PPP, upnp_on_port);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_ADD:
        if (!session->transfer->retried) {
            status = upnp_add_mapping(session, UPNP_WAN_IP, session->externalPort, upnp_on_add);
        } else {
            status = upnp_add_mapping(session, UPNP_WAN_PPP, session->externalPort, upnp_on_add);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else if (!session->transfer->addRetried) {
            session->transfer->state = UPNP_PORT;
            session->transfer->addRetried = 1;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_ENDPOINT:
        status = net_request_endpoint(session, session->serverAddress, session->serverPort, net_on_endpoint);
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else if (session->transfer) {
            session->transfer->state = UPNP_IDLE;
        }
        break;
    }
    return status;
}
/* localdecomp:end upnp_advance */

/* localdecomp:start upnp_on_discovery */
/* upnp_on_discovery: Use discovery status to select device lookup on session or go directly to
 * the endpoint probe. */
void upnp_on_discovery(s32 **session, s32 status) {
    if (session) {
        if (!status) {
            session[14][3] = 2;
        } else {
            session[14][3] = 8;
        }
    }
}
/* localdecomp:end upnp_on_discovery */

/* localdecomp:start upnp_on_device */
/* upnp_on_device: Choose the next request step from status and service flags. Prefer IP over
 * PPP and fall back to probing. */
void upnp_on_device(DmeRequest *request, s32 status, u32 flags) {
    if (request) {
        if (!status) {
            /* The service mask uses 0x1000 for WAN IP and 0x800 for WAN PPP. */
            if (flags & 0x1000) {
                request->transfer->state = 3;
                return;
            }
            if (flags & 0x800) {
                request->transfer->retried = 1;
                request->transfer->state = 3;
                return;
            }
        }
        request->transfer->state = 8;
    }
}
/* localdecomp:end upnp_on_device */

/* localdecomp:start upnp_on_service */
/* upnp_on_service: Advance request to address lookup on successful status. Otherwise retry PPP
 * once before the endpoint probe. */
void upnp_on_service(DmeRequest *request, s32 status, u32 unusedServices) {
    if (request) {
        if (!status) {
            request->transfer->state = 5;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end upnp_on_service */

/* localdecomp:start upnp_on_status */
/* upnp_on_status: Advance request to address lookup for successful status and connectionState
 * 2. Otherwise retry PPP or probe. */
void upnp_on_status(DmeRequest *request, s32 status, s32 unusedService, s32 connectionState) {
    if (request) {
        if (!status && connectionState == 2) {
            request->transfer->state = 5;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end upnp_on_status */

/* localdecomp:start upnp_on_address */
/* upnp_on_address: Advance request to the port scan on successful status. Otherwise retry PPP
 * or probe. */
void upnp_on_address(DmeRequest *request, s32 status, u32 unusedService, u32 unusedAddress) {
    if (request) {
        if (!status) {
            request->transfer->state = 6;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end upnp_on_address */

/* localdecomp:start upnp_on_port */
/* upnp_on_port: Advance request to mapping creation on successful status. Otherwise retry PPP
 * or probe. */
void upnp_on_port(DmeRequest *request, s32 status, u32 unusedService, u32 unusedPort) {
    if (request) {
        if (!status) {
            request->transfer->state = 7;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end upnp_on_port */

/* localdecomp:start upnp_on_add */
/* upnp_on_add: After a successful mapping status send request to the endpoint probe. On failure
 * allow one PPP retry. */
void upnp_on_add(DmeRequest *request, s32 status, u32 unusedService) {
    if (request) {
        if (!status) {
            request->transfer->state = 8;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end upnp_on_add */

/* localdecomp:start net_on_endpoint */
/* net_on_endpoint: Return request to idle, deliver status, address and port to its completion
 * handler and clear callback state. */
void net_on_endpoint(DmeRequest *request, s32 status, s32 address, s32 port) {
    if (request) {
        request->transfer->state = 0;
        request->transfer->complete(request, status, request->transfer->id, address, port, request->user);
        request->transfer->complete = 0;
        request->user = 0;
    }
}
/* localdecomp:end net_on_endpoint */

LINKER_REMNANT("asm/mp_core/remnants", func_001561F8);
