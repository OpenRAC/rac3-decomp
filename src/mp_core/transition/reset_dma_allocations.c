#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_reset_dma_allocations(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_dma_allocations */
#include "vu0.h"
extern s32 mp_transfer_count;
extern s32 mp_transfer_cursor;
extern s32 mp_transfer_arena;
__asm__(".extern mp_transfer_count, 16");
__asm__(".extern mp_transfer_cursor, 16");
__asm__(".extern mp_transfer_arena, 16");
extern s32 mp_transfer_records[];
/* mp_reset_dma_allocations: Reset the transfer arena cursor and clear the addresses and sizes
   of its 64 allocation records. */
void mp_reset_dma_allocations(void) {
    s32 index;
    s32 *entry = mp_transfer_records;
    mp_transfer_count = 0;
    mp_transfer_cursor = mp_transfer_arena;
    for (index = 0x3F; index >= 0; index--) {
        entry[0] = 0;
        entry[1] = 0;
        entry += 4;
    }
}
/* localdecomp:end mp_reset_dma_allocations */

/* localdecomp:start mp_upload_dma_block */
typedef struct { s32 address; s32 capacity; s32 label; s32 reserved; } TransferRecord;
extern TransferRecord mp_transfer_records_002948D8[];
extern s32 func_00126620();
/* from boot_elf's func_003A8A30 */
typedef struct { s32 base; s32 size; u8 pad8[0x28]; s32 cursor; s32 count; } TransferArena;
extern TransferArena mp_transfer_arena_002948D8 __attribute__((section(".sdata")));
/* mp_upload_dma_block: Transfer the source quadwords, reserve the requested capacity and save
   the label. Return the block index, -1 for insufficient space or -2 for a full table. */
s32 mp_upload_dma_block(s32 source, s32 quadwords, s32 capacity, s32 label) {
    s32 destination = mp_transfer_arena_002948D8.cursor;
    s32 transfer[4];
    s32 index;
    if (mp_transfer_arena_002948D8.size - (destination - mp_transfer_arena_002948D8.base) < capacity * 16) return -1;
    if (mp_transfer_arena_002948D8.count == 0x40) return -2;
    transfer[0] = source;
    transfer[1] = destination;
    transfer[2] = quadwords << 4;
    transfer[3] = 0;
    func_00126620(transfer, 1);
    index = mp_transfer_arena_002948D8.count++;
    ((TransferRecord *)((u8 *)mp_transfer_records_002948D8 + index * 16))->address = mp_transfer_arena_002948D8.cursor;
    mp_transfer_records_002948D8[index].capacity = capacity;
    mp_transfer_records_002948D8[index].label = label;
    mp_transfer_arena_002948D8.cursor = mp_transfer_arena_002948D8.cursor + capacity * 16;
    return index;
}
/* localdecomp:end mp_upload_dma_block */

/* localdecomp:start mp_local_movie_index */
extern u8 mp_movie_group_bases;
__asm__(".extern mp_movie_group_bases, 8");
/* mp_local_movie_index: Return the movie id relative to the last matching group base. Leave ids
   below 100 unchanged. */
s32 mp_local_movie_index(s32 movieId) {
    s32 group;
    s32 base;
    if (movieId >= 100) {
        for (group = 0x3B; group >= 0; group--) {
            base = *(&mp_movie_group_bases + group);
            if (movieId >= base && base != 0) {
                movieId -= base;
                break;
            }
        }
    }
    return movieId;
}
/* localdecomp:end mp_local_movie_index */

extern s32 mp_transition_destination_level;
extern s32 mp_transition_source_level;

/* localdecomp:start mp_transition_destination */
/* mp_transition_destination: Return the destination level saved for matching transition events. */
s32 mp_transition_destination(void) {
    return mp_transition_destination_level;
}
/* localdecomp:end mp_transition_destination */

/* localdecomp:start mp_transition_source */
/* mp_transition_source: Return the source level saved for matching transition events. */
s32 mp_transition_source(void) {
    return mp_transition_source_level;
}
/* localdecomp:end mp_transition_source */

LINKER_REMNANT("asm/mp_core/remnants", func_00294A48);
