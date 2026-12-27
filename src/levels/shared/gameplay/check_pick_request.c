#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_00434048 */
extern s32 consistency_check_config[];
extern s32 rand_below_mp(s32);
extern s32 mp_rand(void);
extern s32 ring_entry_add(s32);
extern s32 ring_entry_pick_random(void);
extern s32 check_value_register(s32 a0);

/*
 * Picks a request for the consistency check between consoles, which ask each other for the value
 * at a random place in the game data and compare the answers (it reads like a tamper check). Draws
 * one of three ways of choosing by weight (75 if bit 0 of `consistency_check_config` is set, 75 if
 * bit 1 is set, 25 if `consistency_check_config`[1] is non-zero), then tries up to 20 more times
 * until a place is accepted. Returns the request id, or 0 when none was accepted; code_out
 * receives the request code and kind_out 1 for the second kind of request.
 */
s32 check_pick_request(s32 *code_out, u8 *kind_out) {
    s32 second_weight;
    s32 first_weight;
    s32 third_weight;
    s32 roll;
    s32 i;
    s32 request_id;

    *code_out = -1;
    *kind_out = 0;
    second_weight = 0;
    first_weight = 75;
    third_weight = 25;
    if (consistency_check_config[0] & 2) second_weight = first_weight;
    if (!(consistency_check_config[0] & 1)) first_weight = 0;
    if (consistency_check_config[1] == 0) third_weight = 0;
    roll = rand_below_mp(first_weight + second_weight + third_weight);
    if (roll <= first_weight) {
        *code_out = mp_rand() & ~1;
        request_id = ring_entry_add(*code_out);
        for (i = 0; request_id == 0; i++) {
            *code_out = mp_rand() & ~1;
            request_id = ring_entry_add(*code_out);
            if (i == 20) break;
        }
    } else if (roll - first_weight <= third_weight) {
        *code_out = mp_rand() & ~1;
        request_id = check_value_register(*code_out);
        *kind_out = 1;
        for (i = 0; request_id == 0; i++) {
            *code_out = mp_rand() & ~1;
            request_id = check_value_register(*code_out);
            if (i == 20) break;
        }
    } else {
        *code_out = ring_entry_pick_random();
        request_id = check_value_register(*code_out);
        *kind_out = 1;
        for (i = 0; request_id == 0; i++) {
            *code_out = ring_entry_pick_random();
            request_id = ring_entry_add(*code_out);
            if (i == 20) break;
        }
    }
    return request_id;
}
/* localdecomp:end func_L40_00434048 */

/* localdecomp:start func_L40_004341E8 */
extern s32 check_cache_lookup_a(s32 a0, struct CheckCacheLookupRecord *a1);
extern s32 check_value_lookup(s32 a0, struct CheckCacheLookupRecord *a1);
/*
 * For an entry of the consistency check that is still pending (word +4 set), looks the answer up
 * in the cache for its kind by its id (+8) and clears the pending word when found. Returns 1 when
 * the entry is no longer pending.
 */
s32 check_entry_resolve(struct CheckCacheLookupRecord *entry) {
    s32 found;
    if (entry->unk_04 != 0) {
        if (entry->unk_0A == 0) {
            found = check_cache_lookup_a(entry->unk_08, entry);
        } else {
            found = check_value_lookup(entry->unk_08, entry);
        }
        if (found != 0) {
            entry->unk_04 = 0;
        }
    }
    return entry->unk_04 == 0;
}
/* localdecomp:end func_L40_004341E8 */

/* localdecomp:start func_L40_00434248 */
extern void *moby_guber_event_find(s32, s32, s32);
/* Tells whether the check moby has an unsent kind 0 network event. Returns 1 or 0. */
s32 check_event0_pending(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_00434248 */

/* localdecomp:start func_L40_00434270 */
extern s32 moby_guber_event_new(int, int, int, int);
extern void guber_event_write(struct EventRecord *a0, void *a1, s32 a2);
extern void *mp_memset(void *, s32, s32);
extern s32 mp_network_state[];
extern void guber_event_remove(struct EventRecord *a0);
extern s32 check_pick_request(s32 *a0, u8 *a1);


/*
 * Starts a check round. Clears the moby's record, picks a request (check_pick_request), sends the
 * code and kind in a kind 0 network event and logs it with the time in the entry of this console's
 * client slot. When no request could be made the empty event is handed to `guber_event_remove`.
 */
void check_send_request(struct Moby *moby) {
    u8 kind[16];
    u8 kind_byte[16];
    s32 code[2];
    CheckRequestVars *rec;
    struct EventRecord *event;
    s32 request_id;
    s32 client_slot;

    rec = moby->pvar;
    event = ((u8 * (*)(u8 *, s32, s32, s32))moby_guber_event_new)(moby, 0, 0, 0);
    mp_memset(rec->unk_30, 0, 0x20);
    mp_memset(rec->unk_20, 0, 0xC);
    mp_memset(rec->unk_50, 0, 8);
    rec->unk_14 = 0;
    request_id = check_pick_request(&code[0], kind);
    if (request_id != 0) {
        code[1] = code[0];
        guber_event_write(event, &code[1], 4);
        kind_byte[0] = kind[0];
        guber_event_write(event, kind_byte, 1);
        client_slot = mp_network_state[2];
        mp_memset(&rec->unk_58[client_slot], 0, 0xC);
        rec->unk_58[client_slot].request_id = request_id;
        rec->unk_58[client_slot].unk_04 = 1;
        rec->unk_58[client_slot].unk_00 = 0;
        rec->unk_58[client_slot].unk_0A = kind[0];
        rec->unk_10 = 1;
        rec->unk_14 = mp_network_state[0x128 / 4];
    } else {
        guber_event_remove(event);
    }
}
/* localdecomp:end func_L40_00434270 */

/* localdecomp:start func_L40_00434398 */

/*
 * Queues a kind 1 network event carrying the value found, with the client index stored at event
 * +0x50 (probably the send priority).
 */
void check_send_answer(s32 moby, s32 client, s32 value)
{
    s32 payload;
    s32 client_byte = client & 0xFF;
    struct EventRecord *event = ((u8 * (*)(s32, s32, s32, s32))moby_guber_event_new)(moby, 1, 0, 0);

    event->client_byte = client_byte;
    payload = value;
    guber_event_write(event, &payload, 4);
}
/* localdecomp:end func_L40_00434398 */

/* localdecomp:start func_L40_004343F0 */

/* Queues a kind 2 network event, the report that the answers did not agree. */
void check_send_report(int moby)
{
    moby_guber_event_new(moby, 2, 0, 0);
}
/* localdecomp:end func_L40_004343F0 */
