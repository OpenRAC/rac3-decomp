#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_player_details_input.h"

/* localdecomp:start func_L39_006B48C8 */
typedef struct PlayerDetailsWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0xC];
    void (*getPosition)(void *, f32 *, f32 *);
} PlayerDetailsWidgetMethods;

typedef struct PlayerDetailsWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x58];
    PlayerDetailsWidgetMethods *methods;
} PlayerDetailsWidget;

typedef struct PlayerDetailsListPage {
    s32 header;
    s32 count;
    s32 records;
} PlayerDetailsListPage;

typedef struct PlayerDetailsList {
    u8 active;
    s32 currentGroup;
    u8 pad8[0x20];
    PlayerDetailsListPage entries[1];
} PlayerDetailsList;

typedef struct PlayerDetailsClanIdData {
    s32 clanId;
    u8 clanName[0x30];
    u8 isLeader;
} PlayerDetailsClanIdData;

typedef struct PlayerDetailsAccountData {
    u8 pad0[0x30];
    s32 *account;
    PlayerDetailsList *buddies;
    PlayerDetailsClanIdData *clan;
    void *games;
    PlayerDetailsList *ignored;
    u8 pad44[4];
    void *accounts;
    void *channels;
    u8 pad50[4];
    void *messages;
} PlayerDetailsAccountData;

typedef struct PlayerDetailsScreen {
    u8 pad0[0x2A8];
    s32 worldId;
    s32 needsPassword;
    s32 channelId;
    s32 joinOption;
} PlayerDetailsScreen;

typedef struct PlayerDetailsMenuStack {
    u8 pad0[0xA4];
    PlayerDetailsScreen *gameInfo;
    u8 padA8[0x284 - 0xA8];
    s32 nextScreen;
} PlayerDetailsMenuStack;

typedef struct PlayerDetailsRulesData {
    u8 pad0[0x184];
    s32 rules;
    s32 options;
} PlayerDetailsRulesData;

typedef struct PlayerDetailsActiveRef {
    u8 active[64];
} PlayerDetailsActiveRef;

typedef struct PlayerDetailsScreen11 {
    u8 pad0[0x110];
    PlayerDetailsWidget *items[11];
    u8 pad13C[0x290 - 0x13C];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 accountId;
    s32 presence;
    s32 worldId;
    u8 pad2B4;
    u8 requestStats;
    u8 requestAccount;
    u8 flag[0x2D8 - 0x2B7];
    u8 clanPending;
    u8 requestBuddies;
    u8 pad2DA[6];
    u8 requestIgnore;
    u8 pad2E1[7];
    u8 requestClan;
    u8 clanFlag;
    u8 isMember;
    u8 invited;
} PlayerDetailsScreen11;

__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_001DD8C4_sda, 4");
__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_001E2050_sda, 4");
extern PlayerDetailsAccountData *mp_lobby_context;
extern PlayerDetailsMenuStack *mp_menu_manager;
extern s32 mp_player_details_ticks;
extern u8 *mp_menu_manager_sda;
extern PlayerDetailsAccountData *mp_lobby_context_sda;
extern PlayerDetailsActiveRef mp_details_message_prefix;
extern u8 mp_details_empty_text[];
extern u8 mp_details_sent_box_text[];
extern char mp_details_list_full_text[];
extern char mp_details_clan_invite_format[];
extern char mp_details_clan_notice_format[];

