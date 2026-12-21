#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_swap_packet_buffers(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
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
/* mp_set_packet_limits: Round the active packet end down to an 8 KiB boundary and reserve space
   at the top for the secondary regions. */
void mp_set_packet_limits(void) {
    u32 alignedEnd = (mp_packet_buffer_bases[mp_packet_buffer_index] + mp_packet_buffer_size) & 0xFFFFE000;
    s32 reserveStart = alignedEnd - mp_packet_reserved_bytes;
    mp_packet_secondary_limit = alignedEnd - mp_packet_secondary_reserve;
    mp_packet_guard_start = reserveStart - 0x2000;
    mp_packet_reserve_start = reserveStart;
}
/* localdecomp:end mp_set_packet_limits */

/* localdecomp:start mp_reset_packet_buffers */
typedef struct {
    u8 pad[0x84];
    s32 f84;
} PacketMemorySlots;
extern PacketMemorySlots mp_memory_slots;
extern s32 mp_packet_buffer_bases[];
extern u32 *mp_packet_cursor_00298F08;
extern s32 mp_packet_buffer_index_00298F08;
extern void mp_set_packet_limits(void);
/* mp_reset_packet_buffers: Take both draw packet bases from memory slots 3 and 4. Select the
   first buffer, reset its cursor and calculate its limits. */
void mp_reset_packet_buffers(void) {
    u8 *memorySlots = (u8 *)&mp_memory_slots;
    mp_packet_buffer_bases[0] = *(s32 *)(memorySlots + 0xC);
    mp_packet_buffer_bases[1] = *(s32 *)(memorySlots + 0x10);
    mp_packet_cursor_00298F08 = *(u32 **)(memorySlots + 0xC);
    mp_packet_buffer_index_00298F08 = 0;
    mp_set_packet_limits();
}
/* localdecomp:end mp_reset_packet_buffers */

/* localdecomp:start mp_swap_packet_buffers */
extern s32 mp_packet_reserved_bytes;
extern s32 mp_packet_secondary_reserve;
extern s32 mp_packet_reserve_start;
extern s32 mp_packet_secondary_limit;
extern s32 mp_packet_guard_start;
extern u8 mp_packet_buffer_bases_00298F50[];
extern s32 mp_packet_cursor;
extern s32 mp_packet_buffer_size;
extern s32 mp_packet_buffer_index;

/* mp_swap_packet_buffers: Switch to the opposite packet buffer and reset its write cursor and
   aligned limits. */
void mp_swap_packet_buffers(void) {
    s32 reserveStart;
    s32 nextIndex;
    s32 bufferBase;
    s32 alignedEnd;

    nextIndex = 1 - mp_packet_buffer_index;
    bufferBase = *(s32 *)(mp_packet_buffer_bases_00298F50 + (nextIndex * 4));
    alignedEnd = (bufferBase + mp_packet_buffer_size) & 0xFFFFE000;
    mp_packet_buffer_index = nextIndex;
    reserveStart = alignedEnd - mp_packet_reserved_bytes;
    mp_packet_cursor = bufferBase;
    mp_packet_secondary_limit = alignedEnd - mp_packet_secondary_reserve;
    mp_packet_guard_start = reserveStart - 0x2000;
    mp_packet_reserve_start = reserveStart;
}
/* localdecomp:end mp_swap_packet_buffers */
