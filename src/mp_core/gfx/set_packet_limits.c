#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_swap_packet_buffers(void);
extern void mp_reset_packet_buffers(void);
extern void mp_set_packet_limits(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_set_packet_limits */
#include "vu0.h"
extern s32 mp_packet_buffer_index;
extern s32 mp_packet_buffer_bases[];
extern s32 mp_packet_buffer_size;
extern s32 mp_packet_reserved_bytes;
extern s32 mp_packet_secondary_reserve;
extern s32 mp_packet_reserve_start;
extern s32 mp_packet_secondary_limit;
extern s32 mp_packet_guard_start;
/*
 * Round the active packet end down to an 8 KiB boundary and reserve space at the top for the
 * secondary regions.
 */
void mp_set_packet_limits(void) {
    u32 alignedEnd = (mp_packet_buffer_bases[mp_packet_buffer_index] + mp_packet_buffer_size) & 0xFFFFE000;
    s32 reserveStart = alignedEnd - mp_packet_reserved_bytes;
    mp_packet_secondary_limit = alignedEnd - mp_packet_secondary_reserve;
    mp_packet_guard_start = reserveStart - 0x2000;
    mp_packet_reserve_start = reserveStart;
}
/* localdecomp:end mp_set_packet_limits */

/* localdecomp:start mp_reset_packet_buffers */
extern struct MpMemorySlots mp_memory_slots;
extern u32 *mp_packet_cursor_00298F08;
extern s32 mp_packet_buffer_index_00298F08;
/*
 * Take both draw packet bases from memory slots 3 and 4. Select the first buffer, reset its cursor
 * and calculate its limits.
 */
void mp_reset_packet_buffers(void) {
    struct MpResetPacketBuffersMemorySlots *memorySlots = &mp_memory_slots;
    mp_packet_buffer_bases[0] = memorySlots->unk_0C;
    mp_packet_buffer_bases[1] = memorySlots->unk_10;
    mp_packet_cursor_00298F08 = memorySlots->unk_0C;
    mp_packet_buffer_index_00298F08 = 0;
    mp_set_packet_limits();
}
/* localdecomp:end mp_reset_packet_buffers */

/* localdecomp:start mp_swap_packet_buffers */
extern u8 mp_packet_buffer_bases_00298F50[];
extern s32 mp_packet_cursor;

/* Switch to the opposite packet buffer and reset its write cursor and aligned limits. */
void mp_swap_packet_buffers(void) {
    s32 reserveStart;
    s32 nextIndex;
    s32 bufferBase;
    s32 alignedEnd;

    nextIndex = 1 - mp_packet_buffer_index;
    bufferBase = ((s32 *)mp_packet_buffer_bases_00298F50)[nextIndex];
    alignedEnd = (bufferBase + mp_packet_buffer_size) & 0xFFFFE000;
    mp_packet_buffer_index = nextIndex;
    reserveStart = alignedEnd - mp_packet_reserved_bytes;
    mp_packet_cursor = bufferBase;
    mp_packet_secondary_limit = alignedEnd - mp_packet_secondary_reserve;
    mp_packet_guard_start = reserveStart - 0x2000;
    mp_packet_reserve_start = reserveStart;
}
/* localdecomp:end mp_swap_packet_buffers */
