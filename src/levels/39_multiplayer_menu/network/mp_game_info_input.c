#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_game_info_input.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_006A3AB0 */
typedef struct GameInfoWidget GameInfoWidget;
typedef struct GameInfoWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(GameInfoWidget *, s32, s32);
    void (*setText)(GameInfoWidget *, void *);
    u8 pad28[0x18];
    void (*setFont)(GameInfoWidget *, s32);
    u8 pad44[0x34];
    s32 (*choiceCount)(GameInfoWidget *);
    u8 pad7C[4];
    void (*listAction)(GameInfoWidget *, s32);
    void (*setListMode)(GameInfoWidget *, s32);
    void (*setSelection)(GameInfoWidget *, s32);
    s32 (*getSelection)(GameInfoWidget *);
    u8 pad90[0xC];
    s32 (*getRowPosition)(GameInfoWidget *, f32 *, f32 *);
    void (*getRowSize)(GameInfoWidget *, f32 *, f32 *);
    u8 padA4[4];
    void (*setNumber)(GameInfoWidget *, s32);
    s32 (*getNumber)(GameInfoWidget *);
} GameInfoWidgetMethods;
struct GameInfoWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ GameInfoWidgetMethods *methods;
};
typedef struct GameInfoValidData {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 valid;
} GameInfoValidData;
typedef struct GameInfoScreen {
    u8 pad0[0x110];
    GameInfoWidget *items[21];
    GameInfoWidget *roster;
    GameInfoWidget *localPlayers;
    GameInfoWidget *item23;
    u8 pad170[0x290 - 0x170];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 worldId;
    s32 needsPassword;
    s32 channelId;
    s32 joinOption;
    GameInfoValidData *listing;
    s32 playerCount;
    s32 capacity;
    u8 pad2C4[0xC];
    s32 accounts[8];
    u8 pad2F0[0x24];
    s32 lastAction;
    u8 weapons[8];
    s32 mode;
    s32 minutes;
    s32 killLimit;
    s32 captures;
    u8 vehicles;
    u8 pad331[3];
    s32 style;
    s32 teams;
    u8 chargeBoots;
    u8 spawnWithWeapons;
    u8 baseDefenses;
    u8 unlimitedAmmo;
} GameInfoScreen;
typedef struct GameInfoIdRef {
    /* 0x00 */ s32 id;
} GameInfoIdRef;

