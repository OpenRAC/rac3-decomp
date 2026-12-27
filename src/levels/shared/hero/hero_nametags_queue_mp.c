#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00634F38 */
extern u8 mp_player_nametags_draw[];
extern void draw_callback_add(void *a0, s32 a1);
/*
 * Queues `mp_player_nametags_draw` as a draw callback on the hero's body moby, once, when the byte
 * is set.
 */
void hero_nametags_queue_mp(struct MpHero *ratchet) {
    if (ratchet->is_local && ratchet->unk_19E2 == 0) {
        ratchet->unk_19E2 = 1;
        draw_callback_add(mp_player_nametags_draw, (s32)ratchet->body_moby);
    }
}
/* localdecomp:end func_L39_00634F38 */
