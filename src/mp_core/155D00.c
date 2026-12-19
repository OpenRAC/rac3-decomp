#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Callback signatures include the values supplied by the completion paths. */
extern void func_00155FA8(DmeRequest *, s32, u32);
extern void func_00156008(DmeRequest *, s32, u32);
extern void func_00156058(DmeRequest *, s32, s32, s32);
extern void func_001560B8(DmeRequest *, s32, u32, u32);
extern void func_00156108(DmeRequest *, s32, u32, u32);
extern void func_00156158(DmeRequest *, s32, u32);
extern void func_001561A8(DmeRequest *, s32, s32, s32);
extern s32 func_00156588(DmeRequest *, void (*)(DmeRequest *, s32, u32));
extern s32 func_001567A0(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32));
extern s32 func_00156A28(DmeRequest *, u32, void (*)(DmeRequest *, s32, s32, s32));
extern s32 func_00156AE8(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 func_00156BA8(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 func_00156C68(DmeRequest *, u32, u32, void (*)(DmeRequest *, s32, u32));
extern s32 func_00156D50(DmeRequest *, u32, s32, void (*)(DmeRequest *, s32, s32, s32));

/* localdecomp:start func_00155D00 */
/* Start the next asynchronous operation. Its callback selects the following step. */
s32 func_00155D00(DmeRequest *session) {
    s32 status = 0;

    switch (session->transfer->state) {
    case UPNP_IDLE:
    case UPNP_WAITING:
        break;
    case UPNP_DEVICE:
        status = func_00156588(session, func_00155FA8);
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_SERVICE:
        if (!session->transfer->retried) {
            status = func_001567A0(session, UPNP_WAN_IP, func_00156008);
        } else {
            status = func_001567A0(session, UPNP_WAN_PPP, func_00156008);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_STATUS:
        if (!session->transfer->retried) {
            status = func_00156A28(session, UPNP_WAN_IP, func_00156058);
        } else {
            status = func_00156A28(session, UPNP_WAN_PPP, func_00156058);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_ADDRESS:
        if (!session->transfer->retried) {
            status = func_00156AE8(session, UPNP_WAN_IP, func_001560B8);
        } else {
            status = func_00156AE8(session, UPNP_WAN_PPP, func_001560B8);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_PORT:
        if (!session->transfer->retried) {
            status = func_00156BA8(session, UPNP_WAN_IP, func_00156108);
        } else {
            status = func_00156BA8(session, UPNP_WAN_PPP, func_00156108);
        }
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else {
            session->transfer->state = UPNP_ENDPOINT;
        }
        break;
    case UPNP_ADD:
        if (!session->transfer->retried) {
            status = func_00156C68(session, UPNP_WAN_IP, session->externalPort, func_00156158);
        } else {
            status = func_00156C68(session, UPNP_WAN_PPP, session->externalPort, func_00156158);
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
        status = func_00156D50(session, session->serverAddress, session->serverPort, func_001561A8);
        if (!status) {
            session->transfer->state = UPNP_WAITING;
        } else if (session->transfer) {
            session->transfer->state = UPNP_IDLE;
        }
        break;
    }
    return status;
}
/* localdecomp:end func_00155D00 */
