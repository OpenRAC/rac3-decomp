#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"




/* localdecomp:start func_L39_006A74F8 */
typedef struct ResultsWidgetMethods {
    u8 pad0[0x44];
    void (*setTextOffset)(void *, s32, f32, f32);
} ResultsWidgetMethods;

typedef struct ResultsWidget {
    u8 pad0[0x60];
    ResultsWidgetMethods *methods;
} ResultsWidget;





typedef struct ResultsPromptData {
    u8 pad0[0x114];
    ResultsWidget *prompt;
    u8 pad1[0x470 - 0x118];
    s32 inviter;
    u8 canOfferRematch;
    u8 pad2[3];
    s32 rematchWorld;
    u8 pad3[4];
    s32 joinOption;
    u8 pad4[8];
    s32 rematchDelay;
    u8 leaving;
} ResultsPromptData;

extern struct MpLobbyContext *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager;
extern struct MpMatchSettings *mp_match_settings_ptr;
extern s32 *mp_local_player_count;
extern struct MpMatchOptions mp_match_option_bytes __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state;
extern f32 mp_results_prompt_text_offset[];
extern u8 mp_results_empty_text[];
extern u8 mp_rematch_invite_format[];
extern u8 mp_results_blank_text[];

extern void mp_results_rematch_prompt(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void net_reset_room_data(void);
extern s32 mp_game_leave(s32);
extern s32 mp_channel_join(s32, s32, s32);
extern void mp_city_set_channel(s32, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_create_prepare(s32, s32, s32, s32, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void mp_player_lookup_send_private(s32, s32, u8 *, s32);
extern s32 mp_game_join(s32, s32, u8 *, s32, s32, s32);
extern s32 text_get(s32);
extern void mp_menu_message_box(struct MpMenuManager *, void *, void *, s32, s32, f32);
extern void level_request_mp(s32, s32);
extern void mp_results_return_to_city(void);

/*
 * Send rematch invitations, follow the new host or return to the lobby. Count down 30 frames
 * before recreating a game. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_results_input(ResultsPromptData *screen, s32 event) {
    u8 invitation[0x10];
    s32 i;
    s32 accountId;
    s32 mapId;
    struct MpNetworkState *network;
    struct MpNetworkState *hostNet;
    struct MpNetworkState *joinNet;
    struct MpMenuManager *manager;
    struct MpLobbyContext *lobby;
    s32 choice;
    struct MpMenuManager *errorMenu;
    s32 hostCity;
    s32 joinCity;

    mp_results_rematch_prompt(screen, 0);
    screen->prompt->methods->setTextOffset(screen->prompt, 1, mp_results_prompt_text_offset[0], 0.0f);
    if (mp_menu_input(screen, event) != 1) {
        /* Give the invitation time to reach the other consoles before leaving. */
        if (screen->rematchDelay) {
            if (--screen->rematchDelay == 0) {
                /* A rematch reuses the 0x16 option bytes from the previous match. */
                mp_match_option_bytes = mp_match_settings_ptr->options;
                net_reset_room_data();
                mp_game_leave((s32)mp_lobby_context->games);
                hostCity = (s32)mp_menu_manager->screens[31];
                hostNet = &mp_network_state;
                mp_channel_join((s32)mp_lobby_context->channels, hostNet->channel_id, 0);
                mp_city_set_channel(hostCity, hostNet->channel_id);
                mp_menu_manager->goto_id = 0xC;
            }
        } else {
            network = &mp_network_state;
            if (network->offline == 0) {
                manager = mp_menu_manager;
                lobby = mp_lobby_context;
                if (event == 7) {
                    if (network->game_type == 0) {
                        if (screen->canOfferRematch && screen->inviter == -1) {
                            level_sound_play_now(4, 0, 0);
                            mp_create_prepare((s32)manager->screens[12], 4, -1, -1, -1);
                            mp_sprintf(invitation, mp_rematch_invite_format, 0x52, *(s32 *)mp_lobby_context->account);
                            for (i = 0; i < 8; i++) {
                                accountId = mp_match_settings_ptr->account_ids[i];
                                if (accountId != -1 && mp_network_state.account != accountId) {
                                    mp_player_lookup_send_private((s32)mp_lobby_context->accounts, accountId, invitation, 1);
                                }
                            }
                            screen->rematchDelay = 0x1E;
                        } else if (screen->rematchWorld >= 0) {
                            level_sound_play_now(4, 0, 0);
                            net_reset_room_data();
                            mp_game_leave((s32)lobby->games);
                            joinCity = (s32)mp_menu_manager->screens[31];
                            joinNet = &mp_network_state;
                            mp_channel_join((s32)mp_lobby_context->channels, joinNet->channel_id, 0);
                            mp_city_set_channel(joinCity, joinNet->channel_id);
                            if (mp_game_join((s32)lobby->games, screen->rematchWorld, joinNet->password, joinNet->local_count, joinNet->team, screen->joinOption)) {
                                mp_menu_manager->goto_id = 0x21;
                            } else if (joinNet->join_error == 1) {
                                errorMenu = mp_menu_manager;
                                mp_menu_message_box(errorMenu, (void *)text_get(0x12F5), mp_results_empty_text, 4, 0, 0.6f);
                            } else if (errorMenu = mp_menu_manager, joinNet->join_error == 3) {
                                mp_menu_message_box(errorMenu, (void *)text_get(0x12F6), mp_results_empty_text, 4, 0, 0.6f);
                            } else {
                                mp_menu_message_box(errorMenu, (void *)text_get(0x1FCF), mp_results_blank_text, 4, 0, 0.6f);
                            }
                        }
                    } else {
                        mapId = mp_match_settings_ptr->level;
                        if (*mp_local_player_count >= 2 && mapId <= 0x2D) {
                            mapId += 10;
                        }
                        level_request_mp(mapId, 0);
                    }
                    return 1;
                }
            }
            if (screen->leaving) {
                choice = text_get(0x173A);
                mp_menu_message_box(mp_menu_manager, mp_results_empty_text, (void *)choice, 4, 0, 0.6f);
                screen->leaving = 0;
            } else {
                if (event != 5) {
                    return 0;
                }
                mp_results_return_to_city();
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L39_006A74F8 */
