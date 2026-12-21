#include "common.h"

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

extern CreateAccountData *D_L39_0024D760;
extern CreateMenuStack *D_L39_00247914;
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
extern CreateOptions D_L39_00241640 __attribute__((section(".sdata")));
extern s32 *D_L39_00241120;
extern char D_L39_002480E0[];
extern char D_L39_002480E8[];
extern char D_L39_00248138[];
extern char D_L39_00248258[];
extern char D_L39_00248260[];
extern char D_L39_00248268[];
extern char D_L39_00248270[];
extern char D_L39_00248278[];

typedef struct {
    u8 pad0[0xAA];
    u8 splitScreen;
    u8 padAB[0x17C - 0xAB];
    s32 gameFlag;
} CreateSplitScreenData;
extern CreateSplitScreenData D_001A5CD0;

extern s32 func_00183BDC(void);
extern s32 func_001200E0(char *, char *, ...);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_001206F4(char *, char *);
extern u32 func_00120884(char *);
extern void func_00196208(void);
extern char *func_00381FF0(s32);
extern void func_L39_006CC120(void *);
extern u8 *func_L39_006DB750(s32 *, s32);
extern s32 func_L39_006CC350(void *, s32);
extern void func_L39_006CC340(void *, s32, s32);
extern void func_L39_006CEA18(s32 *, s32);
extern s32 func_L39_006872E8(void *, char *, char *, s32, f32, s32);
extern void func_L39_006CC360(void *, void *);
extern s32 func_L39_006DC228(s32 *, s32, s32, s32 *);
extern s32 func_L39_006D3A30(s32, void *, s32, s32);
extern s32 func_L39_006DC3D0(s32 *, s32 *);
extern void func_L39_006D4ED8(s32, s32, char *, s32, s32, s32, s32);

/* mp_create_submit: (screen) Pack the listing and join the clan channel if needed. Return
 * success after hosting and adding local guests. Leave the temporary channel on failure. */
