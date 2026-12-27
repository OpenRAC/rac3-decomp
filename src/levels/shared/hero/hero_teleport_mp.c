#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0061CFC8 */
extern u8 hero_value_decode_table[];
extern struct MpNetworkState mp_network_state[];
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void net_smooth_reset(s32, void *, s32);

/* Places a multiplayer hero at a position and rotation while keeping its current state, then
   restarts its position smoothing at the new position with the current network time. */
void hero_teleport_mp(struct MpHero *ratchet, void *position, void *rotation, s32 clear_pad, s32 camera_reset) {
    u32 raw[2];
    u8 *slot;
    u8 *dst;
    u8 *new_position;
    s32 state;
    s32 i;
    slot = &ratchet->state;
    if (*slot == 0) {
        state = 0;
    } else {
        s32 index = *slot;
        s32 column = index + 1;
        s32 phase = ((s32)slot - index) & 7;
        dst = (u8 *)raw;
        for (i = 0; i < 40; i += 5) {
            *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
        }
        raw[0] ^= (u32)slot;
        raw[1] ^= raw[0];
        state = raw[1];
    }
    new_position = &ratchet->position;
    hero_place_mp(ratchet, position, rotation, state, camera_reset, clear_pad, 0);
    net_smooth_reset((s32)ratchet->net_data + 0x10, new_position, mp_network_state->time);
}
/* localdecomp:end func_L39_0061CFC8 */
