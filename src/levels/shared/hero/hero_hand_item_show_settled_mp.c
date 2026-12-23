#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006468F0 */
/* Shows the hand item moby only when its animation has settled on a sequence of 3 or more and
   the hero has no moby at +0x251C; otherwise hides it. */
void hero_hand_item_show_settled_mp(u8 *ratchet, u8 *item) {
    if (item[66] == item[67] && item[66] >= 3 && *(s32 *)(ratchet + 9500) == 0) {
        item[49] = 1;
        *(u16 *)(item + 52) &= 0xFFFE;
    } else {
        item[49] = 0;
        *(u16 *)(item + 52) |= 1;
    }
}
/* localdecomp:end func_L39_006468F0 */

/* localdecomp:start func_L39_00646940 */
/* Stores shot_id in the first free (-1) of the hero's two 16-bit entries at +0x1DB0, or over the
   second when both are taken. */
void hero_lost_mine_id_add_mp(u8 *ratchet, s32 shot_id) {
    s32 i;
    s16 *shot_ids = (s16 *)(ratchet + 7600);
    for (i = 0; i < 2; i++) {
        if (shot_ids[i] == -1) {
            shot_ids[i] = shot_id;
            return;
        }
    }
    *(s16 *)(ratchet + 7602) = shot_id;
}
/* localdecomp:end func_L39_00646940 */
