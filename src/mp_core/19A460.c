#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s32 func_0019A6F8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0019A4D0(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0019AE40(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0019A460(void *connection, s32 index, s32 client, void *payload);
/* --- end of declarations from other files --- */

extern MpNetworkState D_001A5CD0;
extern MpGameSettings *D_00241640;

enum SlotState {
    SLOT_LEAVE = 1,
    SLOT_RELEASED = 2,
    SLOT_RELEASED_AFTER_START = 3,
    SLOT_START = 7
};

typedef struct {
    s32 localIndex;
    u8 team;
    u8 skin;
    u8 state;
    char name[16];
    char clanTag[4];
    u8 pad1B[5];
} SlotUpdate;

/* Channel 16 carries one account and up to two players. The two sets
 * of per-mode values appear to be ratings. */
typedef struct {
    s32 count;
    s32 account;
    f32 ratingA[4];
    f32 ratingB[4];
    s16 teams[2];
    s16 skins[2];
    char names[2][16];
    char clanTag[8];
} JoinRequest;

typedef struct {
    u8 pad00[0xdc];
    f32 guestRatingB;
    f32 maxGuestRatingA;
} RatingSettings;

enum JoinResult {
    JOIN_OK = 0,
    JOIN_ROOM_FULL = 1,
    JOIN_REFUSED = 2,
    JOIN_NO_RESERVED_SLOT = 3,
    JOIN_STARTED = 4,
    JOIN_TEAM_FULL = 5
};

extern char *func_00120D28(char *, const char *, u32);
extern RatingSettings D_001A6950;
extern const char D_002416A0[3];

/* SN loads the mode selector and reply channel with adjacent lui/lw pairs. */
extern s32 D_00240628[] __attribute__((section(".sdata")));
extern s32 D_0024064C[] __attribute__((section(".sdata")));

extern s32 func_001974E0(s32 account);
extern s32 func_00197550(s32 mode);
extern s32 func_00120048(char *dest, const char *format, ...);
extern s32 func_00199C48(s32 gameType, s32 teamsEnabled, s32 team, s32 slot);
extern s32 func_0016EF40(s32 target, s32 objectId);
extern void func_00196468(void);
extern void func_0014AD08(s32 kind, s32 connection, s32 target, s32 channel, s32 size, void *data);

/* localdecomp:start func_0019A460 */
s32 func_0019A460(void *connection, s32 index, s32 client, void *payload) {
    s32 i;
    s32 mask;

    if (D_001A5CD0.host && D_00241640) {
        for (i = 0; i < 8; i++) {
            if (D_00241640->clients[i] == client) {
                mask = 1 << client;
                if (*(s32 *)payload) {
                    D_00241640->talking |= mask;
                } else {
                    D_00241640->talking &= ~mask;
                }
                break;
            }
        }
    }
    return 4;
}
/* localdecomp:end func_0019A460 */

/* localdecomp:start func_0019A4D0 */
s32 func_0019A4D0(void *connection, s32 index, s32 client, void *payload) {
    const SlotUpdate *update = payload;
    s32 slot;
    s32 localIndex;

    if (D_001A5CD0.host) {
        if (D_00241640) {
            /* The sender numbers only its own slots. Slot 0 tracks the start of play. */
            if (update->state == SLOT_LEAVE) {
                localIndex = 0;
                for (slot = 0; slot < 8; slot++) {
                    if (D_00241640->clients[slot] == -1 || D_00241640->clients[slot] != client) {
                        continue;
                    }

                    if (localIndex == update->localIndex) {
                        if (D_00241640->states[0] >= SLOT_START) {
                            D_001A5CD0.requestState[slot] = SLOT_RELEASED_AFTER_START;
                            D_001A5CD0.requestClient[slot] = client;
                        } else {
                            D_001A5CD0.requestClient[slot] = client;
                            D_001A5CD0.requestState[slot] = SLOT_RELEASED;
                            D_00241640->states[slot] = 0;
                        }
                        break;
                    }
                    localIndex++;
                }
            } else {
                localIndex = 0;
                for (slot = 0; slot < 8; slot++) {
                    if (D_00241640->clients[slot] == -1 || D_00241640->clients[slot] != client) {
                        continue;
                    }

                    if (localIndex == update->localIndex) {
                        if (D_00241640->states[0] >= SLOT_START) {
                            if (update->state >= SLOT_START) {
                                D_00241640->states[slot] = update->state;
                            }
                        } else {
                            func_00120D28(D_00241640->names[slot], update->name, 16);
                            D_00241640->names[slot][15] = 0;
                            func_00120D28(D_00241640->clanTags[slot], update->clanTag, 4);
                            D_00241640->clanTags[slot][4] = 0;
                            D_00241640->teams[slot] = func_00199C48(D_00241640->gameType,
                                D_00241640->teamsEnabled != 0, update->team, slot);
                            D_00241640->skins[slot] = update->skin;
                            D_00241640->states[slot] = update->state;
                        }
                        break;
                    }
                    localIndex++;
                }
            }
        }
    } else {
        D_001A5CD0.updatePending = 1;
        D_001A5CD0.updateState = update->state;
        D_001A5CD0.updateIndex = update->localIndex;
    }
    return sizeof(SlotUpdate);
}
/* localdecomp:end func_0019A4D0 */

