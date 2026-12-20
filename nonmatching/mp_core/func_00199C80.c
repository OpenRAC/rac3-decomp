/* Near miss of func_00199C80 (src/mp_core/199C80.c), flags -O2 -G8 -fopt-stack
   -mno-check-zero-division (the file's line): 245 diff (tools/check.py --target mp_core).
   The code and the stack frame are the original's (0x240 bytes, the settings at sp+0x10
   shared with the lobby message, the same calls, branches and stores); what differs is
   the register choice in the slot loop, and its knock-on scheduling: the original keeps
   &settings.names (sp+0x10) in $s5 for the loop and the offline copy, and builds the
   -1 of the empty slots in a temporary each time, where this keeps -1 in $s4 for the
   whole loop and computes sp + i * 16 + 0x10 for each name. A pointer to the settings or
   to the names, separate locals for the settings and the message (0x270 frame), chained
   -1 stores and the .sdata spelling of the other mode globals all give more.
   It creates the game as its host: the settings with the local players in the first
   slots (the first one with its own ratings, the guests with the guest ratings), the
   empty slots, then the network object online (or the local copy at D_002359E0
   offline), the slot counters and the lobby message with func_001998C0 as reply. */
#include "structs/mp_net.h"
#include "structs/mp_dme.h"

/* The local player's session as func_00199C80 reads it (see NetSession in 19A180.c). */
typedef struct {
    u8 pad0[8];
    s32 client;
    s32 localCount;
    u8 pad10[4];
    s32 level;
    s32 team;
    s32 skin;
    u8 pad20[0x34 - 0x20];
    s32 account;
    u8 pad38[0x5E - 0x38];
    char name[16];
    u8 pad6E[0x80 - 0x6E];
    char tag[8];
    f32 rating[4];
    f32 value[4];
    u8 padA8[0x128 - 0xA8];
    s32 time;
    u8 pad12C[4];
    s32 playerCount;
    u8 pad134[4];
    s32 publicSlots;
    s32 privateSlots;
    u8 pad140[0x170 - 0x140];
    s32 offline;
    u8 pad174[0x638 - 0x174];
    s16 mapOption;
} CreateSession;

/* The 22 option bytes of the game, copied in one block as func_0019AE60 does. */
typedef struct {
    s8 first;
    s8 remaining[21];
} CreateOptions __attribute__((aligned(8)));

typedef struct {
    u8 pad00[0xDC];
    f32 guestRatingB;
    f32 maxGuestRatingA;
} CreateRatings;

/* The lobby message that announces the new game. */
typedef struct {
    u8 client;
    u8 flag;
    u8 pad02[0x15 - 2];
    char key[19];
    s32 account;
} CreateRequest;

extern CreateSession D_001A5CD0;
extern MpGameSettings *D_00241640;
extern MpGameSettings D_002359E0;
extern CreateRatings D_001A6950;
extern s8 D_00241648;
extern u8 D_240634[];
extern s32 D_00240628[] __attribute__((section(".sdata")));
extern s32 D_0024062C[];
extern s32 D_00240638[];
extern char D_00241688[];
extern const char D_002416A0[3];
extern char D_2416A8[];

extern s32 func_00197550(s32 mode);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *dest, const char *format, ...);
extern s32 func_00199C48(s32 gameType, s32 teamsEnabled, s32 team, s32 slot);
extern s32 func_0016EC18(s32 *, s32, s32, s32, s32, s32, s32, void *, char *, s32);
extern s32 func_0016ED00(NetObject **, s32);
extern s32 func_0016EF40(s32, s32);
extern s32 func_0017DF20(char *);
extern s32 func_0017EA38(u8 *request, void (*callback)(void *), void *context);
extern void func_001998C0(void *message);

/* Creates the game as its host: the settings with the local players in the first slots,
   the network object for them (or the local copy offline), then the lobby message. */
s32 func_00199C80(void) {
    union {
        MpGameSettings game;
        CreateRequest request;
    } u;
    s32 id;
    NetObject *object;
    s32 ratingIndex;
    s32 i;

    if (D_00241640 != 0) {
        return 1;
    }
    ratingIndex = func_00197550(D_00240628[0]);
    func_0011D534(&u.game, 0, sizeof(u.game));
    u.game.playerCount = D_001A5CD0.localCount;
    u.game.matchStart = -1;
    u.game.map = D_001A5CD0.level;
    u.game.field17e = D_001A5CD0.mapOption;
    u.game.gameType = D_00240628[0];
    u.game.rules = D_0024062C[0];
    u.game.option16 = D_240634[0];
    *(CreateOptions *)u.game.options = *(CreateOptions *)&D_00241648;
    u.game.mapStart = -1;
    u.game.talking = 0;
    for (i = 0; i < 8; i++) {
        if (i < D_001A5CD0.localCount) {
            if (i == 0) {
                func_00120048(u.game.names[0], D_002416A0, D_001A5CD0.name);
                func_00120048(u.game.clanTags[0], D_002416A0, D_001A5CD0.tag);
                u.game.ratingA[0] = D_001A5CD0.rating[ratingIndex];
                u.game.ratingB[0] = D_001A5CD0.value[ratingIndex];
                u.game.accounts[0] = D_001A5CD0.account;
            } else {
                func_00120048(u.game.names[i], D_2416A8, D_001A5CD0.name, i + 1);
                u.game.ratingA[i] = D_001A5CD0.rating[ratingIndex] > D_001A6950.maxGuestRatingA ?
                    D_001A6950.maxGuestRatingA : D_001A5CD0.rating[ratingIndex];
                u.game.ratingB[i] = D_001A6950.guestRatingB;
                u.game.accounts[i] = -1;
            }
            u.game.states[i] = 0;
            u.game.clients[i] = D_001A5CD0.client;
            u.game.teams[i] = func_00199C48(u.game.gameType, u.game.teamsEnabled != 0, D_001A5CD0.team, i);
            u.game.skins[i] = D_001A5CD0.skin;
            u.game.reservations[i] = 3;
        } else {
            u.game.names[i][0] = 0;
            u.game.clanTags[i][0] = 0;
            u.game.states[i] = 0;
            u.game.clients[i] = -1;
            u.game.teams[i] = -1;
            u.game.skins[i] = -1;
            u.game.reservations[i] = 0;
            u.game.accounts[i] = -1;
            u.game.ratingA[i] = -1.0f;
            u.game.ratingB[i] = -1.0f;
        }
    }
    if (!D_001A5CD0.offline) {
        if (func_0016EC18(&id, 1, 4, 0, 0, 0, 0, &u.game, D_00241688, D_00240638[0])) {
            return 1;
        }
        if (func_0016ED00(&object, id)) {
            return 1;
        }
        if (!object) {
            return 1;
        }
        D_00241640 = object->data;
        D_00241640->objectId = id;
    } else {
        D_00241640 = &D_002359E0;
        *D_00241640 = u.game;
        D_00241640->objectId = -1;
    }
    D_001A5CD0.playerCount = D_00241640->playerCount;
    if (D_001A5CD0.privateSlots > 0) {
        D_001A5CD0.privateSlots--;
    } else if (D_001A5CD0.publicSlots > 0) {
        D_001A5CD0.publicSlots--;
    }
    func_0016EF40(-1, id);
    u.request.client = D_001A5CD0.client;
    u.request.account = D_001A5CD0.account;
    u.request.flag = 0;
    func_0017DF20(u.request.key);
    func_0017EA38((u8 *)&u.request, func_001998C0, 0);
    return 0;
}
