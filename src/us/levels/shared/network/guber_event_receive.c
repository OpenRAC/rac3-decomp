#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_network_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00660018 */
extern u8 mp_network_state_us[];
extern struct GuberEventRecord2 *guber_event_alloc(void);
extern void copy_memory_aligned_us(void *, void *, s32);
extern void guber_event_payload_noop(struct GuberEventRecord2 *);

/* Copies a variable-length packet (length from its header) into a new entry from `guber_event_alloc`
 * when the kind differs from the current one, marks the entry's +0x50 as -1, calls
 * `guber_event_payload_noop` if it is already due, and returns the length. */
u32 guber_event_receive_us(s32 first, s32 second, s32 kind, u32 *source) {
    struct GuberEventRecord2 *entry;
    struct MpNetworkState *state = mp_network_state_us;
    u32 first_word;
    u32 length = ((*source >> 4) & 0x3F) + 12;
    if (state->client != kind) {
        entry = guber_event_alloc();
        copy_memory_aligned_us(entry, source, length);
        first_word = entry->header;
        entry->unk_50 = -1;
        if (entry->unk_04 + (s32)(first_word >> 13) - state->time < 0) {
            if (first_word & 0xFFFFE000) {
                guber_event_payload_noop(entry);
            }
        }
    }
    return length;
}
/* localdecomp:end func_L39_00660018 */
