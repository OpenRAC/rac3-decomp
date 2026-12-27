#include "common.h"
#include "names/levels/shared.h"

typedef struct NetDestroyMsg {
    s32 unk_00;
    u8 pad[124];
} NetDestroyMsg;

/* localdecomp:start func_L39_0066C470 */
extern NetDestroyMsg *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, NetDestroyMsg *);
extern s32 net_time[];

/* Queues a destroy message (type 2) for a UID. */
void net_msg_send_destroy(void *uid) {
    NetDestroyMsg *msg;

    msg = net_msg_alloc();
    if (msg != 0) {
        msg->unk_00 = net_msg_header(2, uid, net_time[0], uid, msg);
    }
}
/* localdecomp:end func_L39_0066C470 */
