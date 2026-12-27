#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"

/* localdecomp:start func_L40_003F4050 */

extern s32 net_time_us[];
extern u8 *moby_array_base_us;
extern void fill_words_us(void *, s32, s32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, struct MsgRecord *);
extern s32 net_next_object_id_us(s32);
extern s32 net_class_register(s32 id, s32 a1, s32 a2, s32 a3);
extern void shock_droid_net_update_us();
extern void shock_droid_net_think_us();
extern void shock_droid_net_create();

/* Resets a moby's multiplayer state, clears its vars, builds a network message (0x1A1B) with the
 * moby's index and the 12 bytes from a1, registers its handlers and returns the new id (or -1 if no
 * message buffer). */
s32 shock_droid_net_send_create_us(struct Moby *m, ShockDroidSpawnPosition *a1) {
    struct ShockDroidNetVars *v = m->pvar;
    s32 saved;
    struct MsgRecord *msg;
    u8 *p;
    s32 uid;

    m->state = 0;
    v->unk_2A4 = 0;
    saved = v->saved_team;
    fill_words_us(&v->unk_1F0, 0, 0x10C);
    msg = net_msg_alloc();
    if (msg == 0) {
        return -1;
    }
    uid = net_next_object_id_us(2);
    p = (u8 *)msg + net_msg_header_us(0, uid, net_time_us[0] + 500, 0x1A1B, msg);
    *(s32 *)p = ((u8 *)m - moby_array_base_us) >> 8;
    p += 4;
    *(ShockDroidSpawnPosition *)p = *a1;
    p += 12;
    msg->msg = p - (u8 *)msg;
    v->unk_2A0 = 2;
    net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
    v->saved_team = saved;
    return uid;
}
/* localdecomp:end func_L40_003F4050 */
