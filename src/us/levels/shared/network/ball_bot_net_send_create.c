#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003EBBE0 (src/levels/shared/L40_003EBB98.c) */
/* localdecomp:start func_L40_003EB788 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003EBBE0;
typedef struct {
    f32 x, y, z, w;
    s32 a1;
    s32 a3;
    s32 index;
} BallBotCreateMsg;
extern u8 *moby_array_base_us[] __attribute__((section(".sdata")));
extern s32 net_time_us[];
extern s32 guber_unit_uid_of_moby(s32 id);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_00197588(s32 n);

/* Looks up index in a table via `guber_unit_uid_of_moby` and returns that when found; otherwise builds a
 * network message with the position, a1, a3 and index, appends it to the outgoing buffer, and
 * returns the new message id (-2 when no buffer is free). */
s32 ball_bot_net_send_create_us(V_003EBBE0 *pos, s32 a1, s32 index, s32 a3) {
    V_003EBBE0 p = *pos;
    s32 r;
    u8 *msg;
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
    uid = func_00197588(2);
    n = net_msg_header_us(0, uid, net_time_us[0] + 500, 0x109A, msg);
    q = (BallBotCreateMsg *)(msg + n);
    q->x = p.x;
    q->y = p.y;
    q->z = p.z;
    q->w = p.w;
    q->a1 = a1;
    q->a3 = a3;
    q->index = index;
    *(s32 *)msg = n + 0x1C;
    return uid;
}
/* localdecomp:end func_L40_003EB788 */
