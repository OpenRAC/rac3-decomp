#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0069AEF0 */
typedef struct {
    char name[0x12];
    char cityText[8];
    char rematchText[0x126];
    char password[0x20];
    s32 applicationId;
    s32 maxPlayers;
    s32 minPlayers;
    s32 packedFields[6];
    s32 reservedA;
    s32 reservedB;
} CreateListing;

typedef struct {
    u8 pad[0x1E0];
} CreateSettings;

typedef struct CreateWidget CreateWidget;
typedef struct {
    u8 pad0[0x64];
    s32 (*isChecked)(CreateWidget *);
    u8 pad68[0x8C - 0x68];
    s32 (*getSelection)(CreateWidget *);
    u8 pad90[0xAC - 0x90];
    s32 (*getNumber)(CreateWidget *);
} CreateWidgetMethods;
struct CreateWidget {
    u8 pad[0x60];
    CreateWidgetMethods *methods;
};

typedef struct {
    u8 pad0[0x114];
    CreateWidget *map;
    u8 pad118[4];
    CreateWidget *capacity;
    CreateWidget *reservedA;
    CreateWidget *reservedB;
    CreateWidget *localPlayers;
    u8 pad12C[4];
    CreateWidget *usePassword;
    u8 *password;
    u8 pad138[0x2A8 - 0x138];
    u32 source;
    s32 mode;
    u8 pad2B0[4];
    s32 noVehicles;
    s32 teams;
    s32 option22;
    s32 style;
    s32 option25;
    s32 option28;
    s32 option27;
    s32 names;
    u8 weapons[8];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    s32 nodes;
    s32 challenge;
    s32 otherClanId;
    s32 opponent;
    u8 pad2F8[8];
    s32 rematch;
    char gameName[0x80];
    u8 settings[1];
} CreateScreen;

typedef struct {
    u8 pad0[0x28];
    s32 cityCode;
} CreateCityCodeData;

typedef struct {
    u8 pad0[0x30];
    CreateCityCodeData *account;
    u8 pad34[4];
    s32 *clan;
    s32 game;
    u8 pad40[0xC];
    s32 *channels;
} CreateAccountData;

typedef struct {
    u8 pad0[0x2AC];
    s32 challenge;
    s32 opponent;
    u8 rematch;
} CreateStaging;

typedef struct {
    u8 pad0[0xE8];
    CreateStaging *staging;
    u8 padEC[0x284 - 0xEC];
    s32 nextScreen;
} CreateMenuStack;

typedef struct {
    u8 pad0[0xD0];
    s16 teams[1];
} CreateTeamTable;

extern CreateAccountData *mp_lobby_context;
extern CreateMenuStack *mp_menu_manager;
typedef struct {
    CreateTeamTable *match;
    u8 pad4[4];
    u8 vehicleA;
    u8 vehicleB;
    u8 vehicleC;
    u8 vehicleD;
    u8 padC[3];
    u8 nodes;
    u8 mapFlag;
    u8 pad11[3];
    u8 option25;
    u8 pad15;
    u8 style;
    u8 killLimit;
    u8 captureLimit;
    u8 weaponMask;
    u8 names;
    u8 option28;
    u8 option27;
    u8 teamPlay;
} CreateOptions;
extern CreateOptions mp_match_settings_ptr __attribute__((section(".sdata")));
extern s32 *mp_local_player_count;
extern char mp_hex8_format[];
extern char mp_hex8_pair_format[];
extern char mp_create_empty_text[];
extern char mp_string_pair_format[];
extern char mp_clan_game_name_prefix[];
extern char mp_rematch_count_format[];
extern char D_L39_00248270[];
extern char mp_guest_name_truncated_format[];

typedef struct {
    u8 pad0[0xAA];
    u8 splitScreen;
    u8 padAB[0x17C - 0xAB];
    s32 gameFlag;
} CreateSplitScreenData;
extern CreateSplitScreenData mp_network_state;

