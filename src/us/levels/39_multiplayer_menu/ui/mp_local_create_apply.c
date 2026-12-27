#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006A9F10 */
typedef struct S_006AC860_Vtbl {
    u8 pad[0x8C];
    s32 (*unk_8C)(void *);
    u8 pad90[0x1C];
    s32 (*unk_AC)(void *);
} S_006AC860_Vtbl;
typedef struct S_006AC860_Obj {
    u8 pad[0x60];
    S_006AC860_Vtbl *vtbl;
} S_006AC860_Obj;
typedef struct S_006AC860_This {
    u8 pad[0x110];
    S_006AC860_Obj *unk_110;
    S_006AC860_Obj *unk_114;
    S_006AC860_Obj *unk_118;
    u8 pad11C[0x18C];
    s32 unk_2A8;
    s32 unk_2AC;
    s32 unk_2B0;
    s32 teams;
    s32 unk_2B8;
    s32 unk_2BC;
    s32 node_rule;
    s32 option;
    s32 option2;
    s32 names;
    u8 unk_2D0[8];
    s32 unk_2D8;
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

    n = this->unk_110->vtbl->unk_8C(this->unk_110) + 1;
    mp_game_settings_create(buf);
    mp_game_settings_set(buf, 1, 4);
    mp_game_settings_set(buf, 16, n);
    mp_game_settings_set(buf, 15, this->unk_2D8 / 5);
    mp_game_settings_set(buf, 17, this->unk_2A8);
    mp_game_settings_set(buf, 20, this->teams);
    mp_game_settings_set(buf, 21, this->kill_limit / 5);
    mp_game_settings_set(buf, 22, this->unk_2B8);
    mp_game_settings_set(buf, 24, this->unk_2BC);
    mp_game_settings_set(buf, 23, this->capture_limit);
    mp_game_settings_set(buf, 25, this->node_rule);
    mp_game_settings_set(buf, 26, this->names);
    mp_game_settings_set(buf, 27, this->option2);
    mp_game_settings_set(buf, 28, this->option);
    mp_game_settings_set(buf, 19, this->unk_2B0);
    mp_game_settings_set(buf, 4, this->unk_2D0[0] ? 0 : on);
    mp_game_settings_set(buf, 5, this->unk_2D0[1] ? 0 : on);
    mp_game_settings_set(buf, 6, this->unk_2D0[2] ? 0 : on);
    mp_game_settings_set(buf, 7, this->unk_2D0[3] ? 0 : on);
    mp_game_settings_set(buf, 8, this->unk_2D0[4] ? 0 : on);
    mp_game_settings_set(buf, 9, this->unk_2D0[5] ? 0 : on);
    mp_game_settings_set(buf, 10, this->unk_2D0[6] ? 0 : on);
    mp_game_settings_set(buf, 11, this->unk_2D0[7] ? 0 : on);
    if (n >= 7) {
        mp_match_option_bytes_us.base_structures = 0;
    }
    mp_match_option_bytes_us.nodes = this->nodes;
    if (this->unk_2B0 == 0) {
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
    if (this->unk_2BC == 1) {
        mp_match_option_bytes_us.variant = 1;
    }
    mp_match_option_bytes_us.frag_limit = this->kill_limit;
    mp_match_option_bytes_us.capture_limit = this->capture_limit;
    if (this->unk_2A8 == 2) {
        mp_match_option_bytes_us.base_defenses = 0;
    } else {
        mp_match_option_bytes_us.base_defenses = this->node_rule;
    }
    mp_match_option_bytes_us.charge_boots = this->names;
    mp_match_option_bytes_us.unlimited_ammo = this->option;
    mp_match_option_bytes_us.spawn_with_weapons = this->option2;
    mp_match_option_bytes_us.team_play = this->teams;
    mp_match_rules_us.w[0] = this->unk_2A8;
    mp_match_rules_us.w[1] = 0;
    mp_match_rules_us.w[3] = 0;
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (this->unk_2D0[i]) {
            mask |= 1 << i;
        }
    }
    mp_match_option_bytes_us.weapon_mask = mask;
    *mp_local_player_count_us = 4;
    g = &mp_network_state_us;
    g->level = this->unk_110->vtbl->unk_8C(this->unk_110) + 40;
    mp_match_rules_us.w[2] = this->unk_118->vtbl->unk_AC(this->unk_118);
    mp_match_rules_us.w[3] = this->unk_2B8 == 1;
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
