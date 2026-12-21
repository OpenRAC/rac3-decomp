#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_reset_player_slots(void);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 client;
    void *data;
    u8 pad08[0x1a0 - 8];
    s16 local;
    s16 active;
    s16 pendingRemoval;
    s16 attached;
    u8 pad1a8[0xc70 - 0x1a8];
} NetworkPlayer;

extern NetworkPlayer net_players[8];
extern s32 net_pending_removals;
extern s32 net_is_keeping_client(void);
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern MpNetworkState mp_network_state;
extern MpGameSettings net_local_game_settings;
extern MpGameSettings *net_game_settings;

/* localdecomp:start net_reset_room_data */
/* net_reset_room_data: Clear the local settings copy, player data pointers, report timers and
 * stall count. Keep the active settings pointer and offline flag during a client transition. */
void net_reset_room_data(void) {
    s32 slot;

    if (!net_is_keeping_client()) {
        net_game_settings = 0;
        mp_network_state.offline = 0;
    }
    func_0011D534(&net_local_game_settings, 0, sizeof(net_local_game_settings));
    for (slot = 7; slot >= 0; slot--) {
        net_players[slot].data = 0;
    }
    net_pending_removals = 0;
    mp_network_state.field488 = 0;
    mp_network_state.field480 = 0;
    mp_network_state.fieldbd = 0;
    mp_network_state.field63c = 0;
}
/* localdecomp:end net_reset_room_data */

extern s32 net_kept_client(void);
extern s32 mp_current_level;
extern s32 net_saved_level[];

/* localdecomp:start net_reset_player_slots */
/* net_reset_player_slots: Clear every player record except the client marked for preservation.
 * Save the current level unless it is menu level 39. */
void net_reset_player_slots(void) {
    s32 slot;

    net_pending_removals = 0;
    for (slot = 0; slot < 8; slot++) {
        NetworkPlayer *player = &net_players[slot];

        if (!net_is_keeping_client() || player->client != net_kept_client()) {
            func_0011D534(player, 0, sizeof(*player));
            player->client = -1;
            player->local = 0;
            player->active = 0;
            player->attached = 0;
            player->data = 0;
        }
    }
    if (mp_current_level != 39) {
        net_saved_level[0] = mp_current_level;
    }
}
/* localdecomp:end net_reset_player_slots */
