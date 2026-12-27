#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_003EDB38 */
extern s32 net_time[];
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/*
 * Queues a type-4 network message for unit uid, 500 ticks ahead, carrying the s32 at pVar +0x26C;
 * arg goes into the header's fourth word.
 * @param uid the unit's UID
 * @param arg header word
 * @param moby the unit moby.
 */
void unit_net_send_value(void *uid, void *arg, struct Moby *moby) {
    struct SquadVars *vars = moby->pvar;
    struct MsgRecord *msg = net_msg_alloc();
    u8 *cursor;
    s32 off;

    if (msg != 0) {
        off = net_msg_header(4, uid, net_time[0] + 0x1F4, arg, msg);
        cursor = (u8 *)msg + off;
        *(s32 *)cursor = vars->unk_26C;
        cursor += 4;
        msg->msg = (s32)cursor - (s32)msg;
    }
}
/* localdecomp:end func_L40_003EDB38 */
