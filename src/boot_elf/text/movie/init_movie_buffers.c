#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/init_movie_buffers.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/audio_types.h"
#include "structs/movie_types.h"
#include "structs/network_types.h"
#include "structs/stream.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void queue_movie();
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern u8 disc_toc_003A8C70[];
extern u8 popup_seen_bits[];
extern u8 movie_language[];
extern s32 movie_table_index(s32);

/* localdecomp:start func_003A8B90 */
extern s32 movie_ring_first_base;
extern s32 movie_ring_first_size;
extern s32 movie_ring_second_base;
extern s32 movie_ring_second_size;
extern s32 movie_ring_offset;
extern void fast_mem_zero(s32, s32);
/* Sets up the movie player's two-part ring buffer from two memory areas, aligning each start to
   64 bytes, clearing both and resetting the allocation offset. */
void init_movie_buffers(s32 first_start, s32 first_size, s32 second_start, s32 second_size) {
    first_start = (first_start + 63) & ~63;
    second_start = (second_start + 63) & ~63;
    movie_ring_second_base = second_start;
    movie_ring_second_size = second_size;
    movie_ring_first_base = first_start;
    movie_ring_first_size = first_size;
    movie_ring_offset = 0;
    fast_mem_zero(first_start, first_size);
    fast_mem_zero(movie_ring_second_base, movie_ring_second_size);
}
/* localdecomp:end func_003A8B90 */

/* localdecomp:start func_003A8BE8 */
extern u32 movie_ring_offset_003A8BE8;
extern u32 movie_ring_first_size_003A8BE8;
/* Ring allocator over the two movie buffer areas: returns an address for size bytes (rounded up
   to 64) aligned to align. A block that would cross the end of the first area starts in the
   second. */
u32 movie_buffer_alloc(s32 size, u32 align) {
    s32 rounded_size;
    u32 offset;
    u32 new_offset;
    u32 first_size;
    u32 address;
    u32 padding;
    offset = movie_ring_offset_003A8BE8;
    first_size = movie_ring_first_size_003A8BE8;
    rounded_size = (size + 0x3F) & 0xFFFFFFC0;
    if (offset < first_size) {
        if (first_size < (u32) (offset + rounded_size)) {
            movie_ring_offset_003A8BE8 = first_size;
        }
        new_offset = movie_ring_offset_003A8BE8;
        if (new_offset < first_size) {
            goto A;
        }
    }
    address = (movie_ring_offset_003A8BE8 - movie_ring_first_size_003A8BE8) + movie_ring_second_base;
    goto done;
A:
    address = new_offset + movie_ring_first_base;
done:
    padding = address % align;
    if (padding != 0) {
        padding = align - padding;
        address += padding;
    }
    movie_ring_offset_003A8BE8 = (u32) (movie_ring_offset_003A8BE8 + (rounded_size + padding));
    return address;
}
/* localdecomp:end func_003A8BE8 */

/* localdecomp:start func_003A8C70 */
#ifdef VERSION_ASIA
extern s32 func_003A8B28(s32);
extern s32 D_001DA034;
extern u8 movie_seen_flags[];
extern s32 popup_queue[];
extern u8 current_language[];
extern u8 disc_toc[];
extern void func_00392F98(s32 *);
extern void func_003A8D38(s32, s32, s32, s32, s32);

extern s32 movie_without_subtitles;
__asm__(".extern movie_without_subtitles, 4");

typedef struct {
     u8 pad_00[0xC];
     s32 unk_0C;
} InitMovieBuffersEntryOffsetView;

void func_003A8C70(s32 movie_id) {
    u32 *seen_word;
    s32 movie_index;
    s32 movie_sector;
    s32 language;
    s32 entry_offset;
    s32 movie_table;
    struct DiscToc2 *toc;
    s32 is_movie_1f;
    if (movie_id < 0) {
        D_001DA034 = 0;
        return;
    }
    movie_index = func_003A8B28(movie_id);
    seen_word = (u32 *)(movie_seen_flags + (((u32)movie_id >> 2) << 2));
    *seen_word |= 1 << (movie_id & 0x1F);
    func_00392F98(popup_queue);
    toc = disc_toc;
    movie_table = (s32)toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    movie_sector = *(s32 *)(entry_offset + movie_table);
    language = current_language[0];
    if (popup_queue[0]) language = 0;
#ifdef VERSION_JP
    movie_without_subtitles = movie_id == 0x2B;
#endif
    is_movie_1f = (u32)(movie_index - 0x1F) < 2;
    func_003A8D38(movie_sector + toc->unk_04, *(s32 *)&((InitMovieBuffersEntryOffsetView *)(disc_toc + entry_offset))->unk_0C, (movie_index << 4) + movie_table, language, is_movie_1f);
}
#else
extern s32 D_001DA034;
extern s32 D_00227400[];
extern void func_00392F98(s32 *);
extern void func_003A8D38(s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} InitMovieBuffersEntryOffset;

/* Queues movie movie_id to be played: marks it as seen and records its disc location, language
   and whether it is movie 0x1F. A negative id clears the queued movie. */
void func_003A8C70(s32 movie_id) {
    u32 *seen_word;
    s32 movie_index;
    s32 movie_sector;
    s32 language;
    s32 entry_offset;
    s32 movie_table;
    struct DiscTocRecord *disc_toc;
    s32 is_movie_1f;
    if (movie_id < 0) {
        D_001DA034 = 0;
        return;
    }
    movie_index = func_003A8B28(movie_id);
    seen_word = (u32 *)(D_00142BA0 + (((u32)movie_id >> 2) << 2));
    *seen_word |= 1 << (movie_id & 0x1F);
    func_00392F98(D_00227400);
    disc_toc = D_00160C40_003A8C70;
    movie_table = (s32)disc_toc + 8;
    movie_sector = *(s32 *)(((movie_index * 4 + 2) << 2) + movie_table);
    language = D_00143A07[0];
    if (D_00227400[0]) language = 0;
    is_movie_1f = movie_index == 0x1F;
    func_003A8D38(movie_sector + disc_toc->unk_04, *(s32 *)&((InitMovieBuffersEntryOffset *)(D_00160C40_003A8C70 + ((movie_index * 4 + 2) << 2)))->unk_0C, (movie_index << 4) + movie_table, language, is_movie_1f);
}
#endif
/* localdecomp:end func_003A8C70 */