/* localdecomp:start func_0019A6F8 */
/* Only the host answers on channel 18. All peers consume the request. */
s32 func_0019A6F8(void *connection, s32 index, s32 client, void *payload) {
    const JoinRequest *request = payload;
    s32 result;
    s32 accountSlot, i, teamSlot, clientIndex;
    s32 reservation;
    s32 knownClient;
    s32 teamGame;
    s32 teamSize;
    s32 teamLimit;
    s32 teamA, teamB;
    s32 player;
    s32 slot;
    s32 ratingIndex;

    if (D_001A5CD0.host && D_00241640) {
        knownClient = 0;
        result = JOIN_OK;
        if (D_00241640->states[0] >= 7) {
            result = JOIN_STARTED;
            goto reply;
        }

        reservation = func_001974E0(request->account);
        if (result == JOIN_OK) {
            for (accountSlot = 0; accountSlot < D_001A5CD0.maxPlayers; accountSlot++) {
                if (D_00241640->accounts[accountSlot] == request->account) {
                    result = JOIN_REFUSED;
                    goto reply;
                }
            }
        }

        if (result == JOIN_OK) {
            s32 freeSlots = D_001A5CD0.maxPlayers - D_00241640->playerCount;

            if (freeSlots < request->count) {
                result = JOIN_ROOM_FULL;
                goto reply;
            }

            /* Unreserved players need public slots. A reservation for one
             * group can reclaim slots from the other group. */
            if (reservation == 0) {
                freeSlots = freeSlots - D_001A5CD0.reservedA - D_001A5CD0.reservedB;
                if (freeSlots < request->count) {
                    result = JOIN_NO_RESERVED_SLOT;
                    goto reply;
                }
            } else if (reservation == 1) {
                for (i = 0; i < D_001A5CD0.maxPlayers && D_001A5CD0.reservedB > 0 &&
                            D_001A5CD0.reservedA < request->count; i++) {
                    if (D_00241640->reservations[i] == 7) {
                        D_00241640->reservations[i] = 8;
                        D_001A5CD0.reservedA++;
                        D_001A5CD0.reservedB--;
                    } else if (D_00241640->reservations[i] == 5) {
                        D_00241640->reservations[i] = 2;
                        D_001A5CD0.reservedB--;
                    } else if (D_00241640->reservations[i] == 6) {
                        D_00241640->reservations[i] = 8;
                        D_001A5CD0.reservedB--;
                    }
                }
                if (request->count > D_001A5CD0.reservedA &&
                    D_001A5CD0.maxPlayers - D_001A5CD0.reservedA - D_001A5CD0.reservedB -
                        D_001A5CD0.playerCount < request->count - D_001A5CD0.reservedA) {
                    result = JOIN_NO_RESERVED_SLOT;
                    goto reply;
                }
            } else if (reservation == 2) {
                for (i = 0; i < D_001A5CD0.maxPlayers && D_001A5CD0.reservedA > 0 &&
                            D_001A5CD0.reservedB < request->count; i++) {
                    if (D_00241640->reservations[i] == 8) {
                        D_00241640->reservations[i] = 7;
                        D_001A5CD0.reservedB++;
                        D_001A5CD0.reservedA--;
                    } else if (D_00241640->reservations[i] == 4) {
                        D_00241640->reservations[i] = 1;
                        D_001A5CD0.reservedA--;
                    } else if (D_00241640->reservations[i] == 6) {
                        D_00241640->reservations[i] = 7;
                        D_001A5CD0.reservedA--;
                    }
                }
                if (request->count > D_001A5CD0.reservedB &&
                    D_001A5CD0.maxPlayers - D_001A5CD0.reservedB - D_001A5CD0.reservedA -
                        D_001A5CD0.playerCount < request->count - D_001A5CD0.reservedB) {
                    result = JOIN_NO_RESERVED_SLOT;
                    goto reply;
                }
            }
        }

        teamGame = D_001A5CD0.mode == 1 || D_001A5CD0.mode == 3;
        if (result == JOIN_OK && teamGame) {
            const s16 *picks;

            teamB = teamA = 0;
            for (teamSlot = 0; teamSlot < D_001A5CD0.maxPlayers; teamSlot++) {
                if (D_00241640->clients[teamSlot] != -1) {
                    if (D_00241640->teams[teamSlot] == 0) {
                        teamA++;
                    } else {
                        teamB++;
                    }
                }
            }

            /* PAL tests the address of the team array against zero here. */
            teamLimit = D_001A5CD0.maxPlayers / 2;
            picks = request->teams;
            teamSize = picks == 0 ? teamA + request->count : teamB + request->count;
            if (teamSize > teamLimit) {
                result = JOIN_TEAM_FULL;
                goto reply;
            }
        }

        for (clientIndex = 0; clientIndex < D_001A5CD0.clientCount; clientIndex++) {
            if (D_001A5CD0.clients[clientIndex] == client) {
                knownClient = 1;
            }
        }
        if (!knownClient) {
            result = JOIN_REFUSED;
            goto reply;
        }

        if (result == JOIN_OK) {
            ratingIndex = func_00197550(D_00240628[0]);
            D_00241640->playerCount += request->count;
            D_001A5CD0.playerCount = D_00241640->playerCount;

            player = 0;
            for (slot = 0; slot < D_001A5CD0.maxPlayers; slot++) {
                if (D_00241640->clients[slot] == -1) {
                    D_00241640->clients[slot] = client;
                    func_00120048(D_00241640->names[slot], D_002416A0, request->names[player]);
                    func_00120048(D_00241640->clanTags[slot], D_002416A0, request->clanTag);
                    D_00241640->states[slot] = 0;
                    D_00241640->teams[slot] = func_00199C48(D_00241640->gameType,
                            D_00241640->teamsEnabled != 0, request->teams[player], slot);
                    D_00241640->skins[slot] = request->skins[player];
                    D_00241640->accounts[slot] = request->account;

                    if (player == 0) {
                        s32 offset = ratingIndex * sizeof(f32);
                        const u8 *ratingsB = (const u8 *)&request->ratingB;
                        const u8 *ratingsA = (const u8 *)&request->ratingA;

                        D_00241640->ratingA[slot] = *(const f32 *)(ratingsA + offset);
                        D_00241640->ratingB[slot] = *(const f32 *)(ratingsB + offset);
                    } else {
                        D_00241640->ratingA[slot] =
                            request->ratingA[ratingIndex] > D_001A6950.maxGuestRatingA ?
                            D_001A6950.maxGuestRatingA : request->ratingA[ratingIndex];
                        D_00241640->ratingB[slot] = D_001A6950.guestRatingB;
                    }

                    if (D_001A5CD0.reservedA > 0 && reservation == 1) {
                        D_001A5CD0.reservedA--;
                        D_00241640->reservations[slot] = 1;
                    } else if (D_001A5CD0.reservedA > 0 && reservation == 3) {
                        D_001A5CD0.reservedA--;
                        D_00241640->reservations[slot] = 7;
                    } else if (D_001A5CD0.reservedB > 0 && reservation == 2) {
                        D_001A5CD0.reservedB--;
                        D_00241640->reservations[slot] = 2;
                    } else if (D_001A5CD0.reservedB > 0 && reservation == 3) {
                        D_001A5CD0.reservedB--;
                        D_00241640->reservations[slot] = 8;
                    } else if (reservation == 1) {
                        D_00241640->reservations[slot] = 4;
                    } else if (reservation == 2) {
                        D_00241640->reservations[slot] = 5;
                    } else if (reservation == 3) {
                        D_00241640->reservations[slot] = 6;
                    }

                    player++;
                    if (player == request->count) {
                        break;
                    }
                }
            }

            func_0016EF40(-1, D_00241640->objectId);
            func_00196468();
        }

    reply:
        func_0014AD08(0x50, D_001A5CD0.connection, client, D_0024064C[0], sizeof(result), &result);
    }
    return sizeof(JoinRequest);
}
/* localdecomp:end func_0019A6F8 */

/* localdecomp:start func_0019AE40 */
s32 func_0019AE40(void *connection, s32 index, s32 client, void *payload) {
    D_001A5CD0.joinResult = *(s32 *)payload;
    D_001A5CD0.waitingForAnswer = 0;
    return 4;
}
/* localdecomp:end func_0019AE40 */
