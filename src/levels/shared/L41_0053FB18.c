#include "common.h"

/* localdecomp:start func_L41_0053FB18 */
extern void *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, s32, s32, s32, void *);
extern s32 D_001A5DF8[];

/* guber_group_send: queues a type-3 network message for a group UID carrying a list of count member UIDs (ranger_bot_squad_send_create sends the five units it just made).
 * @return the group UID, or -1 for a negative count or no message buffer */
s32 func_L41_0053FB18(s32 group_uid, s32 count, s32 *uids) {
    u8 *message;
    s32 *cursor;
    s32 cnt;
    s32 *src;
    s32 off;

    cnt = count;
    src = uids;
    if (cnt < 0) {
        return -1;
    }
    message = func_L39_0066C2B8();
    if (message == 0) {
        return -1;
    }
    off = func_L39_0066C280(3, group_uid, D_001A5DF8[0], cnt, message);
    cursor = (s32 *)(message + off);
    if (cnt > 0) {
        s32 *p = src;
        s32 k = cnt;
        do {
            *cursor++ = *p++;
        } while (--k != 0);
    }
    *(s32 *)message = (s32)cursor - (s32)message;
    return group_uid;
}
/* localdecomp:end func_L41_0053FB18 */