extern s32 mp_menu_input(void *, s32);
extern void mp_player_details_refresh_buddy(void *);
extern void mp_player_details_refresh_ignore(void *);
extern void mp_player_details_refresh_clan(void *);
extern void mp_player_details_refresh_account(void *);
extern void mp_clan_refresh(void *, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern PlayerDetailsRulesData *mp_game_get_info(void *);
extern u8 *mp_news_world_security(void *, s32, s32);
extern void mp_game_settings_create(void *);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(void *, s32);
extern s32 mp_channel_join(void *, s32, u8 *);
extern void mp_city_set_channel(void *, s32);
extern void mp_game_settings_dispose(void *, s32);
extern s32 mp_menu_text_input(void *, u8 *, u8 *, s32, s32, s32, s32);
extern s32 mp_player_lookup_send_private(void *, s32, void *, s32);
extern void *text_get(s32);
extern s32 mp_menu_message_box(void *, void *, void *, s32, f32, s32);
extern void mp_buddies_add(void *, s32);
extern void mp_buddies_remove(void *, s32);
extern void mp_ignore_add(void *, s32);
extern void mp_ignore_remove(void *, s32);
extern void mp_clan_invite(void *, s32, void *);
extern void mp_clan_revoke_invite(void *, s32);
extern void mp_clan_remove_member(void *, s32);
extern s32 mp_sprintf(void *, char *, ...);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

/* mp_player_details_input: (screen, event) Refresh presence and relationships. Follow or
 * message the player and handle buddy, ignore and clan commands. Return 1 for a handled event,
 * 0 otherwise. */
s32 mp_player_details_input(PlayerDetailsScreen11 *screen, s32 event)
{
    PlayerDetailsAccountData *lobby = mp_lobby_context;
    PlayerDetailsClanIdData *clan = lobby->clan;
    PlayerDetailsWidget *widget;
    PlayerDetailsList *buddies;
    PlayerDetailsClanIdData *clanService;
    PlayerDetailsListPage *entry;
    void *messages;
    PlayerDetailsList *ignored;
    s32 i;
    s32 first;
    s32 last;
    s32 flags;
    s32 state;
    u8 settings[0x50];
    u8 message[0x190];
    f32 fx;
    f32 fy;

    if (mp_menu_input(screen, event)) {
        return 1;
    }

    /* Stagger the relationship and presence requests over multiple frames. */
    if ((mp_player_details_ticks++ & 0x3F) == 0) {
        mp_player_details_refresh_buddy(screen);
        mp_player_details_refresh_ignore(screen);
        mp_player_details_refresh_clan(screen);
        mp_player_details_refresh_account(screen);
    }

    if (screen->clanPending == 0) {
        if (clan->clanId < 0 || clan->isLeader == 0 || *lobby->account == screen->accountId) {
            screen->items[8]->methods->changeState(screen->items[8], 2, 0);
            screen->items[9]->methods->changeState(screen->items[9], 0, 0);
            screen->items[10]->methods->changeState(screen->items[10], 0, 0);
        } else {
            if (screen->isMember) {
                screen->items[8]->methods->changeState(screen->items[8], 0, 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                screen->items[10]->methods->changeState(screen->items[10], 3, 0);
            } else if (screen->clanFlag) {
                screen->items[8]->methods->changeState(screen->items[8], 2, 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
            } else if (screen->invited) {
                screen->items[8]->methods->changeState(screen->items[8], 0, 0);
                screen->items[9]->methods->changeState(screen->items[9], 3, 0);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
            } else {
                screen->items[8]->methods->changeState(screen->items[8], 3, 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
            }
        }
    }

    if ((mp_player_details_ticks & 0x1FF) == 0) {
        screen->requestAccount = 1;
        screen->requestClan = 1;
    }

    if (event == 6) {
        mp_clan_refresh(mp_lobby_context->clan, 0);
        level_sound_play_now(4, 0, 0);
        screen->requestBuddies = 1;
        screen->requestIgnore = 1;
        screen->requestClan = 1;
        screen->requestAccount = 1;
        screen->requestStats = 1;
    } else if (event == 7) {
        level_sound_play_now(4, 0, 0);
        buddies = mp_lobby_context->buddies;
        ignored = mp_lobby_context->ignored;
        clanService = mp_lobby_context->clan;
        messages = mp_lobby_context->messages;
        switch (screen->focus) {
        case 2:
            if (screen->worldId < 0) {
                return 1;
            }
            if (screen->presence == 3) {
                PlayerDetailsRulesData *game;
                u8 *invite;
                s32 team;
                s32 channelId;

                game = mp_game_get_info(mp_lobby_context->games);
                if (game == 0) {
                    return 1;
                }
                team = 0;
                invite = mp_news_world_security(messages, 0, screen->worldId);
                if (invite) {
                    team = *(s32 *)(invite + 0x24);
                }
                mp_game_settings_create(settings);
                mp_game_settings_unpack(settings, game);
                channelId = mp_game_settings_get(settings, 2);
                if (mp_channel_join(mp_lobby_context->channels, channelId, 0)) {
                    if (game->rules == 1) {
                        PlayerDetailsMenuStack *target = mp_menu_manager;
                        s32 selection = screen->worldId;
                        s32 value = game->options;
                        PlayerDetailsScreen *details = target->gameInfo;
                        details->worldId = selection;
                        details->needsPassword = team;
                        details->channelId = channelId;
                        details->joinOption = value;
                        target->nextScreen = 0x10;
                    } else {
                        mp_city_set_channel(*(void **)(mp_menu_manager_sda + 0xE0), channelId);
                        mp_menu_manager->nextScreen = 0x1F;
                    }
                }
                mp_game_settings_dispose(settings, 2);
            } else if (screen->presence == 2) {
                if (mp_channel_join(mp_lobby_context->channels, screen->worldId, mp_details_empty_text)) {
                    mp_city_set_channel(*(void **)(mp_menu_manager_sda + 0xE0), screen->worldId);
                    mp_menu_manager->nextScreen = 0x1F;
                }
            }
            return 1;
        case 3: {
            *(PlayerDetailsActiveRef *)settings = mp_details_message_prefix;
            mp_menu_text_input(mp_menu_manager, mp_details_empty_text, &settings[1], 0, 0x3E, 0, 0);
            if (settings[1] != 0) {
                if (mp_player_lookup_send_private(mp_lobby_context_sda->accounts, screen->accountId, settings, 0) != 0) {
                    u8 *manager = mp_menu_manager_sda;
                    mp_menu_message_box(manager, text_get(0x184E), mp_details_sent_box_text, 4, 0.6f, 0);
                }
            }
            return 1;
        }
        case 4: {
            PlayerDetailsMenuStack *target;

            entry = 0;
            if (buddies->active && buddies->currentGroup >= 0) {
                entry = &buddies->entries[buddies->currentGroup];
            }
            if (entry->count < 0x40) {
                screen->items[4]->methods->changeState(screen->items[4], 2, 0);
                screen->items[6]->methods->changeState(screen->items[6], 2, 0);
                mp_buddies_add(buddies, screen->accountId);
                screen->requestIgnore = 1;
                screen->requestBuddies = 1;
                return 1;
            }
            mp_sprintf(settings, mp_details_list_full_text);
            target = mp_menu_manager;
            mp_menu_message_box(target, text_get(0x184D), settings, 4, 0.6f, 0);
            return 0;
        }
        case 5:
            screen->items[5]->methods->changeState(screen->items[5], 2, 0);
            mp_buddies_remove(buddies, screen->accountId);
            screen->requestIgnore = 1;
            screen->requestBuddies = 1;
            return 1;
        case 6:
            entry = 0;
            if (ignored->active && ignored->currentGroup >= 0) {
                entry = &ignored->entries[ignored->currentGroup];
            }
            if (entry->count < 0x1A) {
                screen->items[6]->methods->changeState(screen->items[6], 2, 0);
                screen->items[4]->methods->changeState(screen->items[4], 2, 0);
                mp_ignore_add(ignored, screen->accountId);
            } else {
                PlayerDetailsMenuStack *target = mp_menu_manager;
                mp_menu_message_box(target, text_get(0x18D3), mp_details_empty_text, 4, 0.6f, 0);
            }
            screen->requestIgnore = 1;
            screen->requestBuddies = 1;
            return 1;
        case 7:
            screen->items[7]->methods->changeState(screen->items[7], 2, 0);
            mp_ignore_remove(ignored, screen->accountId);
            screen->requestIgnore = 1;
            screen->requestBuddies = 1;
            return 1;
        case 8: {
            if (clanService->clanId < 0 || clanService->isLeader == 0) {
                return 1;
            }
            screen->items[8]->methods->changeState(screen->items[8], 0, 0);
            screen->items[9]->methods->changeState(screen->items[9], 2, 0);
            mp_sprintf(settings, mp_details_clan_invite_format, clanService->clanName);
            mp_clan_invite(clanService, screen->accountId, settings);
            screen->clanPending = 1;
            screen->requestClan = 1;
            return 1;
        }
        case 9:
            if (clanService->clanId < 0 || clanService->isLeader == 0) {
                return 1;
            }
            screen->items[8]->methods->changeState(screen->items[8], 2, 0);
            screen->items[9]->methods->changeState(screen->items[9], 0, 0);
            mp_clan_revoke_invite(clanService, screen->accountId);
            screen->clanPending = 1;
            screen->requestClan = 1;
            return 1;
        case 10: {
            PlayerDetailsMenuStack *target;
            s32 game;

            if (clanService->clanId < 0 || clanService->isLeader == 0) {
                return 1;
            }
            mp_sprintf(settings, text_get(0x1038), screen->flag);
            target = mp_menu_manager;
            game = mp_menu_message_box(target, settings, text_get(0x1031), 3, 0.6f, 0);
            if (game == 1) {
                mp_sprintf(message, mp_details_clan_notice_format, 0x4D, text_get(0x1732));
                mp_player_lookup_send_private(mp_lobby_context->accounts, screen->accountId, message, 1);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
                screen->items[8]->methods->changeState(screen->items[8], 2, 0);
                mp_clan_remove_member(clanService, screen->accountId);
                screen->clanPending = game;
                screen->requestClan = game;
            }
            return 1;
        }
        }
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
    }
    if (screen->focus != -1) {
        widget = screen->items[screen->focus];
        widget->methods->getPosition(widget, &fx, &fy);
        first = -1;
        last = -1;
        for (i = 2; i < 11; i++) {
            if ((state = screen->items[i]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        flags = screen->focus != first;
        if (screen->focus != last) {
            flags |= 2;
        }
        mp_menu_highlight_move(screen, flags, 3, 3, fx, fy);
    }
    return 0;
}
/* localdecomp:end func_L39_006B48C8 */