s32 func_L39_0069AEF0(CreateScreen *screen) {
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

    game = D_L39_0024D760->game;
    appId = func_00183BDC();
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
    func_L39_006CC120(&settings);
    maxPlayers = screen->capacity->methods->getNumber(screen->capacity);
    mapNumber = screen->map->methods->getSelection(screen->map) + 1;
    localPlayers = screen->localPlayers->methods->getNumber(screen->localPlayers);
    cityCode = D_L39_0024D760->account->cityCode;
    channels = D_L39_0024D760->channels;
    worldId = *channels;
    if (screen->source == 1) {
        channel = func_L39_006DB750(channels, worldId);
        if (channel != 0) {
            u8 *tag = channel + 0x1C;
            s32 *numberOut = &cityNumber;
            s32 *detailOut = &cityDetail;
            s32 kind = 8;
            if (tag[0] == 'C') {
                if (tag[1] == 'Y') {
                    kind = 1;
                    func_001200E0((char *)channel + 0x1E, D_L39_002480E0, numberOut, detailOut);
                } else if (tag[1] == 'R') {
                    kind = 4;
                    func_001200E0((char *)channel + 0x1E, D_L39_002480E0, numberOut, detailOut);
                } else if (tag[1] == 'C') {
                    kind = 2;
                    func_001200E0((char *)channel + 0x1E, D_L39_002480E8, numberOut, detailOut);
                }
            } else if (tag[0] == 'H') {
                kind = 6;
                func_001200E0((char *)channel + 0x1E, D_L39_002480E0, numberOut, detailOut);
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
            mode = func_L39_006CC350(screen->settings, 0xC);
        }
    }
    D_001A5CD0.gameFlag = 0;
    listing.reservedA = screen->reservedA->methods->getNumber(screen->reservedA);
    listing.reservedB = screen->reservedB->methods->getNumber(screen->reservedB);
    if (mode == 2) {
        func_00120048(listing.name, D_L39_00248258, D_L39_00248260, screen->gameName);
    } else {
        func_001206F4(listing.name, screen->gameName);
    }
    {
        s32 len;
        for (len = func_00120884(listing.name); len < 0x12; len++) {
            listing.name[len] = ' ';
        }
    }
    func_00120048(listing.cityText, D_L39_002480E0, cityCode);
    func_00120048(listing.rematchText, D_L39_00248268, screen->rematch);
    if (screen->usePassword->methods->isChecked(screen->usePassword)) {
        func_001206F4(listing.password, (char *)screen->password + 0x14);
    } else {
        listing.password[0] = 0;
    }
    if (mapNumber >= 7) {
        D_L39_00241640.mapFlag = 0;
    }
    /* The match pointer is followed by option bytes starting at D_L39_00241648. */
    D_L39_00241640.nodes = screen->nodes;
    screen->teams = screen->source == 3 ? 1 : screen->teams;
    if (screen->noVehicles == 0) {
        D_L39_00241640.vehicleA = 1;
        D_L39_00241640.vehicleB = 1;
        D_L39_00241640.vehicleC = 1;
        D_L39_00241640.vehicleD = 1;
    } else {
        D_L39_00241640.vehicleA = 0;
        D_L39_00241640.vehicleB = 0;
        D_L39_00241640.vehicleC = 0;
        D_L39_00241640.vehicleD = 0;
    }
    D_L39_00241640.style = 0;
    if (screen->style == 1) {
        D_L39_00241640.style = 1;
    }
    D_L39_00241640.killLimit = screen->killLimit;
    D_L39_00241640.captureLimit = screen->captureLimit;
    if (screen->mode == 2) {
        D_L39_00241640.option25 = 0;
    } else {
        D_L39_00241640.option25 = screen->option25;
    }
    D_L39_00241640.names = screen->names;
    D_L39_00241640.option28 = screen->option28;
    D_L39_00241640.option27 = screen->option27;
    D_L39_00241640.teamPlay = screen->teams == 1;
    weaponMask = 0;
    {
        s32 bit;
        for (bit = 0; bit < 8; bit++) {
            if (screen->weapons[bit]) {
                weaponMask |= 1 << bit;
            }
        }
    }
    D_L39_00241640.weaponMask = weaponMask;
    ok = 1;
    func_L39_006CC340(&settings, 1, maxPlayers);
    func_L39_006CC340(&settings, 0x10, mapNumber);
    func_L39_006CC340(&settings, 0xF, screen->timeLimit / 5);
    func_L39_006CC340(&settings, 0x11, screen->mode);
    func_L39_006CC340(&settings, 0x14, screen->teams);
    func_L39_006CC340(&settings, 0x15, screen->killLimit / 5);
    func_L39_006CC340(&settings, 0x16, screen->option22);
    func_L39_006CC340(&settings, 0x18, screen->style);
    func_L39_006CC340(&settings, 0x17, screen->captureLimit);
    func_L39_006CC340(&settings, 0x17, screen->captureLimit);
    func_L39_006CC340(&settings, 0x19, screen->option25);
    func_L39_006CC340(&settings, 0x1A, screen->names);
    func_L39_006CC340(&settings, 0x1B, screen->option27);
    func_L39_006CC340(&settings, 0x1C, screen->option28);
    func_L39_006CC340(&settings, 0x13, screen->noVehicles);
    /* Each bit in the listing means that weapon is unavailable. */
    func_L39_006CC340(&settings, 4, screen->weapons[0] ? 0 : ok);
    func_L39_006CC340(&settings, 5, screen->weapons[1] ? 0 : ok);
    func_L39_006CC340(&settings, 6, screen->weapons[2] ? 0 : ok);
    func_L39_006CC340(&settings, 7, screen->weapons[3] ? 0 : ok);
    func_L39_006CC340(&settings, 8, screen->weapons[4] ? 0 : ok);
    func_L39_006CC340(&settings, 9, screen->weapons[5] ? 0 : ok);
    func_L39_006CC340(&settings, 0xA, screen->weapons[6] ? 0 : ok);
    func_L39_006CC340(&settings, 0xB, screen->weapons[7] ? 0 : ok);
    if (screen->source == 4) {
        s32 ruleSet = func_L39_006CC350(screen->settings, 0xC);
        s32 firstId = func_L39_006CC350(screen->settings, 0xD);
        s32 secondId = func_L39_006CC350(screen->settings, 0xE);
        func_L39_006CC340(&settings, 0xC, ruleSet);
        func_L39_006CC340(&settings, 0xD, firstId);
        func_L39_006CC340(&settings, 0xE, secondId);
        D_L39_00247914->staging->rematch = 1;
    } else {
        switch (mode) {
        case 0:
            func_L39_006CC340(&settings, 0xD, cityCode);
            break;
        case 1:
            clan = D_L39_0024D760->clan;
            func_L39_006CEA18(clan, 0);
            if (*clan == -1) {
                manager = D_L39_00247914;
                func_L39_006872E8(manager, func_00381FF0(0x116F), D_L39_00248138, 4, 0.6f, 0);
                D_L39_00247914->nextScreen = 0x19;
            } else {
                func_L39_006CC340(&settings, 0xD, *clan);
            }
            break;
        case 2:
            clan = D_L39_0024D760->clan;
            func_L39_006CEA18(clan, 0);
            clanId = *clan;
            if (clanId == -1) {
                manager = D_L39_00247914;
                func_L39_006872E8(manager, func_00381FF0(0x116F), D_L39_00248138, 4, 0.6f, 0);
                D_L39_00247914->nextScreen = 0x19;
            } else if (clanId < screen->otherClanId) {
                func_L39_006CC340(&settings, 0xD, clanId);
                func_L39_006CC340(&settings, 0xE, screen->otherClanId);
            } else {
                func_L39_006CC340(&settings, 0xD, screen->otherClanId);
                func_L39_006CC340(&settings, 0xE, clanId);
            }
            challenge = screen->challenge;
            opponent = screen->opponent;
            staging = D_L39_00247914->staging;
            staging->challenge = challenge;
            staging->opponent = opponent;
            break;
        }
    }
    func_L39_006CC340(&settings, 0xC, mode);
    ok = 1;
    func_L39_006CC340(&settings, 2, *D_L39_0024D760->channels);
    func_L39_006CC360(&settings, &listing);
    if (screen->source == 3) {
        firstClan = func_L39_006CC350(&settings, 0xD);
        secondClan = func_L39_006CC350(&settings, 0xE);
        ok = func_L39_006DC228(D_L39_0024D760->channels, firstClan, secondClan, &joinResult);
    }
    if (ok) {
        ok = func_L39_006D3A30(game, &listing, localPlayers, 0);
        if (!ok) {
            if (screen->source == 3) {
                func_L39_006DC3D0(D_L39_0024D760->channels, &leaveResult);
            }
        } else {
            for (i = 1; i < localPlayers; i++) {
                char *hostName = (char *)D_L39_0024D760->account + 4;
                if (func_00120884(hostName) < 10) {
                    func_00120048(guestName, D_L39_00248270, hostName, i + 1);
                } else {
                    func_00120048(guestName, D_L39_00248278, hostName, i + 1);
                }
                func_L39_006D4ED8(game, i, guestName, 0, D_L39_00241640.match->teams[i], 0, 0);
            }
            *D_L39_00241120 = localPlayers;
            D_001A5CD0.splitScreen = localPlayers >= 2;
            func_00196208();
        }
    }
    func_L39_006CC158(&settings, 2);
    return ok;
}
/* localdecomp:end func_L39_0069AEF0 */
