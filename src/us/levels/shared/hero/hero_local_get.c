#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern s32 *mp_local_player_count_us;

/* localdecomp:start func_L39_00619880 */
extern u8 mp_player_settings_us[];
extern struct MpNetworkState mp_network_state_us[];
void mp_class_interfaces_copy(void);
void guber_set_client_indices(s32, s32);
void hero_spawn_local_mp_us(s32);
void shot_event_pool_init(void);
void mp_moby_lists_gather(void);
s32 hud_callback_pair_set(void *, void *, s32);
void mp_tuning_apply_us(void);
void func_L39_00672470_00619880(void);
s32 rocket_status_receive_mp(s32, s32, s32, u8 *);
extern s32 (*net_msg_slot_rocket_status_us)(s32, s32, s32, u8 *);
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_L39_00240770, 16");

/* Sets up a game session: calls several init routines, runs `hero_spawn_local_mp_us` for each entry of a
 * counted table, clears eight bytes of a global, registers `mp_quick_select_draw` with
 * `hud_callback_pair_set`, and installs `rocket_status_receive_mp` as a callback. */
void mp_round_init_us(void) {
    s32 i;
    s32 j;
    mp_class_interfaces_copy();
    guber_set_client_indices(mp_network_state_us->client, mp_network_state_us->host_client);
    for (i = 0; i < *mp_local_player_count_us; i++) {
        hero_spawn_local_mp_us(i);
    }
    for (j = 7; j >= 0; j--) {
        mp_player_settings_us[0xA4 + j] = 0;
    }
    shot_event_pool_init();
    mp_moby_lists_gather();
    hud_callback_pair_set(0, func_L39_00672470_00619880, 0);
    mp_network_state_us->changed = 0;
    mp_tuning_apply_us();
    net_msg_slot_rocket_status_us = rocket_status_receive_mp;
}
/* localdecomp:end func_L39_00619880 */
