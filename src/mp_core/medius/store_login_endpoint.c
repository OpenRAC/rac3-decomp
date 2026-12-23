#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 medius_login_endpoint[];
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start medius_store_login_endpoint */
/* medius_store_login_endpoint: Cache the 24 bytes at data from a successful login for address
 * discovery. */
void medius_store_login_endpoint(const void *data) {
    func_0011D380(medius_login_endpoint, data, 24);
}
/* localdecomp:end medius_store_login_endpoint */

extern u8 medius_login_endpoint[];
extern void *func_0011D380(void *, const void *, u32);
extern s32 medius_address_request_state;

/* localdecomp:start medius_copy_login_endpoint */
/* medius_copy_login_endpoint: Copy the saved login endpoint to dst for address discovery. */
void medius_copy_login_endpoint(void *dst) {
    func_0011D380(dst, medius_login_endpoint, 24);
}
/* localdecomp:end medius_copy_login_endpoint */

/* localdecomp:start medius_set_address_state */
/* medius_set_address_state: Record the deferred request state. Values 0 through 3 mean idle,
 * ready, failed and waiting. */
void medius_set_address_state(s32 state) {
    medius_address_request_state = state;
}
/* localdecomp:end medius_set_address_state */

/* localdecomp:start medius_address_state */
/* medius_address_state: Return the address discovery state for the lobby update loop. */
s32 medius_address_state(void) {
    return medius_address_request_state;
}
/* localdecomp:end medius_address_state */

extern u8 medius_discovered_addresses[48];

/* localdecomp:start medius_store_addresses */
/* medius_store_addresses: Cache the 48-byte address record in value for a pending join or game
 * creation. */
void medius_store_addresses(LobbyRecord addresses) {
    func_0011D380(medius_discovered_addresses, &addresses, sizeof(addresses));
}
/* localdecomp:end medius_store_addresses */

extern u8 medius_discovered_addresses[];

/* localdecomp:start medius_copy_addresses */
/* medius_copy_addresses: Copy the discovered address pair to dst in the outgoing game request. */
void medius_copy_addresses(void *dst) {
    func_0011D380(dst, medius_discovered_addresses, 48);
}
/* localdecomp:end medius_copy_addresses */

extern void medius_set_address_state(s32);
extern void medius_store_addresses(LobbyRecord);
extern s32 medius_deferred_request_kind;
extern u8 medius_deferred_join[196];
extern u8 medius_deferred_create[236];

/* localdecomp:start medius_address_reply */
/* medius_address_reply: Validate reply and mark the pending game request ready with its addresses
 * or failed. */
void medius_address_reply(LobbyReply *reply) {
    if (reply->status) {
        medius_set_address_state(2);
        return;
    }
    if (!reply->valid) {
        medius_set_address_state(2);
        return;
    }
    medius_store_addresses(reply->data);
    medius_set_address_state(1);
}
/* localdecomp:end medius_address_reply */

/* localdecomp:start medius_defer_game_request */
/* medius_defer_game_request: Save data by kind while waiting for addresses. Kind 44 joins a game
 * and 18 creates a self-hosted game. */
void medius_defer_game_request(s32 kind, const void *data) {
    medius_deferred_request_kind = kind;
    switch (kind) {
    case 44:
        func_0011D380(medius_deferred_join, data, sizeof(medius_deferred_join));
        return;
    case 18:
        func_0011D380(medius_deferred_create, data, sizeof(medius_deferred_create));
        return;
    }
}
/* localdecomp:end medius_defer_game_request */

/* localdecomp:start medius_get_deferred_kind */
/* medius_get_deferred_kind: Write the pending game request kind to out. */
void medius_get_deferred_kind(s32 *out) {
    *out = medius_deferred_request_kind;
}
/* localdecomp:end medius_get_deferred_kind */

/* localdecomp:start medius_copy_deferred_request */
/* medius_copy_deferred_request: Copy the saved join or creation request to data based on the
 * pending kind. */
void medius_copy_deferred_request(void *data) {
    switch (medius_deferred_request_kind) {
    case 44:
        func_0011D380(data, medius_deferred_join, sizeof(medius_deferred_join));
        return;
    case 18:
        func_0011D380(data, medius_deferred_create, sizeof(medius_deferred_create));
        return;
    }
}
/* localdecomp:end medius_copy_deferred_request */

/* localdecomp:start medius_flush_game_request */
/* The two saved login requests, each ending in the 0x30-byte block 0017DB10
 * copies. */
typedef struct {
    u8 data[0x94];
    u8 addresses[0x30];
} MediusDeferredJoinRequest;

typedef struct {
    u8 data[0xBC];
    u8 addresses[0x30];
} MediusDeferredCreateRequest;

extern s32 medius_address_state(void);
extern void medius_set_address_state(s32 value);
extern void medius_get_deferred_kind(s32 *out);
extern void medius_copy_deferred_request(void *data);
extern void medius_copy_addresses(void *dst);
extern s32 medius_send_lobby_message(s32, s32, s32, void *);

/* medius_flush_game_request: Attach discovered addresses and send the deferred join or creation
 * request. Return -10 for discovery or send failure and 0 otherwise. */
s32 medius_flush_game_request(void) {
    MediusDeferredJoinRequest joinRequest;
    MediusDeferredCreateRequest createRequest;
    s32 kind;
    s32 result;

    result = 0;
    if (medius_address_state() == 2) {
        medius_set_address_state(0);
        return -10;
    }
    if (medius_address_state() == 1) {
        medius_set_address_state(0);
        medius_get_deferred_kind(&kind);
        switch (kind) {
        /* Internal kind 44 becomes lobby type 0xF3. */
        case 44:
            medius_copy_deferred_request(&joinRequest);
            medius_copy_addresses(joinRequest.addresses);
            result = medius_send_lobby_message(1, 0xF3, sizeof(joinRequest), &joinRequest);
            break;
        case 18:
            medius_copy_deferred_request(&createRequest);
            medius_copy_addresses(createRequest.addresses);
            result = medius_send_lobby_message(1, 0x1F, sizeof(createRequest), &createRequest);
            break;
        }
    }
    return result ? -10 : 0;
}
/* localdecomp:end medius_flush_game_request */
