#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_player_details_select.h"

/* localdecomp:start func_L39_006B5288 */
/* mp_player_details_select: (screen, accountId, allowFollow) Set the target account and follow
 * permission. Clear presence and request a new lookup. */
void mp_player_details_select(void *screen, s32 accountId, s8 allowFollow) {
    *(s8 *)((u8 *)screen + 0x2B4) = allowFollow;
    *(s8 *)((u8 *)screen + 0x2B6) = 1;
    *(s32 *)((u8 *)screen + 0x2A8) = accountId;
    *(s32 *)((u8 *)screen + 0x2AC) = 0;
}
/* localdecomp:end func_L39_006B5288 */

/* localdecomp:start func_L39_006B52A0 */
typedef struct PlayerDetailsClanData {
    u8 pad0[0x38];
    s32 *clan;
    void *games;
    u8 pad40[0xC];
    s32 *channels;
} PlayerDetailsClanData;

typedef struct PlayerDetailsScreen {
    u8 pad0[0x2AC];
    s32 presence;
    s32 worldId;
    u8 allowFollow;
} PlayerDetailsScreen;

extern PlayerDetailsClanData *mp_lobby_context_sda;
extern char mp_channel_clan_scan_format[];
extern char mp_channel_clan_pair_scan_format[];
extern void *mp_game_get_info(void *);
extern void mp_game_settings_create(void *);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(void *, s32);
extern void mp_game_settings_dispose(void *, s32);
extern u8 *mp_channel_get_info(s32 *, s32);
extern void mp_sscanf(s32 type, s32 n, void *s);

/* mp_player_details_can_follow: (screen) Return 1 if following is enabled and the destination
 * is a city or an accessible clan channel. Otherwise return 0. */
