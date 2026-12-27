#include "structs/mp_net.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_handle_join_request(void *connection, s32 index, s32 client, void *payload);
extern s32 net_handle_slot_update(void *connection, s32 index, s32 client, void *payload);
extern s32 net_handle_join_reply(void *connection, s32 index, s32 client, void *payload);
extern s32 net_handle_talking(void *connection, s32 index, s32 client, void *payload);
/* --- end of declarations from other files --- */

extern struct MpNetworkState mp_network_state;
extern struct MpMatchSettings *net_game_settings;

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


enum JoinResult {
    JOIN_OK = 0,
    JOIN_ROOM_FULL = 1,
    JOIN_REFUSED = 2,
    JOIN_NO_RESERVED_SLOT = 3,
    JOIN_STARTED = 4,
    JOIN_TEAM_FULL = 5
};

extern char *func_00120D28(char *, const char *, u32);
extern struct NetRatingSettings net_rating_settings;
extern const char net_player_text_format[3];

/* SN loads the mode selector and reply channel with adjacent lui/lw pairs. */
extern s32 net_game_type[] __attribute__((section(".sdata")));
extern s32 net_join_reply_channel[] __attribute__((section(".sdata")));

extern s32 net_account_reservation(s32 account);
extern s32 net_rating_index(s32 mode);
extern s32 func_00120048(char *dest, const char *format, ...);
extern s32 net_choose_team(s32 gameType, s32 teamsEnabled, s32 team, s32 slot);
extern s32 dme_send_object_to(s32 target, s32 objectId);
extern void net_request_world_report(void);
extern void dme_send_app(s32 kind, s32 connection, s32 target, s32 channel, s32 size, void *data);

/* localdecomp:start net_handle_talking */
/*
 * As host, use the word in payload to set or clear the talking bit for a known client. Return the
 * four bytes consumed. connection and index are unused.
 */
s32 net_handle_talking(void *connection, s32 index, s32 client, void *payload) {
    s32 slot;
    s32 clientBit;

    if (mp_network_state.host && net_game_settings) {
        for (slot = 0; slot < 8; slot++) {
            if (net_game_settings->clients[slot] == client) {
                clientBit = 1 << client;
                if (*(s32 *)payload) {
                    net_game_settings->talking |= clientBit;
                } else {
                    net_game_settings->talking &= ~clientBit;
                }
                break;
            }
        }
    }
    return 4;
}
/* localdecomp:end net_handle_talking */

/* localdecomp:start net_handle_slot_update */
/*
 * Apply the slot change in payload for client on the host or queue the host's update locally.
 * Return the size consumed on channel 17. connection and index are unused.
 */
s32 net_handle_slot_update(void *connection, s32 index, s32 client, void *payload) {
    const SlotUpdate *update = payload;
    s32 slot;
    s32 localIndex;

    if (mp_network_state.host) {
        if (net_game_settings) {
            /* The sender numbers only its own slots. Slot 0 tracks the start of play. */
            if (update->state == SLOT_LEAVE) {
                localIndex = 0;
                for (slot = 0; slot < 8; slot++) {
                    if (net_game_settings->clients[slot] == -1 || net_game_settings->clients[slot] != client) {
                        continue;
                    }

                    if (localIndex == update->localIndex) {
                        if (net_game_settings->slot_states[0] >= SLOT_START) {
                            mp_network_state.request_states[slot] = SLOT_RELEASED_AFTER_START;
                            mp_network_state.request_clients[slot] = client;
                        } else {
                            mp_network_state.request_clients[slot] = client;
                            mp_network_state.request_states[slot] = SLOT_RELEASED;
                            net_game_settings->slot_states[slot] = 0;
                        }
                        break;
                    }
                    localIndex++;
                }
            } else {
                localIndex = 0;
                for (slot = 0; slot < 8; slot++) {
                    if (net_game_settings->clients[slot] == -1 || net_game_settings->clients[slot] != client) {
                        continue;
                    }

                    if (localIndex == update->localIndex) {
                        if (net_game_settings->slot_states[0] >= SLOT_START) {
                            if (update->state >= SLOT_START) {
                                net_game_settings->slot_states[slot] = update->state;
                            }
                        } else {
                            func_00120D28(net_game_settings->names[slot], update->name, 16);
                            net_game_settings->names[slot][15] = 0;
                            func_00120D28(net_game_settings->clan_tags[slot], update->clanTag, 4);
                            net_game_settings->clan_tags[slot][4] = 0;
                            net_game_settings->teams[slot] = net_choose_team(net_game_settings->mode,
                                net_game_settings->options.team_play != 0, update->team, slot);
                            net_game_settings->skins[slot] = update->skin;
                            net_game_settings->slot_states[slot] = update->state;
                        }
                        break;
                    }
                    localIndex++;
                }
            }
        }
    } else {
        mp_network_state.update_pending = 1;
        mp_network_state.update_state = update->state;
        mp_network_state.update_index = update->localIndex;
    }
    return sizeof(SlotUpdate);
}
/* localdecomp:end net_handle_slot_update */

