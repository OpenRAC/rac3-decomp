#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/mp_match.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D4ED8 */
typedef struct RoomSlotUpdateMessage {
    s32 localIndex;
    u8 team;
    u8 skin;
    u8 state;
    char name[16];
    char Message[5];
} RoomSlotUpdateMessage;

typedef struct RoomSlotUpdateLobby {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
} RoomSlotUpdateLobby;

extern struct MpNetworkState mp_network_state[];
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00240640, 16");
extern s32 mp_slot_update_channel;
s32 net_world_reporting_enabled(void);
void *mp_strncpy(void *, void *, s32);
void dme_send_app(s32, s32, s32, s32, s32, void *);

/*
 * Find this console's nth player. Update the host's slot locally or send the new fields to the
 * host. Return 0 if absent, otherwise 1.
 */
s32 mp_room_slot_update(void *screen, s32 localIndex, char *name, s32 skin, s32 team, s32 state, char *clanTag)
{
    RoomSlotUpdateMessage update;
    RoomSlotUpdateLobby *lobby;
    s32 slot;
    s32 localCount;
    s32 i;

    slot = -1;
    localCount = 0;
    lobby = mp_lobby_context;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->clients[i] == mp_network_state->client) {
            /* Split-screen players share a client id. Count only this console's matches. */
            if (localCount++ == localIndex) {
                slot = i;
                break;
            }
        }
    }
    if (slot < 0) {
        lobby->error = 0x30;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x30;
        }
        return 0;
    }
    if (net_world_reporting_enabled() != 0) {
        mp_strncpy(mp_match_settings_ptr->names[slot], name, 0x10);
        mp_match_settings_ptr->names[slot][15] = 0;
        if (clanTag != 0) {
            mp_strncpy(mp_match_settings_ptr->clan_tags[slot], clanTag, 4);
            mp_match_settings_ptr->clan_tags[slot][4] = 0;
        } else {
            mp_match_settings_ptr->clan_tags[slot][0] = 0;
        }
        mp_match_settings_ptr->teams[slot] = team;
        mp_match_settings_ptr->skins[slot] = skin;
        mp_match_settings_ptr->slot_states[slot] = state;
    } else {
        update.state = state;
        update.localIndex = localIndex;
        update.skin = skin;
        update.team = team;
        mp_strncpy(update.name, name, 0x10);
        update.name[15] = 0;
        mp_strncpy(update.Message, clanTag, 4);
        update.Message[4] = 0;
        dme_send_app(0x50, mp_network_state->connection, mp_network_state->host_client, mp_slot_update_channel, 0x20, &update);
    }
    return 1;
}
/* localdecomp:end func_L39_006D4ED8 */

/* localdecomp:start func_L39_006D50F0 */
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} InitializePage;
typedef struct {
    s8 addPending;
    u8 pad1[7];
    s8 removePending;
    u8 pad9[7];
    s8 polling;
    u8 pad11[3];
    s32 interval;
    s32 current;
    s8 listPending;
    u8 pad1D[3];
    s32 startedAt;
    s32 revision;
    s32 capacity;
    InitializePage firstPage;
    InitializePage secondPage;
    s32 pool;
    s32 pointers;
} InitializeState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void mp_memset(s32 *, s32, s32);

/*
 * Build two pages sharing a pool of 400-byte records and set the default interval to ten seconds.
 * Return the list address.
 */
s32 mp_game_list_initialize(s32 storage, s32 size, s32 capacity) {
    InitializeState *list = (InitializeState *)storage;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    u32 base;
    s32 poolBytes;
    InitializePage *firstPage;
    InitializePage *secondPage;

    list->addPending = 0;
    list->removePending = 0;
    list->polling = 0;
    list->interval = 10000;
    list->current = -1;
    list->listPending = 0;
    list->revision = list->startedAt = -1;
    list->capacity = capacity;
    base = storage + 0x4C;
    alignment = 4;
    remainder = base % alignment;
    if (remainder != 0) {
        base += alignment - remainder;
    }
    cursor = base;
    poolBytes = block_pool_bytes_needed(cursor, capacity * 2, 400, 4);
    list->pool = block_pool_create(cursor, poolBytes, 400, 4);
    cursor += poolBytes;
    remainder = cursor % alignment;
    aligned = cursor;
    if (remainder != 0) {
        aligned = cursor + (alignment - remainder);
    }
    cursor = aligned;
    list->pointers = cursor;
    firstPage = &list->firstPage;
    secondPage = &list->secondPage;
    mp_memset((s32 *)cursor, 0, list->capacity * 8);
    firstPage->compare = 0;
    firstPage->entries = list->pointers;
    firstPage->count = 0;
    secondPage->compare = 0;
    secondPage->entries = list->capacity * 4 + list->pointers;
    secondPage->count = 0;
    return storage;
}
/* localdecomp:end func_L39_006D50F0 */
