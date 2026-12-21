#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_ring_init */
typedef struct { s32 capacity; s32 available; s32 readCursor; s32 writeCursor; u8 storage[0x10]; } ConsoleInput_120038;
extern ConsoleInput_120038 mp_console_input_ring;
/* console_ring_init: Reset both cursors and the count of the shared console input ring. Set
 * its capacity in bytes and return the ring. */
ConsoleInput_120038 *console_ring_init(s32 capacity) {
    mp_console_input_ring.capacity = capacity;
    mp_console_input_ring.available = 0;
    mp_console_input_ring.writeCursor = (s32)mp_console_input_ring.storage;
    mp_console_input_ring.readCursor = (s32)mp_console_input_ring.storage;
    return &mp_console_input_ring;
}
/* localdecomp:end console_ring_init */

/* localdecomp:start console_commit_byte */
#include "cpu.h"
typedef struct { s32 capacity; s32 count; u8 *readCursor; u8 *writeCursor; u8 storage[1]; } InputRing_120060;
/* console_commit_byte: Count the byte just written to ring and wrap the write cursor at
 * capacity. */
void console_commit_byte(InputRing_120060 *ring) {
    ring->count++;
    ring->writeCursor++;
    if (ring->writeCursor == ring->storage + ring->capacity) {
        ring->writeCursor = ring->storage;
    }
}
/* localdecomp:end console_commit_byte */

/* localdecomp:start console_consume_byte */
typedef struct { s32 capacity; s32 count; u8 *readCursor; u8 *writeCursor; u8 storage[1]; } InputRing_1200A0;
/* console_consume_byte: Remove one byte from ring and wrap the read cursor after the final
 * slot. */
void console_consume_byte(InputRing_1200A0 *ring) {
    ring->count--;
    ring->readCursor++;
    if (ring->readCursor == ring->storage + ring->capacity) {
        ring->readCursor = ring->storage;
    }
}
/* localdecomp:end console_consume_byte */