extern s32 medius_get_application_id(void);
extern s32 mp_sscanf(char *, char *, ...);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 mp_strcpy(char *, char *);
extern u32 mp_strlen(char *);
extern void net_request_player_report(void);
extern char *text_get(s32);
extern void mp_game_settings_create(void *);
extern u8 *mp_channel_get_info(s32 *, s32);
extern s32 mp_game_settings_get(void *, s32);
extern void mp_game_settings_set(void *, s32, s32);
extern void mp_clan_refresh(s32 *, s32);
extern s32 mp_menu_message_box(void *, char *, char *, s32, f32, s32);
extern void mp_game_settings_pack(void *, void *);
extern s32 mp_channel_join_challenge(s32 *, s32, s32, s32 *);
extern s32 mp_game_create(s32, void *, s32, s32);
extern s32 mp_channel_join_game_chat(s32 *, s32 *);
extern void mp_room_slot_update(s32, s32, char *, s32, s32, s32, s32);

/* mp_create_submit: (screen) Pack the listing and join the clan channel if needed. Return
 * success after hosting and adding local guests. Leave the temporary channel on failure. */
s32 mp_create_submit(CreateScreen *screen) {
    CreateListing listing;
    CreateSettings settings;
    char guestName[0x20];
    s32 cityNumber, cityDetail;
    s32 firstClan, secondClan;
    s32 joinResult;
    s32 leaveResult;
    s32 game;
    s32 maxPlayers;
    s32 mapNumber;
    s32 localPlayers;
    s32 cityCode;
    s32 mode;
    s32 ok;
    CreateMenuStack *manager;
    s32 i;
    u8 *channel;
    u8 weaponMask;
    s32 *clan;
    s32 *channels;
    s32 worldId;
    s32 clanId;
    CreateStaging *staging;
    s32 challenge, opponent;
    s32 appId;

    game = mp_lobby_context->game;
    appId = medius_get_application_id();
    listing.maxPlayers = 8;
    listing.applicationId = appId;
    listing.minPlayers = 1;
    listing.packedFields[0] = 0;
    listing.packedFields[1] = 0;
    listing.packedFields[2] = 0;
    listing.packedFields[3] = 0;
    listing.packedFields[4] = 0;
    listing.packedFields[5] = 0;
    listing.reservedA = 0;
    listing.reservedB = 0;
    listing.name[0] = 0;
    listing.password[0] = 0;
    mp_game_settings_create(&settings);
    maxPlayers = screen->capacity->methods->getNumber(screen->capacity);
    mapNumber = screen->map->methods->getSelection(screen->map) + 1;
    localPlayers = screen->localPlayers->methods->getNumber(screen->localPlayers);
    cityCode = mp_lobby_context->account->cityCode;
    channels = mp_lobby_context->channels;
    worldId = *channels;
    if (screen->source == 1) {
        channel = mp_channel_get_info(channels, worldId);
        if (channel != 0) {
            u8 *tag = channel + 0x1C;
            s32 *numberOut = &cityNumber;
            s32 *detailOut = &cityDetail;
            s32 kind = 8;
            if (tag[0] == 'C') {
                if (tag[1] == 'Y') {
                    kind = 1;
                    mp_sscanf((char *)channel + 0x1E, mp_hex8_format, numberOut, detailOut);
                } else if (tag[1] == 'R') {
                    kind = 4;
                    mp_sscanf((char *)channel + 0x1E, mp_hex8_format, numberOut, detailOut);
                } else if (tag[1] == 'C') {
                    kind = 2;
                    mp_sscanf((char *)channel + 0x1E, mp_hex8_pair_format, numberOut, detailOut);
                }
            } else if (tag[0] == 'H') {
                kind = 6;
                mp_sscanf((char *)channel + 0x1E, mp_hex8_format, numberOut, detailOut);
            }
            if (kind == 1) {
                cityCode = cityNumber + 40;
            }
            if (cityCode == 0 || cityCode == 99) {
                cityCode = 40;
            }
        }
    }
    mode = 0;
    if (screen->source == 3) {
        mode = 2;
    } else if (screen->source == 2) {
        mode = 1;
    } else if (screen->source >= 2) {
        /* A rematch keeps the original rules and clan ids. */
        if (screen->source == 4) {
            mode = mp_game_settings_get(screen->settings, 0xC);
        }
    }
    mp_network_state.gameFlag = 0;
    listing.reservedA = screen->reservedA->methods->getNumber(screen->reservedA);
    listing.reservedB = screen->reservedB->methods->getNumber(screen->reservedB);
    if (mode == 2) {
        mp_sprintf(listing.name, mp_string_pair_format, mp_clan_game_name_prefix, screen->gameName);
    } else {
        mp_strcpy(listing.name, screen->gameName);
    }
    {
        s32 len;
        for (len = mp_strlen(listing.name); len < 0x12; len++) {
            listing.name[len] = ' ';
        }
    }
    mp_sprintf(listing.cityText, mp_hex8_format, cityCode);
    mp_sprintf(listing.rematchText, mp_rematch_count_format, screen->rematch);
    if (screen->usePassword->methods->isChecked(screen->usePassword)) {
        mp_strcpy(listing.password, (char *)screen->password + 0x14);
    } else {
        listing.password[0] = 0;
    }
    if (mapNumber >= 7) {
        mp_match_settings_ptr.mapFlag = 0;
    }
    /* The match pointer is followed by option bytes starting at `mp_match_option_bytes`. */
    mp_match_settings_ptr.nodes = screen->nodes;
    screen->teams = screen->source == 3 ? 1 : screen->teams;
    if (screen->noVehicles == 0) {
        mp_match_settings_ptr.vehicleA = 1;
        mp_match_settings_ptr.vehicleB = 1;
        mp_match_settings_ptr.vehicleC = 1;
        mp_match_settings_ptr.vehicleD = 1;
    } else {
        mp_match_settings_ptr.vehicleA = 0;
        mp_match_settings_ptr.vehicleB = 0;
        mp_match_settings_ptr.vehicleC = 0;
        mp_match_settings_ptr.vehicleD = 0;
    }
    mp_match_settings_ptr.style = 0;
    if (screen->style == 1) {
        mp_match_settings_ptr.style = 1;
    }
    mp_match_settings_ptr.killLimit = screen->killLimit;
    mp_match_settings_ptr.captureLimit = screen->captureLimit;
    if (screen->mode == 2) {
        mp_match_settings_ptr.option25 = 0;
    } else {
        mp_match_settings_ptr.option25 = screen->option25;
    }
    mp_match_settings_ptr.names = screen->names;
    mp_match_settings_ptr.option28 = screen->option28;
    mp_match_settings_ptr.option27 = screen->option27;
    mp_match_settings_ptr.teamPlay = screen->teams == 1;
    weaponMask = 0;
    {
        s32 bit;
        for (bit = 0; bit < 8; bit++) {
            if (screen->weapons[bit]) {
                weaponMask |= 1 << bit;
            }
        }
    }
    mp_match_settings_ptr.weaponMask = weaponMask;
    ok = 1;
    mp_game_settings_set(&settings, 1, maxPlayers);
    mp_game_settings_set(&settings, 0x10, mapNumber);
    mp_game_settings_set(&settings, 0xF, screen->timeLimit / 5);
    mp_game_settings_set(&settings, 0x11, screen->mode);
    mp_game_settings_set(&settings, 0x14, screen->teams);
    mp_game_settings_set(&settings, 0x15, screen->killLimit / 5);
    mp_game_settings_set(&settings, 0x16, screen->option22);
    mp_game_settings_set(&settings, 0x18, screen->style);
    mp_game_settings_set(&settings, 0x17, screen->captureLimit);
    mp_game_settings_set(&settings, 0x17, screen->captureLimit);
    mp_game_settings_set(&settings, 0x19, screen->option25);
    mp_game_settings_set(&settings, 0x1A, screen->names);
    mp_game_settings_set(&settings, 0x1B, screen->option27);
    mp_game_settings_set(&settings, 0x1C, screen->option28);
    mp_game_settings_set(&settings, 0x13, screen->noVehicles);
    /* Each bit in the listing means that weapon is unavailable. */
    mp_game_settings_set(&settings, 4, screen->weapons[0] ? 0 : ok);
    mp_game_settings_set(&settings, 5, screen->weapons[1] ? 0 : ok);
    mp_game_settings_set(&settings, 6, screen->weapons[2] ? 0 : ok);
    mp_game_settings_set(&settings, 7, screen->weapons[3] ? 0 : ok);
    mp_game_settings_set(&settings, 8, screen->weapons[4] ? 0 : ok);
    mp_game_settings_set(&settings, 9, screen->weapons[5] ? 0 : ok);
    mp_game_settings_set(&settings, 0xA, screen->weapons[6] ? 0 : ok);
    mp_game_settings_set(&settings, 0xB, screen->weapons[7] ? 0 : ok);
    if (screen->source == 4) {
        s32 ruleSet = mp_game_settings_get(screen->settings, 0xC);
        s32 firstId = mp_game_settings_get(screen->settings, 0xD);
        s32 secondId = mp_game_settings_get(screen->settings, 0xE);
        mp_game_settings_set(&settings, 0xC, ruleSet);
        mp_game_settings_set(&settings, 0xD, firstId);
        mp_game_settings_set(&settings, 0xE, secondId);
        mp_menu_manager->staging->rematch = 1;
    } else {
        switch (mode) {
        case 0:
            mp_game_settings_set(&settings, 0xD, cityCode);
            break;
        case 1:
            clan = mp_lobby_context->clan;
            mp_clan_refresh(clan, 0);
            if (*clan == -1) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x116F), mp_create_empty_text, 4, 0.6f, 0);
                mp_menu_manager->nextScreen = 0x19;
            } else {
                mp_game_settings_set(&settings, 0xD, *clan);
            }
            break;
        case 2:
            clan = mp_lobby_context->clan;
            mp_clan_refresh(clan, 0);
            clanId = *clan;
            if (clanId == -1) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x116F), mp_create_empty_text, 4, 0.6f, 0);
                mp_menu_manager->nextScreen = 0x19;
            } else if (clanId < screen->otherClanId) {
                mp_game_settings_set(&settings, 0xD, clanId);
                mp_game_settings_set(&settings, 0xE, screen->otherClanId);
            } else {
                mp_game_settings_set(&settings, 0xD, screen->otherClanId);
                mp_game_settings_set(&settings, 0xE, clanId);
            }
            challenge = screen->challenge;
            opponent = screen->opponent;
            staging = mp_menu_manager->staging;
            staging->challenge = challenge;
            staging->opponent = opponent;
            break;
        }
    }
    mp_game_settings_set(&settings, 0xC, mode);
    ok = 1;
    mp_game_settings_set(&settings, 2, *mp_lobby_context->channels);
    mp_game_settings_pack(&settings, &listing);
    if (screen->source == 3) {
        firstClan = mp_game_settings_get(&settings, 0xD);
        secondClan = mp_game_settings_get(&settings, 0xE);
        ok = mp_channel_join_challenge(mp_lobby_context->channels, firstClan, secondClan, &joinResult);
    }
    if (ok) {
        ok = mp_game_create(game, &listing, localPlayers, 0);
        if (!ok) {
            if (screen->source == 3) {
                mp_channel_join_game_chat(mp_lobby_context->channels, &leaveResult);
            }
        } else {
            for (i = 1; i < localPlayers; i++) {
                char *hostName = (char *)mp_lobby_context->account + 4;
                if (mp_strlen(hostName) < 10) {
                    mp_sprintf(guestName, D_L39_00248270, hostName, i + 1);
                } else {
                    mp_sprintf(guestName, mp_guest_name_truncated_format, hostName, i + 1);
                }
                mp_room_slot_update(game, i, guestName, 0, mp_match_settings_ptr.match->teams[i], 0, 0);
            }
            *mp_local_player_count = localPlayers;
            mp_network_state.splitScreen = localPlayers >= 2;
            net_request_player_report();
        }
    }
    mp_game_settings_dispose(&settings, 2);
    return ok;
}
/* localdecomp:end func_L39_0069AEF0 */
