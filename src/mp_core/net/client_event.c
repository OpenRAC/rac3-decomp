#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_client_event(void *);
extern void net_host_event(void *);
/* --- end of declarations from other files --- */

typedef struct {
    char name[8][16];
    char clanTag[8][8];
    s16 skin[8];
    s16 team[8];
    s16 client[8];
    s16 state[8];
    s16 reservation[8];
    f32 ratingA[8];
    f32 ratingB[8];
    s32 account[8];
    s32 mapStart;
    s32 matchStart;
    s32 playerCount;
    s16 level;
    s16 mapOption;
    s32 mode;
    s32 rules;
    s8 options[22];
    u8 talking;
    u8 option16;
    s32 id;
} GameSettings;

extern GameSettings *net_game_settings;

typedef struct {
    u8 pad0[0x12C];
    s32 clientCount;
    s32 playerCount;
    u8 pad134[4];
    s32 publicSlots;
    s32 privateSlots;
    u8 pad140[8];
    s32 clients[8];
    u8 host;
    u8 pad169[0x6AD - 0x169];
    u8 slotByClient[8];
    u8 pad6B5[0x7D5 - 0x6B5];
    u8 nameSaved[8];
    char names[8][16];
} ClientSession;

typedef struct {
    s32 kind;
    s32 connectionWord;
    s32 client;
} ClientEvent;

extern ClientSession mp_network_state;
extern void (*net_client_join_callback)(s32);
extern s32 net_pending_joins[] __attribute__((section(".sdata")));
extern s32 net_pending_join_count;
extern s32 net_is_keeping_client(void);
extern s32 net_kept_client(void);
extern char *func_001206F4(char *, const char *);
extern void net_request_world_report(void);

/* Ps2EeAs needs the compiler-declared object sizes before the first access. */
__asm__(".extern net_pending_join_count, 4");

/* localdecomp:start net_client_event */
/* net_client_event: Apply a DME join or leave from payload. Maintain the client list and reverse
 * index. On departure preserve a marked client or clear its slots and return their reservations. */
void net_client_event(void *payload)
{
    ClientEvent *event = payload;
    s32 slot;
    s32 removeClient;

    if (!event) {
        return;
    }
    /* Kind 0 adds a client. The host can also queue the ID for its join callback. */
    if (event->kind == 0) {
        mp_network_state.clients[mp_network_state.clientCount] = event->client;
        mp_network_state.slotByClient[event->client] = mp_network_state.clientCount;
        mp_network_state.clientCount++;
        if (mp_network_state.host && net_client_join_callback) {
            net_pending_joins[net_pending_join_count++] = event->client;
        }
    }
    if (event->kind == 1) {
        removeClient = 1;
        if (net_is_keeping_client() && event->client == net_kept_client()) {
            removeClient = 0;
        }
        if (net_game_settings && removeClient) {
            for (slot = 0; slot < 8; slot++) {
                if (net_game_settings->client[slot] != event->client) {
                    continue;
                }
                if (!mp_network_state.nameSaved[slot]) {
                    func_001206F4(mp_network_state.names[slot], net_game_settings->name[slot]);
                    mp_network_state.nameSaved[slot] = 1;
                }
                net_game_settings->playerCount--;
                mp_network_state.playerCount = net_game_settings->playerCount;
                net_game_settings->name[slot][0] = 0;
                /* On the host, slot zero moves to state 7 instead of becoming empty. */
                if (slot == 0 && mp_network_state.host && net_game_settings->state[0] < 7) {
                    net_game_settings->state[0] = 7;
                } else if (slot != 0) {
                    net_game_settings->state[slot] = 0;
                }
                net_game_settings->client[slot] = -1;
                net_game_settings->team[slot] = -1;
                net_game_settings->skin[slot] = -1;
                net_game_settings->ratingA[slot] = -1.0f;
                net_game_settings->ratingB[slot] = -1.0f;
                net_game_settings->account[slot] = -1;
                net_game_settings->clanTag[slot][0] = 0;
                /* Reservations 1 and 7 are public. Types 2 and 8 are private. */
                switch (net_game_settings->reservation[slot]) {
                case 1:
                case 7:
                    mp_network_state.publicSlots++;
                    break;
                case 2:
                case 8:
                    mp_network_state.privateSlots++;
                    break;
                }
                net_game_settings->reservation[slot] = 0;
            }
            net_request_world_report();
        }
        if (removeClient) {
            for (slot = 0; slot < mp_network_state.clientCount; slot++) {
                if (mp_network_state.clients[slot] == event->client) {
                    /* Move the final client into the gap and repair its reverse index. */
                    mp_network_state.clients[slot] = mp_network_state.clients[mp_network_state.clientCount - 1];
                    mp_network_state.slotByClient[mp_network_state.clients[slot]] = slot;
                    break;
                }
            }
            mp_network_state.clientCount--;
        }
    }
}
/* localdecomp:end net_client_event */

typedef struct {
    u32 uid;
    void *connection;
    u32 client;
    u8 pad0C[0x168 - 0xC];
    u8 host;
    u8 changed;
    u8 pad16A[2];
    s32 hostClient;
} HostSession;

typedef struct {
    s32 oldHost;
    s32 newHost;
} HostChange;

extern HostSession mp_network_state_00197460;

/* localdecomp:start net_host_event */
/* net_host_event: Set the host ID from event, update whether this client is host and mark the
 * change for the session. */
void net_host_event(void *event)
{
    HostChange *change = event;

    mp_network_state_00197460.hostClient = change->newHost;
    mp_network_state_00197460.host = 0;
    if (mp_network_state_00197460.client == change->newHost) {
        mp_network_state_00197460.host = 1;
    }
    mp_network_state_00197460.changed = 1;
}
/* localdecomp:end net_host_event */

/* localdecomp:start net_next_object_id */
/* net_next_object_id: Return an object ID built from the local client, type and the next sequence
 * number. The top two nibbles identify client and type. */
s32 net_next_object_id(s32 type)
{
    u32 sequence = mp_network_state_00197460.uid;

    mp_network_state_00197460.uid = sequence + 1;

    return (mp_network_state_00197460.client << 28) | ((u32)type << 24) | sequence;
}
/* localdecomp:end net_next_object_id */

LINKER_REMNANT("asm/mp_core/remnants", func_001974C8);
