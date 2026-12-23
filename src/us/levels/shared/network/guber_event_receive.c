#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00660018 */
extern u8 mp_network_state_us[];
extern u8 *guber_event_alloc(void);
extern void func_00388550(void *, void *, s32);
extern void guber_event_payload_noop(u8 *);

/* Copies a variable-length packet (length from its header) into a new entry from `guber_event_alloc`
 * when the kind differs from the current one, marks the entry's +0x50 as -1, calls
 * `guber_event_payload_noop` if it is already due, and returns the length. */
u32 guber_event_receive(s32 first, s32 second, s32 kind, u32 *source) {
    u8 *entry;
    u8 *state = mp_network_state_us;
    u32 first_word;
    u32 length = ((*source >> 4) & 0x3F) + 12;
    if (*(s32 *)(state + 8) != kind) {
        entry = guber_event_alloc();
        func_00388550(entry, source, length);
        first_word = *(u32 *)entry;
        *(s32 *)(entry + 0x50) = -1;
        if (*(s32 *)(entry + 4) + (s32)(first_word >> 13) - *(s32 *)(state + 0x128) < 0) {
            if (first_word & 0xFFFFE000) {
                guber_event_payload_noop(entry);
            }
        }
    }
    return length;
}
/* localdecomp:end func_L39_00660018 */
