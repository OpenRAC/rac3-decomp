#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

/* localdecomp:start func_L40_003EB788 */
typedef struct {
    f32 x, y, z, w;
    s32 a1;
    s32 a3;
    s32 index;
} BallBotCreateMsg;
extern u8 *moby_array_base_us[] __attribute__((section(".sdata")));
extern s32 net_time_us[];
extern s32 guber_unit_uid_of_moby(s32 id);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);
extern s32 net_next_object_id_us(s32 n);

/* Looks up index in a table via `guber_unit_uid_of_moby` and returns that when found; otherwise builds a
 * network message with the position, a1, a3 and index, appends it to the outgoing buffer, and
 * returns the new message id (-2 when no buffer is free). */
s32 ball_bot_net_send_create_us(vu0_v4 *pos, s32 a1, s32 index, s32 a3) {
    vu0_v4 p = *pos;
    s32 r;
    struct MsgRecord *msg;
    s32 uid;
    s32 n;
    BallBotCreateMsg *q;

    r = guber_unit_uid_of_moby((s32)(moby_array_base_us[0] + (index << 8)));
    if (r != -1) {
        return r;
    }
    msg = net_msg_alloc();
    if (msg == 0) {
        return -2;
    }
    uid = net_next_object_id_us(2);
    n = net_msg_header_us(0, uid, net_time_us[0] + 500, 0x109A, msg);
    q = (BallBotCreateMsg *)((u8 *)msg + n);
    q->x = p.x;
    q->y = p.y;
    q->z = p.z;
    q->w = p.w;
    q->a1 = a1;
    q->a3 = a3;
    q->index = index;
    msg->msg = n + 0x1C;
    return uid;
}
/* localdecomp:end func_L40_003EB788 */
