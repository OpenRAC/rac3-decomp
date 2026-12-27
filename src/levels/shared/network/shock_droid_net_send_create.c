#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"

/* localdecomp:start func_L40_003F4510 */

extern s32 net_time[];
extern u8 *moby_array;
extern void fill_words(void *, s32, s32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, struct MsgRecord *);
extern s32 net_next_object_id(s32);
extern s32 net_class_register(s32 id, s32 a1, s32 a2, s32 a3);
extern void shock_droid_net_update();
extern void shock_droid_net_think();
extern u8 *shock_droid_net_create();

/*
 * Asks every console to create a Shock Droid (class 0x1A1B) for the spawner moby: queues a create
 * message (UID from net_next_object_id(2), 500 ticks ahead) with the moby index and a 3-word
 * position, registers the class's callbacks (net_class_register), and keeps pVar +0x2AC through a
 * clear of +0x1F0.. (0x10C bytes).
 * @param moby the spawner
 * @param position where the droid appears
 * @return the UID, or -1 without a message buffer.
 */
s32 shock_droid_net_send_create(struct Moby *moby, ShockDroidSpawnPosition *position) {
    struct ShockDroidNetVars *vars = moby->pvar;
    s32 saved_team;
    struct MsgRecord *msg;
    u8 *cursor;
    s32 uid;

    moby->state = 0;
    vars->unk_2A4 = 0;
    saved_team = vars->saved_team;
    fill_words(&vars->unk_1F0, 0, 0x10C);
    msg = net_msg_alloc();
    if (msg == 0) {
        return -1;
    }
    uid = net_next_object_id(2);
    cursor = (u8 *)msg + net_msg_header(0, uid, net_time[0] + 500, 0x1A1B, msg);
    *(s32 *)cursor = ((u8 *)moby - moby_array) >> 8;
    cursor += 4;
    *(ShockDroidSpawnPosition *)cursor = *position;
    cursor += 12;
    msg->msg = cursor - (u8 *)msg;
    vars->unk_2A0 = 2;
    net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
    vars->saved_team = saved_team;
    return uid;
}
/* localdecomp:end func_L40_003F4510 */
