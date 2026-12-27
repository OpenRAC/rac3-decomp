#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_006468F0 */
/*
 * Shows the hand item moby only when its animation has settled on a sequence of 3 or more and the
 * hero has no moby; otherwise hides it.
 */
void hero_hand_item_show_settled_mp(struct MpHero *ratchet, struct Moby *item) {
    if (item->prev_seq == item->cur_seq && item->prev_seq >= 3 && ratchet->unk_251C == 0) {
        item->in_view = 1;
        item->mode_flags &= 0xFFFE;
    } else {
        item->in_view = 0;
        item->mode_flags |= 1;
    }
}
/* localdecomp:end func_L39_006468F0 */

/* localdecomp:start func_L39_00646940 */
/*
 * Stores shot_id in the first free (-1) of the hero's two 16-bit entries, or over the second when
 * both are taken.
 */
void hero_lost_mine_id_add_mp(struct MpHero *ratchet, s32 shot_id) {
    s32 i;
    s16 *shot_ids = (s16 *)&ratchet->unk_1DAE[2];
    for (i = 0; i < 2; i++) {
        if (shot_ids[i] == -1) {
            shot_ids[i] = shot_id;
            return;
        }
    }
    ratchet->shot_id = shot_id;
}
/* localdecomp:end func_L39_00646940 */