extern void *text_get(s32);
extern void *mp_game_settings_create(void *);
extern s32 mp_game_settings_get(GameInfoSCtx *, s32);
extern void mp_game_settings_dispose(GameInfoSCtx *, s32);
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager_sda;
__asm__(".extern D_L39_00247914, 16");
extern struct MpMenuManager *mp_menu_manager;
extern u8 mp_network_state[];
extern u8 mp_game_info_empty_text[];
extern u8 mp_game_info_message_empty_line[];
extern void mp_game_info_refresh(GameInfoScreen *, s32);
extern s32 mp_menu_input(void *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_menu_select_item(void *, s32, s32);
extern void sound_update_mp(void);
extern s32 mp_channel_join(GameInfoIdRef *, s32, s32);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_menu_text_input(void *, void *, u8 *, s32, s32, s32, s32);
extern s32 mp_game_join(void *, s32, u8 *, s32, s32, s32);
extern s32 mp_menu_message_box(void *, void *, void *, s32, s32, f32);
extern void mp_player_details_select(void *, s32, s32);
extern void mp_menu_run_ctf_options(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
extern s32 mp_active_player_count(void);
extern void mp_game_info_update_focus(GameInfoScreen *);

/* Return success if already in the channel, otherwise return the join result. */
static __inline__ s32 isPlayer_006A3AB0(GameInfoIdRef *ply, s32 id) {
    return ply->id == id ? 1 : mp_channel_join(ply, id, 0);
}

/*
 * Browse players and rules or join the selected world. Ask for a password when required and enter
 * staging on success. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_game_info_input(GameInfoScreen *screen, s32 event) {
    u8 password[16];
    u8 prompt[16];
    GameInfoSCtx settings;
    f32 value[4];
    s32 focus;
    s32 forceRefresh = 0;

    if (event == 6 || (screen->focus == 0x17 && event == 7)) {
        forceRefresh = 1;
    }
    mp_game_info_refresh(screen, forceRefresh);
    if (screen->listing == 0 || screen->listing->valid == 0) {
        if (((struct MpNetworkState *)mp_network_state)->errors < 10) {
            struct MpMenuManager *menuStack = mp_menu_manager_sda;
            mp_menu_message_box(menuStack, text_get(0x131F), mp_game_info_empty_text, 4, 0, 0.6f);
        }
        mp_menu_manager->goto_id = 0x2C;
        return 1;
    }
    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }
    if (event == 2) {
        level_sound_play_now(3, 0, 0);
        focus = screen->focus;
        if (focus == 0x14) {
            mp_menu_select_item(screen, 0x16, 0);
        } else if (focus == 0x16) {
            mp_menu_select_item(screen, 0x17, 0);
        } else if (focus == 0x17) {
            mp_menu_select_item(screen, 0x14, 0);
        }
        return 1;
    }
    if (event == 1) {
        level_sound_play_now(3, 0, 0);
        focus = screen->focus;
        if (focus == 0x14) {
            mp_menu_select_item(screen, 0x17, 0);
        } else if (focus == 0x16) {
            mp_menu_select_item(screen, 0x14, 0);
        } else if (focus == 0x17) {
            mp_menu_select_item(screen, 0x16, 0);
        }
        return 1;
    }
    if (event == 3 || event == 4) {
        level_sound_play_now(3, 0, 0);
        if (screen->focus == 0x13) {
            mp_menu_select_item(screen, screen->lastAction, 0);
        } else {
            screen->lastAction = screen->focus;
            mp_menu_select_item(screen, 0x13, 0);
        }
        return 1;
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        sound_update_mp();
        focus = screen->focus;
        if (focus == 0x14 && screen->playerCount != 0) {
            screen->roster->methods->listAction(screen->roster, 1);
            screen->roster->methods->changeState(screen->roster, 3, 0);
            mp_menu_select_item(screen, 0x15, 0);
            screen->roster->methods->setListMode(screen->roster, 1);
            screen->roster->methods->setSelection(screen->roster, 0);
            return 1;
        }
        if (focus == 0x17) {
            struct MpLobbyContext *lobby = mp_lobby_context;
            struct MpGameRecord *game = lobby->games;
            GameInfoIdRef *channels = (struct GameInfoIdRef *)lobby->channels;
            s32 localPlayers;
            s32 otherClan;
            struct MpMenuManager *manager;

            screen->item23->methods->setText(screen->item23, text_get(0x1184));
            screen->item23->methods->setFont(screen->item23, 1);
            if (~screen->channelId == 0 || isPlayer_006A3AB0(channels, screen->channelId)) {
            otherClan = 0;
            localPlayers = screen->localPlayers->methods->getNumber(screen->localPlayers);
            prompt[0] = 0;
            password[0] = 0;
            if (screen->listing != 0) {
                mp_game_settings_create(&settings);
                mp_game_settings_unpack(&settings, screen->listing);
                if (mp_game_settings_get(&settings, 0xC) == 2) {
                    otherClan = ((struct GameInfoIdRef *)lobby->clan)->id != mp_game_settings_get(&settings, 0xD);
                }
                mp_game_settings_dispose(&settings, 2);
            }
            if (screen->needsPassword == 1) {
                manager = mp_menu_manager;
                mp_menu_text_input(manager, text_get(0x1183), password, 0, 0x11, 1, 0);
            }
            mp_network_state[0xAA] = localPlayers >= 2;
            if (mp_game_join(game, screen->worldId, password, localPlayers, otherClan, screen->joinOption)) {
                mp_menu_manager_sda->goto_id = 0x21;
            } else {
            if (((struct MpNetworkState *)mp_network_state)->join_error == 1 || screen->playerCount == screen->capacity) {
                manager = ((struct MpNetworkState *)mp_network_state)->join_error == 1 ? mp_menu_manager_sda : mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x12F5), mp_game_info_empty_text, 4, 0, 0.6f);
            } else if (((struct MpNetworkState *)mp_network_state)->join_error == 3) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x12F6), mp_game_info_empty_text, 4, 0, 0.6f);
            } else if (screen->needsPassword == 1) {
                manager = mp_menu_manager_sda;
                mp_menu_message_box(manager, text_get(0x18C3), mp_game_info_empty_text, 4, 0, 0.6f);
            } else {
                manager = mp_menu_manager_sda;
                mp_menu_message_box(manager, text_get(0x1FCF), mp_game_info_message_empty_line, 4, 0, 0.6f);
            }
            screen->item23->methods->setText(screen->item23, text_get(0xF8C));
            screen->item23->methods->setFont(screen->item23, 0);
            }
            } else {
                manager = mp_menu_manager_sda;
                mp_menu_message_box(manager, text_get(0x1326), mp_game_info_message_empty_line, 4, 0, 0.6f);
                screen->item23->methods->setText(screen->item23, text_get(0xF8C));
                screen->item23->methods->setFont(screen->item23, 0);
            }
            return 1;
        } else if (focus == 0x15) {
            u32 selection = screen->roster->methods->getSelection(screen->roster);
            if (selection < 8 && mp_menu_manager_sda->screens[27] != 0) {
                mp_player_details_select(mp_menu_manager_sda->screens[27], screen->accounts[selection], 0);
                mp_menu_manager->goto_id = 0x1B;
            }
            return 1;
        } else if (focus == 0x13) {
            mp_menu_run_ctf_options(mp_menu_manager, screen->mode, screen->minutes, screen->killLimit, screen->vehicles,
                              screen->captures, screen->style, screen->weapons, screen->chargeBoots, screen->spawnWithWeapons,
                              screen->baseDefenses, screen->unlimitedAmmo, screen->teams != 0);
            return 1;
        }
    }
    if (event == 5 && screen->focus == 0x15) {
        screen->roster->methods->listAction(screen->roster, 0);
        screen->roster->methods->changeState(screen->roster, 2, 0);
        mp_menu_select_item(screen, 0x14, 0);
        return 1;
    }
    if (screen->focus == 0x15) {
        s32 arrows = 3;
        s32 playerIndex;
        s32 last;

        screen->roster->methods->getRowPosition(screen->roster, &value[0], &value[1]);
        screen->items[screen->focus]->methods->getRowSize(screen->items[screen->focus], &value[2], &value[3]);
        mp_menu_highlight_set(screen, 0, 3, 3, value[0] + value[2] * 0.5f, value[1], value[2] * 1.228f, value[3], 0.004f, 1.225f);
        playerIndex = screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]);
        last = screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1;
        if (playerIndex == 0) {
            arrows = last ? 2 : 0;
        } else if (playerIndex == screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
            arrows = 1;
        }
        mp_menu_highlight_move(screen, arrows, 3, 3, value[0] + value[2] * 0.5f + 0.033f, value[1]);
    } else {
        focus = screen->focus;
        if (focus == 0x14) {
            value[0] = 0.489f; value[1] = 0.334f; value[2] = 0.37f; value[3] = 0.04f;
        } else if (focus == 0x16) {
            value[2] = 0.37f; value[3] = 0.0378f; value[0] = 0.49f; value[1] = 0.791f;
        } else if (focus == 0x17) {
            value[2] = 0.37f; value[3] = 0.035f; value[0] = 0.49f; value[1] = 0.837f;
        } else if (focus == 0x13) {
            value[2] = 0.37f; value[3] = 0.0425f; value[0] = 0.076f; value[1] = 0.831f;
        }
        mp_menu_highlight_set(screen, 0, 3, 3, value[0], value[1], value[2], value[3], 0.1f, 0.1f);
        mp_menu_highlight_move(screen, 0, 1, 3, value[0] + 0.033f, value[1]);
    }
    if (screen->localPlayers->methods->getNumber(screen->localPlayers) == 2 && mp_active_player_count() == 1) {
        screen->localPlayers->methods->setNumber(screen->localPlayers, 1);
    }
    mp_game_info_update_focus(screen);
    return 0;
}
/* localdecomp:end func_L39_006A3AB0 */
