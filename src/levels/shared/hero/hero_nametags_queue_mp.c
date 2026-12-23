#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00634F38 */
extern u8 mp_player_nametags_draw[];
extern void draw_callback_add(void *a0, s32 a1);
/* Queues `mp_player_nametags_draw` as a draw callback on the hero's body moby, once, when the byte at
   +0x1A14 is set. */
void hero_nametags_queue_mp(u8 *ratchet) {
    if (ratchet[6676] && *(s16 *)(ratchet + 6626) == 0) {
        *(s16 *)(ratchet + 6626) = 1;
        draw_callback_add(mp_player_nametags_draw, *(s32 *)(ratchet + 9508));
    }
}
/* localdecomp:end func_L39_00634F38 */
