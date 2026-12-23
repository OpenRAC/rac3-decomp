#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003EDB38 */
extern s32 net_time[];
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/* unit_net_send_value: queues a type-4 network message for unit uid, 500 ticks ahead, carrying the s32 at pVar +0x26C; arg goes into the header's fourth word.
 * @param uid the unit's UID
 * @param arg header word
 * @param moby the unit moby */
void unit_net_send_value(void *uid, void *arg, u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *msg = net_msg_alloc();
    u8 *cursor;
    s32 off;

    if (msg != 0) {
        off = net_msg_header(4, uid, net_time[0] + 0x1F4, arg, msg);
        cursor = msg + off;
        *(s32 *)cursor = *(s32 *)(vars + 0x26C);
        cursor += 4;
        *(s32 *)msg = (s32)cursor - (s32)msg;
    }
}
/* localdecomp:end func_L40_003EDB38 */
