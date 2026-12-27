#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L40_003F11C8 */
extern s32 *local_player_count_ptr;
extern s32 net_time[];
extern struct MpHero *hero_local_get(s32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, void *);

/*
 * When this console holds the player a squad leader follows, and that player is in state 2, sends
 * the type-1 update with argument 6, which makes every console release the squad (see
 * squad_bot_handle_messages). Only leaders (0x539) with a followed player (+0x304 above 0) send
 * it.
 * @param self the leader moby.
 * @param a1 the leader's guber UID.
 */
void squad_leader_send_release(struct Moby *moby, s32 uid) {
    struct SquadVars *pvar = moby->pvar;
    struct MpHero *ratchet = 0;
    struct MsgRecord *msg;
    s32 i;

    if (pvar->unk_264 != 0x539) {
        return;
    }
    if (pvar->unk_304 <= 0) {
        return;
    }
    for (i = 0; i < *local_player_count_ptr; i++) {
        ratchet = hero_local_get(i);
        if (ratchet->collector_uid == pvar->unk_304) {
            break;
        }
    }
    if (i == *local_player_count_ptr) {
        return;
    }
    if (ratchet->pickup_instant != 2) {
        return;
    }
    msg = net_msg_alloc();
    if (msg != 0) {
        msg->msg = net_msg_header(1, uid, net_time[0], 6, msg);
    }
}
/* localdecomp:end func_L40_003F11C8 */