s32 mp_player_details_can_follow(PlayerDetailsScreen *screen) {
    PlayerDetailsClanData *lobby = mp_lobby_context_sda;
    u8 result = 0;
    s32 worldId = screen->worldId;
    u8 settings[0x1E0];
    s32 firstClan, secondClan;
    s32 channelId;
    s32 *firstOut;
    s32 *secondOut;
    s32 kind;
    s32 *clan;
    u8 *channel;
    u8 *prefix;
    void *game;

    if (worldId >= 0 && worldId != *lobby->channels && screen->allowFollow != 0) {
        channelId = worldId;
        if (screen->presence == 3) {
            game = mp_game_get_info(lobby->games);
            if (game != 0) {
                mp_game_settings_create(settings);
                mp_game_settings_unpack(settings, game);
                channelId = mp_game_settings_get(settings, 2);
                mp_game_settings_dispose(settings, 2);
            }
        }
        channel = mp_channel_get_info(lobby->channels, channelId);
        if (channel != 0) {
            prefix = channel + 0x1C;
            firstOut = &firstClan;
            secondOut = &secondClan;
            kind = 8;
            if (prefix[0] == 'C') {
                if (prefix[1] == 'Y') {
                    kind = 1;
                    ((void (*)(u8 *, char *, s32 *, s32 *))mp_sscanf)(prefix + 2, mp_channel_clan_scan_format, firstOut, secondOut);

                } else if (prefix[1] == 'R') {
                    kind = 4;
                    ((void (*)(u8 *, char *, s32 *, s32 *))mp_sscanf)(prefix + 2, mp_channel_clan_scan_format, firstOut, secondOut);

                } else if (prefix[1] == 'C') {
                    kind = 2;
                    ((void (*)(u8 *, char *, s32 *, s32 *))mp_sscanf)(prefix + 2, mp_channel_clan_pair_scan_format, firstOut, secondOut);

                }
            } else if (prefix[0] == 'H') {
                kind = 6;
                ((void (*)(u8 *, char *, s32 *, s32 *))mp_sscanf)(prefix + 2, mp_channel_clan_scan_format, firstOut, secondOut);

            }
            clan = lobby->clan;
            switch (kind) {
            case 1:
                result = 1;
                break;
            case 2:
                result = (*clan == firstClan || *clan == secondClan);
                break;
            case 4:
                result = (*clan == firstClan);
                break;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006B52A0 */

/* localdecomp:start func_L39_006B5498 */
typedef struct PlayerDetailsWidget PlayerDetailsWidget;

typedef struct PlayerDetailsWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(PlayerDetailsWidget *, s32, s32);
    void (*changeState)(PlayerDetailsWidget *, s32, s32);
    u8 pad24[0xB4 - 0x24];
    void (*resetText)(PlayerDetailsWidget *);
    void (*setEditText)(PlayerDetailsWidget *, char *);
} PlayerDetailsWidgetMethods;

struct PlayerDetailsWidget {
    u8 pad0[0x60];
    PlayerDetailsWidgetMethods *methods;
};

typedef struct PlayerDetailsPendingData {
    u8 pad0[8];
    u8 pending;
} PlayerDetailsPendingData;

typedef struct PlayerDetailsClanIdData {
    s32 clanId;
    u8 pad4[0x3BC - 4];
    u8 membersPending;
    u8 pad3BD[0x42C - 0x3BD];
    u8 invitesPending;
} PlayerDetailsClanIdData;

typedef struct PlayerDetailsAccountData {
    u8 pad0[0x30];
    s32 *account;
    PlayerDetailsPendingData *buddies;
    PlayerDetailsClanIdData *clan;
    void *games;
    PlayerDetailsPendingData *ignored;
    void *rankings;
    void *accounts;
} PlayerDetailsAccountData;

typedef struct PlayerDetailsRatings {
    f32 rating[4];
    f32 deviation[4];
    u8 pad20[4];
    s32 clanId;
    u8 pad28[0xC];
} PlayerDetailsRatings;

typedef struct PlayerDetailsAccountInfo {
    u8 pad0[0x1C];
    char name[0x24];
    s32 presence;
    s32 worldId;
    PlayerDetailsRatings stats;
} PlayerDetailsAccountInfo;

typedef struct PlayerDetailsRank {
    u8 pad0[0x24];
    s32 clanId;
    u8 pad28[8];
    s32 account;
} PlayerDetailsRank;

typedef struct PlayerDetailsScreen11 {
    u8 pad0[0x114];
    PlayerDetailsWidget *playerName;
    PlayerDetailsWidget *follow;
    PlayerDetailsWidget *message;
    u8 pad120[0x13C - 0x120];
    PlayerDetailsWidget *onlineStatus;
    PlayerDetailsWidget *location;
    PlayerDetailsWidget *statOne;
    PlayerDetailsWidget *statTwo;
    PlayerDetailsWidget *statThree;
    PlayerDetailsWidget *statFour;
    PlayerDetailsWidget *statFive;
    PlayerDetailsWidget *statSix;
    PlayerDetailsWidget *statSeven;
    PlayerDetailsWidget *clanName;
    u8 pad164[4];
    PlayerDetailsWidget *skillOne;
    PlayerDetailsWidget *skillTwo;
    PlayerDetailsWidget *skillThree;
    PlayerDetailsWidget *skillFour;
    u8 pad178[0x2A8 - 0x178];
    s32 accountId;
    s32 presence;
    s32 worldId;
    u8 pad2B4;
    u8 requestStats;
    u8 requestAccount;
    char name[0x20];
    char unavailable;
    u8 pad2D8[0x2E1 - 0x2D8];
    u8 isIgnored;
    u8 pad2E2[7];
    u8 clanFlag;
} PlayerDetailsScreen11;

struct PlayerDetailsAccountData23;
__asm__(".extern D_L39_0024D760, 16");
extern struct PlayerDetailsAccountData23 *mp_lobby_context;
extern char mp_player_details_number_format[];
extern char D_001E1B28_sda[] __attribute__((section(".sdata")));
extern char D_001DD930_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B28_sda, 8");
__asm__(".extern D_001DD930_sda, 8");
extern PlayerDetailsAccountInfo *mp_player_lookup_find_by_id(void *, s32);
extern PlayerDetailsAccountInfo *mp_player_lookup_account_info(void *, s32);
extern s32 mp_skill_icon_count(f32, f32);
extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern PlayerDetailsAccountInfo *mp_ladder_get_position(void *, s32, s32, s32);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern void text_from_utf8_n(char *, char *, s32);
extern char *text_get(s32);
extern void mp_strncpy(char *, char *, s32);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 mp_strlen(char *);
extern s32 mp_player_details_can_follow(PlayerDetailsScreen *);

/* id_006B5498: (record) Return the record id. */
static __inline__ s32 id_006B5498(PlayerDetailsClanIdData *record) {
    return record->clanId;
}

/* mp_player_details_refresh_account: (screen) Wait for list requests to finish, then update the
 * player's name, skill, career, clan and location. Enable actions based on presence. */
void mp_player_details_refresh_account(PlayerDetailsScreen11 *screen) {
    PlayerDetailsAccountData *lobby = (PlayerDetailsAccountData *)mp_lobby_context;
    void *accounts;
    PlayerDetailsAccountInfo *location;
    PlayerDetailsAccountInfo *account;
    char *name;
    s32 clanId;
    u8 ok;

    if (lobby->buddies->pending != 0) return;
    if (lobby->ignored->pending != 0) return;
    if (lobby->clan->invitesPending != 0) return;
    if (lobby->clan->membersPending != 0) return;
    if (screen->requestAccount == 0) {
        if (screen->requestStats == 0) return;
    }

    accounts = lobby->accounts;
    location = mp_player_lookup_find_by_id(accounts, screen->accountId);
    account = mp_player_lookup_account_info(accounts, screen->accountId);
    screen->requestAccount = 0;
    if (account != 0) {
        mp_strncpy(screen->name, account->name, 0x20);
        screen->unavailable = 0;
        screen->presence = account->presence;
    } else {
        screen->presence = 0;
    }
    name = screen->name;
    if (location != 0) {
        mp_strncpy(name, account->name, 0x20);
        screen->unavailable = 0;
        screen->worldId = location->worldId;
        if (location->presence == 0) {
            screen->presence = 3;
        } else if (location->presence == 1) {
            screen->presence = 2;
        }
    } else {
        screen->worldId = -1;
    }

    if (account != 0) {
        PlayerDetailsRatings stats;
        s32 skill = 1;
        s32 i;

        stats = account->stats;
        clanId = stats.clanId;
        for (i = 0; i < 4; i++) {
            if (stats.rating[i] > 0.0f) {
                skill = (mp_skill_icon_count(stats.rating[i], stats.deviation[i]) < skill) ? skill : mp_skill_icon_count(stats.rating[i], stats.deviation[i]);
            }
        }
        screen->skillOne->methods->setState(screen->skillOne, skill > 0, 0);
        screen->skillTwo->methods->setState(screen->skillTwo, skill >= 2, 0);
        screen->skillThree->methods->setState(screen->skillThree, skill >= 3, 0);
        screen->skillFour->methods->setState(screen->skillFour, skill >= 4, 0);
    }

    if (account != 0 && screen->requestStats != 0) {
        s32 career[0x64];
        char settings[0x100];
        void *rankings = lobby->rankings;
        PlayerDetailsAccountInfo *record;
        u8 *clan;

        if (mp_ladder_read_stats(rankings, screen->accountId, 0, career) != 0) {
            screen->requestStats = 0;
            mp_sprintf(settings, mp_player_details_number_format, career[2]);
            screen->statOne->methods->setEditText(screen->statOne, settings);
            mp_sprintf(settings, mp_player_details_number_format, career[3]);
            screen->statTwo->methods->setEditText(screen->statTwo, settings);
            mp_sprintf(settings, mp_player_details_number_format, career[5]);
            screen->statThree->methods->setEditText(screen->statThree, settings);
            mp_sprintf(settings, mp_player_details_number_format, career[6]);
            screen->statFour->methods->setEditText(screen->statFour, settings);
            mp_sprintf(settings, mp_player_details_number_format, career[10]);
            screen->statFive->methods->setEditText(screen->statFive, settings);
            mp_sprintf(settings, mp_player_details_number_format, career[11]);
            screen->statSix->methods->setEditText(screen->statSix, settings);
            record = mp_ladder_get_position(rankings, screen->accountId, 1, 0);
            if (record != 0) {
                mp_sprintf(settings, mp_player_details_number_format, *(s32 *)record->name);
            } else {
                settings[0] = 0;
            }
            screen->statSeven->methods->setEditText(screen->statSeven, settings);
            clan = 0;
            if (clanId != -1) {
                clan = mp_clan_find_by_id(lobby->clan, screen->accountId, clanId);
            }
            if (clan != 0) {
                char *text = (char *)clan + 0x20;

                screen->clanFlag = 1;
                text_from_utf8_n(D_001E1B28_sda, text, mp_strlen(text));
                screen->clanName->methods->setEditText(screen->clanName, D_001E1B28_sda);
            } else {
                screen->clanFlag = 0;
                screen->clanName->methods->resetText(screen->clanName);
            }
        }
    }

    text_from_utf8_n(D_001DD930_sda, name, mp_strlen(name));
    screen->playerName->methods->setEditText(screen->playerName, D_001DD930_sda);

    if (*((PlayerDetailsAccountData *)mp_lobby_context)->account == screen->accountId) {
        screen->onlineStatus->methods->setEditText(screen->onlineStatus, text_get(0xFAE));
        screen->location->methods->setEditText(screen->location, text_get(0xFAC));
        screen->follow->methods->changeState(screen->follow, 2, 0);
    } else if (screen->presence == 0) {
        screen->onlineStatus->methods->setEditText(screen->onlineStatus, text_get(0xFAD));
        screen->location->methods->setEditText(screen->location, text_get(0xFAD));
        screen->follow->methods->changeState(screen->follow, 2, 0);
        screen->message->methods->changeState(screen->message, 2, 0);
    } else if (screen->presence == 1) {
        screen->onlineStatus->methods->setEditText(screen->onlineStatus, text_get(0xFAE));
        screen->location->methods->setEditText(screen->location, text_get(0xF76));
        screen->follow->methods->changeState(screen->follow, 2, 0);
        screen->message->methods->changeState(screen->message, 2, 0);
    } else if (screen->presence == 2) {
        s32 avail = mp_player_details_can_follow((PlayerDetailsScreen *)screen);
        screen->onlineStatus->methods->setEditText(screen->onlineStatus, text_get(0xFAE));
        screen->location->methods->setEditText(screen->location, text_get(0xFAF));
        screen->follow->methods->changeState(screen->follow, avail ? 3 : 2, 0);
        ok = screen->isIgnored;
        screen->message->methods->changeState(screen->message, ok ? 2 : 3, 0);
    } else if (screen->presence == 3) {
        s32 avail = 0;
        u8 ready = 0;

        if (screen->worldId >= 0) {
            PlayerDetailsRank *game = ((void *(*)(void *, s32))mp_game_get_info)(lobby->games, screen->worldId);
            if (game != 0) {
                u8 settings[0x1E0];
                PlayerDetailsClanIdData *channel = lobby->clan;
                s32 skill;
                s32 room;

                mp_game_settings_create(settings);
                mp_game_settings_unpack(settings, game);
                switch (mp_game_settings_get(settings, 0xC)) {
                case 0:
                    ready = 1;
                    break;
                case 2:
                    ready = (id_006B5498(channel) == mp_game_settings_get(settings, 0xD) || id_006B5498(channel) == mp_game_settings_get(settings, 0xE));
                    break;
                case 1:
                    ready = (id_006B5498(channel) == mp_game_settings_get(settings, 0xD));
                    break;
                }
                skill = mp_game_settings_get(settings, 3);
                room = game->account < game->clanId;
                ok = (skill > 7) ? 0 : (ready != 0);
                ready = room ? ok : 0;
                if (!ready) {
                    avail = mp_player_details_can_follow((PlayerDetailsScreen *)screen);
                }
                mp_game_settings_dispose(settings, 2);
            }
        }
        if (ready) {
            screen->onlineStatus->methods->setEditText(screen->onlineStatus, text_get(0xFAE));
            screen->location->methods->setEditText(screen->location, text_get(0xFB0));
            screen->follow->methods->changeState(screen->follow, 3, 0);
            screen->message->methods->changeState(screen->message, 2, 0);
        } else {
            screen->onlineStatus->methods->setEditText(screen->onlineStatus, text_get(0xFAE));
            screen->location->methods->setEditText(screen->location, text_get(0xFB1));
            screen->follow->methods->changeState(screen->follow, avail ? 3 : 2, 0);
            screen->message->methods->changeState(screen->message, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_006B5498 */

/* localdecomp:start func_L39_006B5D00 */
typedef struct PlayerDetailsAccountIdData {
    u8 pad0[0x1C];
    s32 accountId;
} PlayerDetailsAccountIdData;

typedef struct PlayerDetailsBuddyPage {
    s32 header;
    s32 count;
    PlayerDetailsAccountIdData **entries;
} PlayerDetailsBuddyPage;

typedef struct PlayerDetailsBuddyList {
    u8 active;
    u8 pad1[3];
    s32 currentGroup;
    u8 pending;
    u8 pad9[7];
    s32 revision;
    u8 pad14[0x14];
    PlayerDetailsBuddyPage items[1];
} PlayerDetailsBuddyList;

typedef struct PlayerDetailsActiveRef {
    u8 active;
} PlayerDetailsActiveRef;

typedef struct PlayerDetailsWidget17 PlayerDetailsWidget17;

typedef struct PlayerDetailsWidgetMethods16 {
    u8 pad0[0x20];
    void (*changeState)(PlayerDetailsWidget17 *, s32, s32);
} PlayerDetailsWidgetMethods16;

struct PlayerDetailsWidget17 {
    u8 pad0[0x60];
    PlayerDetailsWidgetMethods16 *methods;
};

typedef struct PlayerDetailsAddBuddyData {
    u8 pad0[0x120];
    PlayerDetailsWidget17 *addBuddy;
    PlayerDetailsWidget17 *removeBuddy;
    PlayerDetailsWidget17 *ignore;
    u8 pad12C[0x2A8 - 0x12C];
    s32 accountId;
    u8 pad2AC[0x2D9 - 0x2AC];
    u8 requestBuddies;
    u8 isBuddy;
    u8 pad2DB;
    s32 buddyRevision;
    u8 pad2E0;
    u8 isIgnored;
} PlayerDetailsAddBuddyData;

typedef struct PlayerDetailsAccountData19 {
    u8 pad0[0x30];
    s32 *account;
    PlayerDetailsBuddyList *buddies;
} PlayerDetailsAccountData19;

__asm__(".extern D_L39_0024D760, 16");
extern struct PlayerDetailsAccountData23 *mp_lobby_context;
extern s32 mp_buddies_request(void *);

/* mp_player_details_refresh_buddy: (screen) Check the latest buddy list for the target and
 * update the add and remove actions. */
void mp_player_details_refresh_buddy(PlayerDetailsAddBuddyData *screen) {
    PlayerDetailsAccountData19 *lobby = (PlayerDetailsAccountData19 *)mp_lobby_context;
    PlayerDetailsBuddyList *buddies = lobby->buddies;
    PlayerDetailsBuddyPage *group;
    PlayerDetailsActiveRef ready;
    u8 found;
    s32 i;

    if (screen->requestBuddies != 0) {
        if (buddies->pending == 0) {
            mp_buddies_request(buddies);
            screen->requestBuddies = 0;
        }
    }
    if (buddies->revision != screen->buddyRevision) {
        screen->buddyRevision = buddies->revision;
        ready.active = 0;
        group = 0;
        if (buddies->active != 0 && buddies->currentGroup >= 0) {
            group = &buddies->items[buddies->currentGroup];
        }
        if (group != 0) {
            if (buddies->pending == 0) {
                ready.active = 1;
            }
        }
        if (!ready.active || *lobby->account == screen->accountId) {
            screen->addBuddy->methods->changeState(screen->addBuddy, 2, 0);
            screen->removeBuddy->methods->changeState(screen->removeBuddy, 0, 0);
            return;
        }
        found = 0;
        group = 0;
        if (buddies->active != 0 && buddies->currentGroup >= 0) {
            group = &buddies->items[buddies->currentGroup];
        }
        if (group != 0) {
            for (i = 0; i < group->count; i++) {
                if (group->entries[i]->accountId == screen->accountId) {
                    found = 1;
                    break;
                }
            }
        }
        screen->isBuddy = found;
        if (screen->isBuddy) {
            screen->addBuddy->methods->changeState(screen->addBuddy, 0, 0);
            screen->removeBuddy->methods->changeState(screen->removeBuddy, 3, 0);
        } else {
            screen->addBuddy->methods->changeState(screen->addBuddy, screen->isIgnored ? 2 : 3, 0);
            screen->removeBuddy->methods->changeState(screen->removeBuddy, 0, 0);
        }
        if (screen->isIgnored == 0) {
            screen->ignore->methods->changeState(screen->ignore, screen->isBuddy ? 2 : 3, 0);
        }
    }
}
/* localdecomp:end func_L39_006B5D00 */

/* localdecomp:start func_L39_006B5F20 */
typedef struct PlayerDetailsAccountIdData20 {
    u8 pad0[0x1C];
    s32 accountId;
} PlayerDetailsAccountIdData20;

typedef struct PlayerDetailsIgnorePage {
    s32 header;
    s32 count;
    PlayerDetailsAccountIdData20 **entries;
} PlayerDetailsIgnorePage;

typedef struct PlayerDetailsIgnoreList {
    u8 active;
    u8 pad1[3];
    s32 currentGroup;
    u8 pending;
    u8 pad9[7];
    s32 revision;
    u8 pad14[0x14];
    PlayerDetailsIgnorePage items[1];
} PlayerDetailsIgnoreList;

typedef struct PlayerDetailsAccountData23 {
    u8 pad0[0x30];
    s32 *account;
    u8 pad34[0xC];
    PlayerDetailsIgnoreList *ignored;
} PlayerDetailsAccountData23;

/* The flag below lives in a byte-wide register in retail (it is zero-extended before its test and
 * set by a branch, not by sltiu); a plain u8 or s32 local is widened and folds to sltiu. */
typedef struct PlayerDetailsActiveRef24 {
    u8 active;
} PlayerDetailsActiveRef24;

typedef struct PlayerDetailsWidget26 PlayerDetailsWidget26;

typedef struct PlayerDetailsWidgetMethods25 {
    u8 pad0[0x20];
    void (*changeState)(PlayerDetailsWidget26 *, s32, s32);
} PlayerDetailsWidgetMethods25;

struct PlayerDetailsWidget26 {
    u8 pad0[0x60];
    PlayerDetailsWidgetMethods25 *methods;
};

typedef struct PlayerDetailsMessageData {
    u8 pad0[0x11C];
    PlayerDetailsWidget26 *message;
    PlayerDetailsWidget26 *addBuddy;
    u8 pad124[4];
    PlayerDetailsWidget26 *ignore;
    PlayerDetailsWidget26 *unignore;
    u8 pad130[0x2A8 - 0x130];
    s32 accountId;
    u8 pad2AC[0x2DA - 0x2AC];
    u8 isBuddy;
    u8 pad2DB[5];
    u8 requestIgnore;
    u8 isIgnored;
    u8 pad2E2[2];
    s32 ignoreRevision;
} PlayerDetailsMessageData;

__asm__(".extern D_L39_0024D760, 16");
extern PlayerDetailsAccountData23 *mp_lobby_context;
extern void mp_ignore_request(PlayerDetailsIgnoreList *);

/* mp_player_details_refresh_ignore: (screen) Update ignore membership and disable conflicting
 * buddy actions. */
void mp_player_details_refresh_ignore(PlayerDetailsMessageData *screen) {
    PlayerDetailsAccountData23 *lobby = mp_lobby_context;
    PlayerDetailsIgnoreList *ignored = lobby->ignored;
    PlayerDetailsIgnorePage *group;
    PlayerDetailsActiveRef24 ready;
    u8 found;
    s32 i;

    if (screen->requestIgnore != 0) {
        if (ignored->pending == 0) {
            mp_ignore_request(ignored);
            screen->requestIgnore = 0;
        }
    }
    if (ignored->revision != screen->ignoreRevision) {
        screen->ignoreRevision = ignored->revision;
        ready.active = 0;
        group = 0;
        if (ignored->active != 0 && ignored->currentGroup >= 0) {
            group = &ignored->items[ignored->currentGroup];
        }
        if (group != 0) {
            if (ignored->pending == 0) {
                ready.active = 1;
            }
        }
        if (!ready.active || *lobby->account == screen->accountId) {
            screen->ignore->methods->changeState(screen->ignore, 2, 0);
            screen->unignore->methods->changeState(screen->unignore, 0, 0);
            return;
        }
        found = 0;
        group = 0;
        if (ignored->active != 0 && ignored->currentGroup >= 0) {
            group = &ignored->items[ignored->currentGroup];
        }
        if (group != 0) {
            for (i = 0; i < group->count; i++) {
                if (group->entries[i]->accountId == screen->accountId) {
                    found = 1;
                    break;
                }
            }
        }
        screen->isIgnored = found;
        if (screen->isIgnored) {
            screen->ignore->methods->changeState(screen->ignore, 0, 0);
            screen->unignore->methods->changeState(screen->unignore, 3, 0);
            screen->message->methods->changeState(screen->message, 2, 0);
        } else {
            screen->ignore->methods->changeState(screen->ignore, screen->isBuddy ? 2 : 3, 0);
            screen->unignore->methods->changeState(screen->unignore, 0, 0);
        }
        if (screen->isBuddy == 0) {
            screen->addBuddy->methods->changeState(screen->addBuddy, screen->isIgnored ? 2 : 3, 0);
        }
    }
}
/* localdecomp:end func_L39_006B5F20 */

/* localdecomp:start func_L39_006B6158 */
typedef struct PlayerDetailsAccountIdData28 {
    u8 pad0[0x1C];
    s32 accountId;
} PlayerDetailsAccountIdData28;

typedef struct PlayerDetailsClanPage {
    s32 header;
    s32 count;
    PlayerDetailsAccountIdData28 **entries;
} PlayerDetailsClanPage;

typedef struct PlayerDetailsClanList {
    u8 active;
    u8 pad1[3];
    s32 currentGroup;
    u8 pending;
    u8 pad9[7];
    s32 revision;
    u8 pad14[4];
    PlayerDetailsClanPage items[1];
} PlayerDetailsClanList;

typedef struct PlayerDetailsClanIdData31 {
    s32 clanId;
    u8 pad4[0x3B4 - 4];
    PlayerDetailsClanList members;
    u8 pad3D8[0x424 - 0x3D8];
    PlayerDetailsClanList invitations;
} PlayerDetailsClanIdData31;

typedef struct PlayerDetailsClanData32 {
    u8 pad0[0x38];
    PlayerDetailsClanIdData31 *clan;
} PlayerDetailsClanData32;

typedef struct PlayerDetailsActiveRef33 {
    u8 active;
} PlayerDetailsActiveRef33;

typedef struct PlayerDetailsScreen34 {
    u8 pad0[0x2A8];
    s32 accountId;
    u8 pad2AC[0x2D8 - 0x2AC];
    u8 clanPending;
    u8 pad2D9[0x2E8 - 0x2D9];
    u8 requestClan;
    u8 pad2E9;
    u8 isMember;
    u8 invited;
    s32 invitationRevision;
    s32 memberRevision;
} PlayerDetailsScreen34;

struct PlayerDetailsAccountData23;
__asm__(".extern D_L39_0024D760, 16");
extern struct PlayerDetailsAccountData23 *mp_lobby_context;
extern void mp_clan_request_sent_invites(PlayerDetailsClanIdData31 *);
extern void mp_clan_request_members(PlayerDetailsClanIdData31 *);

/* mp_player_details_refresh_clan: (screen) Compare the account with both the invitation and
 * membership lists after their revisions change. */
void mp_player_details_refresh_clan(PlayerDetailsScreen34 *screen) {
    PlayerDetailsClanIdData31 *clan = ((PlayerDetailsClanData32 *)mp_lobby_context)->clan;
    PlayerDetailsClanPage *invitations;
    PlayerDetailsClanPage *members;
    PlayerDetailsActiveRef33 ready;
    u8 invited;
    u8 member;
    s32 i;
    s32 accountId;

    if (screen->requestClan != 0) {
        if (clan->clanId >= 0 && clan->invitations.pending == 0 && clan->members.pending == 0) {
            mp_clan_request_sent_invites(clan);
            mp_clan_request_members(clan);
            screen->requestClan = 0;
        }
    }
    if (clan->invitations.revision != screen->invitationRevision || clan->members.revision != screen->memberRevision) {
        ready.active = 0;
        invitations = 0;
        if (clan->members.active != 0 && clan->members.currentGroup >= 0) {
            invitations = &clan->members.items[clan->members.currentGroup];
        }
        if (invitations != 0) {
            if (clan->members.pending == 0) {
                ready.active = 1;
            }
        }
        if (!ready.active) {
            return;
        }
        ready.active = 0;
        invitations = 0;
        if (clan->invitations.active != 0 && clan->invitations.currentGroup >= 0) {
            invitations = &clan->invitations.items[clan->invitations.currentGroup];
        }
        if (invitations != 0) {
            if (clan->invitations.pending == 0) {
                ready.active = 1;
            }
        }
        if (ready.active) {
            invited = 0;
            screen->invitationRevision = clan->invitations.revision;
            accountId = screen->accountId;
            screen->memberRevision = clan->members.revision;
            invitations = 0;
            if (clan->invitations.active != 0 && clan->invitations.currentGroup >= 0) {
                invitations = &clan->invitations.items[clan->invitations.currentGroup];
            }
            if (invitations != 0) {
                for (i = 0; i < invitations->count; i++) {
                    if (invitations->entries[i]->accountId == accountId) {
                        invited = 1;
                        break;
                    }
                }
            }
            screen->invited = invited;
            member = 0;
            accountId = screen->accountId;
            members = 0;
            if (clan->members.active != 0 && clan->members.currentGroup >= 0) {
                members = &clan->members.items[clan->members.currentGroup];
            }
            if (members != 0) {
                for (i = 0; i < members->count; i++) {
                    if (members->entries[i]->accountId == accountId) {
                        member = 1;
                        break;
                    }
                }
            }
            screen->isMember = member;
            screen->clanPending = 0;
        }
    }
}
/* localdecomp:end func_L39_006B6158 */

LINKER_REMNANT("asm/levels", func_L39_006B6388);
