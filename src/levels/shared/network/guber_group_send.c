#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L41_0053FB18 */
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, void *);
extern s32 net_time[];

/*
 * Queues a type-3 network message for a group UID carrying a list of count member UIDs
 * (ranger_bot_squad_send_create sends the five units it just made).
 * @return the group UID, or -1 for a negative count or no message buffer.
 */
s32 guber_group_send(s32 group_uid, s32 count, s32 *uids) {
    struct MsgRecord *message;
    s32 *cursor;
    s32 cnt;
    s32 *src;
    s32 off;

    cnt = count;
    src = uids;
    if (cnt < 0) {
        return -1;
    }
    message = net_msg_alloc();
    if (message == 0) {
        return -1;
    }
    off = net_msg_header(3, group_uid, net_time[0], cnt, message);
    cursor = (s32 *)((u8 *)message + off);
    if (cnt > 0) {
        s32 *p = src;
        s32 k = cnt;
        do {
            *cursor++ = *p++;
        } while (--k != 0);
    }
    message->msg = (s32)cursor - (s32)message;
    return group_uid;
}
/* localdecomp:end func_L41_0053FB18 */