/* localdecomp:start net_handle_join_request */
/*
 * On channel 16 the host checks the account, reservations, team capacity and client in payload.
 * Fill free slots on success and send the result on channel 18. Return the request size on all
 * peers. connection and index are unused.
 */
s32 net_handle_join_request(void *connection, s32 index, s32 client, void *payload) {
    const JoinRequest *request = payload;
    s32 result;
    s32 accountSlot, reservationSlot, teamSlot, clientIndex;
    s32 reservation;
    s32 knownClient;
    s32 teamGame;
    s32 teamSize;
    s32 teamLimit;
    s32 teamA, teamB;
    s32 localPlayer;
    s32 slot;
    s32 ratingIndex;

    if (mp_network_state.host && net_game_settings) {
        knownClient = 0;
        result = JOIN_OK;
        if (net_game_settings->slot_states[0] >= 7) {
            result = JOIN_STARTED;
            goto reply;
        }

        reservation = net_account_reservation(request->account);
        if (result == JOIN_OK) {
            for (accountSlot = 0; accountSlot < mp_network_state.max_players; accountSlot++) {
                if (net_game_settings->account_ids[accountSlot] == request->account) {
                    result = JOIN_REFUSED;
                    goto reply;
                }
            }
        }

        if (result == JOIN_OK) {
            s32 freeSlots = mp_network_state.max_players - net_game_settings->player_count;

            if (freeSlots < request->count) {
                result = JOIN_ROOM_FULL;
                goto reply;
            }

            /* Unreserved players need public slots. A reservation for one
             * group can reclaim slots from the other group. */
            if (reservation == 0) {
                freeSlots = freeSlots - mp_network_state.reserved_a - mp_network_state.reserved_b;
                if (freeSlots < request->count) {
                    result = JOIN_NO_RESERVED_SLOT;
                    goto reply;
                }
            } else if (reservation == 1) {
                for (reservationSlot = 0; reservationSlot < mp_network_state.max_players && mp_network_state.reserved_b > 0 &&
                            mp_network_state.reserved_a < request->count; reservationSlot++) {
                    if (net_game_settings->reservations[reservationSlot] == 7) {
                        net_game_settings->reservations[reservationSlot] = 8;
                        mp_network_state.reserved_a++;
                        mp_network_state.reserved_b--;
                    } else if (net_game_settings->reservations[reservationSlot] == 5) {
                        net_game_settings->reservations[reservationSlot] = 2;
                        mp_network_state.reserved_b--;
                    } else if (net_game_settings->reservations[reservationSlot] == 6) {
                        net_game_settings->reservations[reservationSlot] = 8;
                        mp_network_state.reserved_b--;
                    }
                }
                if (request->count > mp_network_state.reserved_a &&
                    mp_network_state.max_players - mp_network_state.reserved_a - mp_network_state.reserved_b -
                        mp_network_state.player_count < request->count - mp_network_state.reserved_a) {
                    result = JOIN_NO_RESERVED_SLOT;
                    goto reply;
                }
            } else if (reservation == 2) {
                for (reservationSlot = 0; reservationSlot < mp_network_state.max_players && mp_network_state.reserved_a > 0 &&
                            mp_network_state.reserved_b < request->count; reservationSlot++) {
                    if (net_game_settings->reservations[reservationSlot] == 8) {
                        net_game_settings->reservations[reservationSlot] = 7;
                        mp_network_state.reserved_b++;
                        mp_network_state.reserved_a--;
                    } else if (net_game_settings->reservations[reservationSlot] == 4) {
                        net_game_settings->reservations[reservationSlot] = 1;
                        mp_network_state.reserved_a--;
                    } else if (net_game_settings->reservations[reservationSlot] == 6) {
                        net_game_settings->reservations[reservationSlot] = 7;
                        mp_network_state.reserved_a--;
                    }
                }
                if (request->count > mp_network_state.reserved_b &&
                    mp_network_state.max_players - mp_network_state.reserved_b - mp_network_state.reserved_a -
                        mp_network_state.player_count < request->count - mp_network_state.reserved_b) {
                    result = JOIN_NO_RESERVED_SLOT;
                    goto reply;
                }
            }
        }

        teamGame = mp_network_state.unk_5F8 == 1 || mp_network_state.unk_5F8 == 3;
        if (result == JOIN_OK && teamGame) {
            const s16 *picks;

            teamB = teamA = 0;
            for (teamSlot = 0; teamSlot < mp_network_state.max_players; teamSlot++) {
                if (net_game_settings->clients[teamSlot] != -1) {
                    if (net_game_settings->teams[teamSlot] == 0) {
                        teamA++;
                    } else {
                        teamB++;
                    }
                }
            }

            /* PAL tests the address of the team array against zero here. */
            teamLimit = mp_network_state.max_players / 2;
            picks = request->teams;
            /* The comparison tests the array pointer itself. It does not inspect the first team number. */
            teamSize = picks == 0 ? teamA + request->count : teamB + request->count;
            if (teamSize > teamLimit) {
                result = JOIN_TEAM_FULL;
                goto reply;
            }
        }

        for (clientIndex = 0; clientIndex < mp_network_state.client_count; clientIndex++) {
            if (mp_network_state.clients[clientIndex] == client) {
                knownClient = 1;
            }
        }
        if (!knownClient) {
            result = JOIN_REFUSED;
            goto reply;
        }

        if (result == JOIN_OK) {
            ratingIndex = net_rating_index(net_game_type[0]);
            net_game_settings->player_count += request->count;
            mp_network_state.player_count = net_game_settings->player_count;

            localPlayer = 0;
            for (slot = 0; slot < mp_network_state.max_players; slot++) {
                if (net_game_settings->clients[slot] == -1) {
                    net_game_settings->clients[slot] = client;
                    func_00120048(net_game_settings->names[slot], net_player_text_format, request->names[localPlayer]);
                    func_00120048(net_game_settings->clan_tags[slot], net_player_text_format, request->clanTag);
                    net_game_settings->slot_states[slot] = 0;
                    net_game_settings->teams[slot] = net_choose_team(net_game_settings->mode,
                            net_game_settings->options.team_play != 0, request->teams[localPlayer], slot);
                    net_game_settings->skins[slot] = request->skins[localPlayer];
                    net_game_settings->account_ids[slot] = request->account;

                    /* Guests share the account but use capped ratings. */
                    if (localPlayer == 0) {
                        s32 offset = ratingIndex * sizeof(f32);
                        const u8 *ratingsB = (const u8 *)&request->ratingB;
                        const u8 *ratingsA = (const u8 *)&request->ratingA;

                        net_game_settings->ratings[slot] = *(const f32 *)(ratingsA + offset);
                        net_game_settings->deviations[slot] = *(const f32 *)(ratingsB + offset);
                    } else {
                        net_game_settings->ratings[slot] =
                            request->ratingA[ratingIndex] > net_rating_settings.max_guest_rating_a ?
                            net_rating_settings.max_guest_rating_a : request->ratingA[ratingIndex];
                        net_game_settings->deviations[slot] = net_rating_settings.max_deviation;
                    }

                    if (mp_network_state.reserved_a > 0 && reservation == 1) {
                        mp_network_state.reserved_a--;
                        net_game_settings->reservations[slot] = 1;
                    } else if (mp_network_state.reserved_a > 0 && reservation == 3) {
                        mp_network_state.reserved_a--;
                        net_game_settings->reservations[slot] = 7;
                    } else if (mp_network_state.reserved_b > 0 && reservation == 2) {
                        mp_network_state.reserved_b--;
                        net_game_settings->reservations[slot] = 2;
                    } else if (mp_network_state.reserved_b > 0 && reservation == 3) {
                        mp_network_state.reserved_b--;
                        net_game_settings->reservations[slot] = 8;
                    } else if (reservation == 1) {
                        net_game_settings->reservations[slot] = 4;
                    } else if (reservation == 2) {
                        net_game_settings->reservations[slot] = 5;
                    } else if (reservation == 3) {
                        net_game_settings->reservations[slot] = 6;
                    }

                    localPlayer++;
                    if (localPlayer == request->count) {
                        break;
                    }
                }
            }

            dme_send_object_to(-1, net_game_settings->object_id);
            net_request_world_report();
        }

    /* Rejections and successful admissions use the same reliable reply. */
    reply:
        dme_send_app(0x50, mp_network_state.connection, client, net_join_reply_channel[0], sizeof(result), &result);
    }
    return sizeof(JoinRequest);
}
/* localdecomp:end net_handle_join_request */

/* localdecomp:start net_handle_join_reply */
/*
 * Save the result word from payload and clear the waiting flag on channel 18. Return the four
 * bytes consumed. connection, index and client are unused.
 */
s32 net_handle_join_reply(void *connection, s32 index, s32 client, void *payload) {
    mp_network_state.join_error = *(s32 *)payload;
    mp_network_state.waiting_for_answer = 0;
    return 4;
}
/* localdecomp:end net_handle_join_reply */
