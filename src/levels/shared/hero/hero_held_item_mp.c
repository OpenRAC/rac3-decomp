#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"

/* localdecomp:start func_L39_006212E8 */
s32 hero_held_item_mp(struct MpHero *ratchet) {
    if ((ratchet->unk_474) == 2) {
        return (ratchet->item_in_hand);
    }
    return -1;
}
/* localdecomp:end func_L39_006212E8 */

/* localdecomp:start func_L39_00621308 */

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2348 - 0xB0];
    s32 next;
    s32 trail_count;
} MpHeroTrailView;

/* Records the hero's position in its 32-entry position trail (next index, count). */
void hero_trail_push_mp(MpHeroTrailView *ratchet) {
    ((vu0_q *)ratchet)[ratchet->next + 476] = ratchet->position;
    ratchet->next = (ratchet->next + 1) % 32;
    ratchet->trail_count++;
    if (ratchet->trail_count > 32) {
        ratchet->trail_count = 32;
    }
}
/* localdecomp:end func_L39_00621308 */

/* localdecomp:start func_L39_00621370 */

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x1DC0 - 0xB0];
    vu0_q unk_1DC0;
    u8 pad1DD0[0x2348 - 0x1DD0];
    s32 pos_history_next;
    s32 unk_234C;
} func_0061EBD0_t;

/* Restarts the hero's position trail with just the current position. */
void hero_trail_reset_mp(func_0061EBD0_t *ratchet) {
    ratchet->pos_history_next = 1;
    ratchet->unk_1DC0 = ratchet->position;
    ratchet->unk_234C = 1;
}
/* localdecomp:end func_L39_00621370 */
