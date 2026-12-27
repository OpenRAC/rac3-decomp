#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_screen_check_state.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00694418 */
extern struct MpLobbyContext *mp_lobby_context_00694418;
extern struct MpMenuManager *mp_menu_manager;
extern struct MpMenuManager *mp_menu_manager_sda;
extern char mp_clan_screen_blank_text[];
extern void *text_get(s32);
extern s32 mp_menu_message_box(struct MpMenuManager *, void *, char *, s32, s32, f32);
/* Sends the player elsewhere when a clan screen does not apply: if the leader flag (+0x34,
   probably) is set it asks for screen 9 (clan lobby) and returns 1; if the player has no clan
   (id below 0) it shows message 0x1732, asks for screen 25 (the Online Play hub) and returns 1;
   otherwise returns 0. */
s32 mp_clan_screen_check_state(void)
{
    struct MpLobbyContextClan *clan = mp_lobby_context_00694418->clan;
    if (clan->is_leader != 0) {
        mp_menu_manager_sda->replace_id = 9;
        return 1;
    }
    if (clan->clan_id < 0) {
        struct MpMenuManager *manager = mp_menu_manager;
        mp_menu_message_box(manager, text_get(0x1732), mp_clan_screen_blank_text, 4, 0, 0.6f);
        mp_menu_manager->replace_id = 0x19;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00694418 */

/* localdecomp:start func_L39_006944B0 */
typedef struct MpClanMemberPanelWidget MpClanMemberPanelWidget;
typedef struct {
    u8 pad0[0x8C];
    s32 (*get)(MpClanMemberPanelWidget *);
    u8 pad1[0xB4 - 0x90];
    void (*clear)(MpClanMemberPanelWidget *);
    void (*text)(MpClanMemberPanelWidget *, char *);
} MpClanMemberPanelWidgetVtbl;
struct MpClanMemberPanelWidget {
    u8 pad[0x60];
    MpClanMemberPanelWidgetVtbl *vt;
};
typedef struct {
    u8 pad0[0x114];
    MpClanMemberPanelWidget *unk_114;
    u8 pad1[4];
    MpClanMemberPanelWidget *f11c;
    MpClanMemberPanelWidget *unk_120;
    u8 pad2[0x290 - 0x124];
    s32 focus;
    u8 pad3[0x2C8 - 0x294];
    s32 f2c8[(0x3D0 - 0x2C8) / 4];
    s32 shown_member_id;
    s32 member_id;
} MpClanMemberPanelScreen;
typedef struct {
    u8 pad[0x40];
    s32 member_status;
    s32 world_id;
} MpClanMemberPresence;
typedef struct {
    u8 pad[0x1C];
    s32 f1c;
} MpClanMemberRank;
typedef struct {
    u8 pad[0x1E0];
} MpClanMemberGameSettings;
extern struct MpLobbyContext *mp_lobby_context;
extern char mp_clan_member_rank_format[];
extern MpClanMemberPresence *mp_player_lookup_find_by_id(void *, s32);
extern MpClanMemberPresence *mp_player_lookup_account_info(void *, s32);
extern MpClanMemberRank *mp_ladder_get_position(void *, s32, s32, s32);
extern void *mp_game_get_info(void *, s32);
extern void *mp_game_settings_create(MpClanMemberGameSettings *);
extern void mp_game_settings_unpack(MpClanMemberGameSettings *, void *);
extern s32 mp_game_settings_get(MpClanMemberGameSettings *, s32);
extern void mp_game_settings_dispose(MpClanMemberGameSettings *, s32);
extern int mp_sprintf(char *, char *, ...);

/*
 * Shows the details of the selected clan member: rank and the game that the member is in. Updates
 * the details panel of the highlighted clan member on the CLAN MEMBERS and CLAN STATS screen
 * (screen 6): looks the member up in the lobby tables (`mp_player_lookup_find_by_id`,
 * `mp_player_lookup_account_info`, `mp_ladder_get_position`, `mp_game_get_info`) and writes the
 * member's name, rank and level (`mp_game_settings_create` to `mp_game_settings_dispose` read the
 * level).
 */
void mp_clan_screen_update_member_details(MpClanMemberPanelScreen *menu)
{
    struct MpLobbyContext *lobby = mp_lobby_context;
    void *players = lobby->accounts;
    MpClanMemberPresence *location;
    MpClanMemberPresence *account;
    s32 member_status;
    s32 world_id;
    s32 game_setting;
    char rank_text[16];
    MpClanMemberGameSettings settings;

    if (menu->focus == 1 && menu->unk_114->vt->get(menu->unk_114) >= 0) {
        menu->member_id = menu->f2c8[menu->unk_114->vt->get(menu->unk_114)];
    }
    if (lobby->clan->unk_3BC) {
        return;
    }
    if (menu->member_id < 0) {
        menu->f11c->vt->clear(menu->f11c);
        menu->unk_120->vt->clear(menu->unk_120);
        return;
    }
    if (menu->member_id == menu->shown_member_id) {
        return;
    }
    member_status = 0;
    location = mp_player_lookup_find_by_id(players, menu->member_id);
    world_id = -1;
    account = mp_player_lookup_account_info(players, menu->member_id);
    menu->shown_member_id = menu->member_id;
    if (location) {
        world_id = location->world_id;
        if (location->member_status == 0) {
            member_status = 3;
        } else {
            member_status = location->member_status == 1 ? 2 : 0;
        }
    } else if (account) {
        member_status = account->member_status;
    }
    if (account) {
        MpClanMemberRank *rank = mp_ladder_get_position(lobby->ladder, menu->member_id, 1, 0);
        if (rank) {
            mp_sprintf(rank_text, mp_clan_member_rank_format, rank->f1c);
            menu->unk_120->vt->text(menu->unk_120, rank_text);
        } else {
            menu->unk_120->vt->clear(menu->unk_120);
        }
    }
    if (*(s32 *)mp_lobby_context->account == menu->member_id) {
        menu->f11c->vt->text(menu->f11c, text_get(0xFAE));
    } else if (member_status == 0) {
        menu->f11c->vt->text(menu->f11c, text_get(0xFAD));
    } else if (member_status == 1) {
        menu->f11c->vt->text(menu->f11c, text_get(0xF76));
    } else if (member_status == 2) {
        menu->f11c->vt->text(menu->f11c, text_get(0xFAF));
    } else if (member_status == 3) {
        s32 ok = 1;
        if (world_id >= 0) {
            void *game_info = mp_game_get_info(lobby->games, world_id);
            if (game_info) {
                mp_game_settings_create(&settings);
                mp_game_settings_unpack(&settings, game_info);
                game_setting = mp_game_settings_get(&settings, 3);
                ok = ok && game_setting <= 7;
                mp_game_settings_dispose(&settings, 2);
            }
        }
        if (ok) {
            menu->f11c->vt->text(menu->f11c, text_get(0xFB0));
        } else {
            menu->f11c->vt->text(menu->f11c, text_get(0xFB1));
        }
    }
}
/* localdecomp:end func_L39_006944B0 */
