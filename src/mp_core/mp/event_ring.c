#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_event_ring */
extern s32 func_0011D534(s32, s32, s32);
extern s32 func_0011D534();

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 unk_68;
} EventRingRing;

/* mp_init_event_ring: Reset the ring indices and flags, fill the ten empty slots with 0xCD and
   return the start of the cleared slot area. */
void *mp_init_event_ring(ring) u8 *ring; {  /* K&R: a later caller uses an unprototyped call */
    void *slots;
    ((EventRingRing *)ring)->unk_58 = 0; ((EventRingRing *)ring)->unk_5C = 0; ((EventRingRing *)ring)->unk_60 = 0;
    slots = ((void *(*)(void *, s32, s32))func_0011D534)(ring + 8, 0xCD, 0x50);
    ring[0x6C] = 0; ((EventRingRing *)ring)->unk_68 = 1;
    return slots;
}
/* localdecomp:end mp_init_event_ring */

LINKER_REMNANT("asm/mp_core/remnants", func_00284640);

/* localdecomp:start mp_mark_ring_entries */
typedef struct RingEntry {
    s32 value;
    s32 extra;
} RingEntry;
typedef struct EventRing {
    s32 header;
    s32 headerExtra;
    RingEntry slots[10];
    s32 writeIndex;
    s32 readIndex;
} EventRing;
extern u32 mp_seen_movies[];

/*
 * Walk the ring from the read cursor to the write cursor and set the corresponding bits for
 * nonnegative entries.
 */
void mp_mark_ring_entries(EventRing *ring)
{
    s32 index = ring->readIndex;

    while (index != ring->writeIndex) {
        u32 value = ring->slots[index].value;

        if ((s32)value >= 0) {
            mp_seen_movies[value >> 2] |= 1u << (value & 0x1F);
        }

        index = (index + 1 == 10) ? 0 : index + 1;
    }
}
/* localdecomp:end mp_mark_ring_entries */

/* localdecomp:start mp_level_request_hook_stub */
/*
 * Leave the requested level unchanged. The transition code calls this empty hook before recording
 * the destination.
 */
void mp_level_request_hook_stub(void) {
}
/* localdecomp:end mp_level_request_hook_stub */
