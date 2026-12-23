#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct MpInviteBuddyView {
    u8 pad0[0x2B1];
    u8 f2B1;
    u8 pad1[6];
    s32 f2B8;
    s32 f2BC[576];
    s32 fBBC[1];
} MpInviteBuddyView;

typedef struct MpInviteClanView {
    u8 pad0[0xCBC];
    u8 f_CBC;
    u8 pad1[7];
    s32 f_CC4;
    s32 f_CC8[1];
    u8 pad2[0x8FC];
    s32 f_15C8[1];
} MpInviteClanView;

typedef struct MpInviteRecentView {
    u8 pad0[0x16CC];
    s32 f16CC;
    s32 f16D0[11];
    s32 f16FC[1];
} MpInviteRecentView;

/* localdecomp:start func_L39_006A74F8 */
typedef struct ResultsWidgetMethods {
    u8 pad0[0x44];
    void (*setTextOffset)(void *, s32, f32, f32);
} ResultsWidgetMethods;

typedef struct ResultsWidget {
    u8 pad0[0x60];
    ResultsWidgetMethods *methods;
} ResultsWidget;

typedef struct ResultsBytesRef {
    u8 bytes[0x16];
} ResultsBytesRef;

typedef struct ResultsAccountIdsData {
    u8 pad0[0x150];
    s32 accountIds[8];
    u8 pad1[0x17C - 0x170];
    s16 level;
    u8 pad2[0x188 - 0x17E];
    ResultsBytesRef options;
} ResultsAccountIdsData;

typedef struct ResultsMenuStack {
    u8 pad0[0x94];
    s32 createPage;
    u8 pad1[0xE0 - 0x98];
    s32 cityPage;
    u8 pad2[0x284 - 0xE4];
    s32 nextScreen;
} ResultsMenuStack;

typedef struct ResultsAccountData {
    u8 pad0[0x30];
    s32 *account;
    u8 pad1[8];
    s32 games;
    u8 pad2[8];
    s32 accounts;
    s32 channels;
} ResultsAccountData;

typedef struct ResultsLocalPlayersData {
    u8 pad0[0xC];
    s32 localPlayers;
    u8 pad1[8];
    s32 team;
    u8 pad2[0x18];
    s32 accountId;
    u8 pad3[0x40];
    s32 channelId;
    u8 pad4[0x82];
    u8 password[0x72];
    s32 offline;
    s32 gameType;
    u8 pad5[0x634 - 0x178];
    s32 joinError;
} ResultsLocalPlayersData;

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

extern ResultsAccountData *mp_lobby_context;
extern ResultsMenuStack *mp_menu_manager;
extern ResultsAccountIdsData *mp_match_settings_ptr;
extern s32 *mp_local_player_count;
extern ResultsBytesRef mp_match_option_bytes __attribute__((section(".sdata")));
extern ResultsLocalPlayersData mp_network_state;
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
extern void mp_menu_message_box(ResultsMenuStack *, void *, void *, s32, s32, f32);
extern void level_request_mp(s32, s32);
extern void mp_results_return_to_city(void);

/* mp_results_input: (screen, event) Send rematch invitations, follow the new host or return to
 * the lobby. Count down 30 frames before recreating a game. Return 1 for a handled event, 0
 * otherwise. */
s32 mp_results_input(ResultsPromptData *screen, s32 event) {
    u8 invitation[0x10];
    s32 i;
    s32 accountId;
    s32 mapId;
    ResultsLocalPlayersData *network;
    ResultsLocalPlayersData *hostNet;
    ResultsLocalPlayersData *joinNet;
    ResultsMenuStack *manager;
    ResultsAccountData *lobby;
    s32 choice;
    ResultsMenuStack *errorMenu;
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
                mp_game_leave(mp_lobby_context->games);
                hostCity = mp_menu_manager->cityPage;
                hostNet = &mp_network_state;
                mp_channel_join(mp_lobby_context->channels, hostNet->channelId, 0);
                mp_city_set_channel(hostCity, hostNet->channelId);
                mp_menu_manager->nextScreen = 0xC;
            }
        } else {
            network = &mp_network_state;
            if (network->offline == 0) {
                manager = mp_menu_manager;
                lobby = mp_lobby_context;
                if (event == 7) {
                    if (network->gameType == 0) {
                        if (screen->canOfferRematch && screen->inviter == -1) {
                            level_sound_play_now(4, 0, 0);
                            mp_create_prepare(manager->createPage, 4, -1, -1, -1);
                            mp_sprintf(invitation, mp_rematch_invite_format, 0x52, *mp_lobby_context->account);
                            for (i = 0; i < 8; i++) {
                                accountId = mp_match_settings_ptr->accountIds[i];
                                if (accountId != -1 && mp_network_state.accountId != accountId) {
                                    mp_player_lookup_send_private(mp_lobby_context->accounts, accountId, invitation, 1);
                                }
                            }
                            screen->rematchDelay = 0x1E;
                        } else if (screen->rematchWorld >= 0) {
                            level_sound_play_now(4, 0, 0);
                            net_reset_room_data();
                            mp_game_leave(lobby->games);
                            joinCity = mp_menu_manager->cityPage;
                            joinNet = &mp_network_state;
                            mp_channel_join(mp_lobby_context->channels, joinNet->channelId, 0);
                            mp_city_set_channel(joinCity, joinNet->channelId);
                            if (mp_game_join(lobby->games, screen->rematchWorld, joinNet->password, joinNet->localPlayers, joinNet->team, screen->joinOption)) {
                                mp_menu_manager->nextScreen = 0x21;
                            } else if (joinNet->joinError == 1) {
                                errorMenu = mp_menu_manager;
                                mp_menu_message_box(errorMenu, (void *)text_get(0x12F5), mp_results_empty_text, 4, 0, 0.6f);
                            } else if (errorMenu = mp_menu_manager, joinNet->joinError == 3) {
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
