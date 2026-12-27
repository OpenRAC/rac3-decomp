#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L40_003F0D20 */
extern s32 *D_L40_002412A0;
extern s32 net_time_us[];
extern struct MpHero *hero_local_get_us(s32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, void *);

/* Looks up the record whose id matches the moby's value at vars 0x304 (when vars 0x264 is 0x539)
 * and, if that record's byte at 0x1A11 is 2, creates a handler with `net_msg_header_us` stored at the
 * slot from `net_msg_alloc`. */
void squad_leader_send_release_us(struct Moby *self, s32 a1) {
    struct SquadVars *v = self->pvar;
    struct MpHero *p = 0;
    struct MsgRecord *n;
    s32 i;

    if (v->unk_264 != 0x539) {
        return;
    }
    if (v->unk_304 <= 0) {
        return;
    }
    for (i = 0; i < *D_L40_002412A0; i++) {
        p = hero_local_get_us(i);
        if (p->collector_uid == v->unk_304) {
            break;
        }
    }
    if (i == *D_L40_002412A0) {
        return;
    }
    if (p->pickup_instant != 2) {
        return;
    }
    n = net_msg_alloc();
    if (n != 0) {
        n->msg = net_msg_header_us(1, a1, net_time_us[0], 6, n);
    }
}
/* localdecomp:end func_L40_003F0D20 */
