#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006A9F10 */
typedef struct S_006AC860_This {
    u8 pad[0x110];
    struct MpWidget *first_item;
    struct MpWidget *unk_114;
    struct MpWidget *unk_118;
    u8 pad11C[0x18C];
    s32 mode;
    s32 unk_2AC;
    s32 no_vehicles;
    s32 teams;
    s32 player_names;
    s32 style;
    s32 node_rule;
    s32 option;
    s32 option2;
    s32 names;
    u8 weapons[8];
    s32 time_limit;
    s32 kill_limit;
    s32 capture_limit;
    u8 nodes;
} S_006AC860_This;
extern struct MpNetworkState mp_network_state_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
typedef struct S_006AC860_Net {
    s32 w[4];
} S_006AC860_Net;
extern struct MpMatchOptions mp_match_option_bytes_us __attribute__((section(".sdata")));
extern S_006AC860_Net mp_match_rules_us __attribute__((section(".sdata")));
extern u8 D_001D5F38_sda_006A9F10;
extern void *mp_game_settings_create(void *);
extern void mp_game_settings_set(s32 *, s32, s32);
extern void mp_game_settings_dispose(void *, s32);
extern s32 net_connect_target_us(s32);
extern s32 net_join_session_us(void);

/* Copy the options and weapon mask into local match state, initialize offline play and return 1.
   */
s32 mp_local_create_apply_us(S_006AC860_This *this) {
    s32 buf[120];
    s32 n;
    s32 i;
    u8 mask;
    s32 on = 1;
    struct MpNetworkState *g;

    n = this->first_item->vtable->get_cursor(this->first_item) + 1;
    mp_game_settings_create(buf);
    mp_game_settings_set(buf, 1, 4);
    mp_game_settings_set(buf, 16, n);
    mp_game_settings_set(buf, 15, this->time_limit / 5);
    mp_game_settings_set(buf, 17, this->mode);
    mp_game_settings_set(buf, 20, this->teams);
    mp_game_settings_set(buf, 21, this->kill_limit / 5);
    mp_game_settings_set(buf, 22, this->player_names);
    mp_game_settings_set(buf, 24, this->style);
    mp_game_settings_set(buf, 23, this->capture_limit);
    mp_game_settings_set(buf, 25, this->node_rule);
    mp_game_settings_set(buf, 26, this->names);
    mp_game_settings_set(buf, 27, this->option2);
    mp_game_settings_set(buf, 28, this->option);
    mp_game_settings_set(buf, 19, this->no_vehicles);
    mp_game_settings_set(buf, 4, this->weapons[0] ? 0 : on);
    mp_game_settings_set(buf, 5, this->weapons[1] ? 0 : on);
    mp_game_settings_set(buf, 6, this->weapons[2] ? 0 : on);
    mp_game_settings_set(buf, 7, this->weapons[3] ? 0 : on);
    mp_game_settings_set(buf, 8, this->weapons[4] ? 0 : on);
    mp_game_settings_set(buf, 9, this->weapons[5] ? 0 : on);
    mp_game_settings_set(buf, 10, this->weapons[6] ? 0 : on);
    mp_game_settings_set(buf, 11, this->weapons[7] ? 0 : on);
    if (n >= 7) {
        mp_match_option_bytes_us.base_structures = 0;
    }
    mp_match_option_bytes_us.nodes = this->nodes;
    if (this->no_vehicles == 0) {
        mp_match_option_bytes_us.vehicles[0] = on;
        mp_match_option_bytes_us.vehicles[1] = on;
        mp_match_option_bytes_us.vehicles[2] = on;
        mp_match_option_bytes_us.vehicles[3] = on;
    } else {
        D_001D5F38_sda_006A9F10 = 0;
        mp_match_option_bytes_us.vehicles[1] = 0;
        mp_match_option_bytes_us.vehicles[2] = 0;
        mp_match_option_bytes_us.vehicles[3] = 0;
    }
    mp_match_option_bytes_us.variant = 0;
    if (this->style == 1) {
        mp_match_option_bytes_us.variant = 1;
    }
    mp_match_option_bytes_us.frag_limit = this->kill_limit;
    mp_match_option_bytes_us.capture_limit = this->capture_limit;
    if (this->mode == 2) {
        mp_match_option_bytes_us.base_defenses = 0;
    } else {
        mp_match_option_bytes_us.base_defenses = this->node_rule;
    }
    mp_match_option_bytes_us.charge_boots = this->names;
    mp_match_option_bytes_us.unlimited_ammo = this->option;
    mp_match_option_bytes_us.spawn_with_weapons = this->option2;
    mp_match_option_bytes_us.team_play = this->teams;
    mp_match_rules_us.w[0] = this->mode;
    mp_match_rules_us.w[1] = 0;
    mp_match_rules_us.w[3] = 0;
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (this->weapons[i]) {
            mask |= 1 << i;
        }
    }
    mp_match_option_bytes_us.weapon_mask = mask;
    *mp_local_player_count_us = 4;
    g = &mp_network_state_us;
    g->level = this->first_item->vtable->get_cursor(this->first_item) + 40;
    mp_match_rules_us.w[2] = this->unk_118->vtable->get_value(this->unk_118);
    mp_match_rules_us.w[3] = this->player_names == 1;
    g->offline = 1;
    g->game_type = 1;
    g->clients[0] = 0;
    g->slot_by_client[0] = 0;
    g->client_count = 1;
    net_connect_target_us(0);
    net_join_session_us();
    mp_game_settings_dispose(buf, 2);
    return 1;
}
/* localdecomp:end func_L39_006A9F10 */
