#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/init_movie_buffers.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void queue_movie();


/* localdecomp:start func_003A87D8 */
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_first_size;
extern s32 front_movie_ring_second_base;
extern s32 front_movie_ring_second_size;
extern s32 front_movie_ring_offset;
extern void fast_mem_zero(s32, s32);
/* Sets up the movie player's two-part ring buffer from two memory areas, aligning each start to
   64 bytes, clearing both and resetting the allocation offset. */
void init_movie_buffers(s32 first_start, s32 first_size, s32 second_start, s32 second_size) {
    first_start = (first_start + 63) & ~63;
    second_start = (second_start + 63) & ~63;
    front_movie_ring_second_base = second_start;
    front_movie_ring_second_size = second_size;
    front_movie_ring_first_base = first_start;
    front_movie_ring_first_size = first_size;
    front_movie_ring_offset = 0;
    fast_mem_zero(first_start, first_size);
    fast_mem_zero(front_movie_ring_second_base, front_movie_ring_second_size);
}
/* localdecomp:end func_003A87D8 */

/* localdecomp:start func_003A8830 */
extern u32 front_movie_ring_offset_003A8830;
extern u32 front_movie_ring_first_size_003A8830;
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
    offset = front_movie_ring_offset_003A8830;
    first_size = front_movie_ring_first_size_003A8830;
    rounded_size = (size + 0x3F) & 0xFFFFFFC0;
    if (offset < first_size) {
        if (first_size < (u32) (offset + rounded_size)) {
            front_movie_ring_offset_003A8830 = first_size;
        }
        new_offset = front_movie_ring_offset_003A8830;
        if (new_offset < first_size) {
            goto A;
        }
    }
    address = (front_movie_ring_offset_003A8830 - front_movie_ring_first_size_003A8830) + front_movie_ring_second_base;
    goto done;
A:
    address = new_offset + front_movie_ring_first_base;
done:
    padding = address % align;
    if (padding != 0) {
        padding = align - padding;
        address += padding;
    }
    front_movie_ring_offset_003A8830 = (u32) (front_movie_ring_offset_003A8830 + (rounded_size + padding));
    return address;
}
/* localdecomp:end func_003A8830 */

/* localdecomp:start func_003A88B8 */
extern s32 movie_table_index(s32);
extern s32 queued_movie_size;
extern u8 movie_seen_flags[];
extern s32 popup_queue[];
extern u8 current_language[];
extern u8 disc_toc[];
extern void popup_queue_mark_seen(s32 *);
extern void set_queued_movie(s32, s32, s32, s32, s32);

extern s32 movie_without_subtitles;
__asm__(".extern movie_without_subtitles, 4");

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} InitMovieBuffersEntryOffsetView;

/* Queues movie movie_id to be played: marks it as seen and records its disc location, language
   and whether it is movie 0x1F. A negative id clears the queued movie. */
void queue_movie(s32 movie_id) {
    u32 *seen_word;
    s32 movie_index;
    s32 movie_sector;
    s32 language;
    s32 entry_offset;
    s32 movie_table;
    struct DiscToc2 *toc;
    s32 is_movie_1f;
#ifdef VERSION_JP
    s32 movie_size;
#endif
    if (movie_id < 0) {
        queued_movie_size = 0;
        return;
    }
    movie_index = movie_table_index(movie_id);
    seen_word = (u32 *)(movie_seen_flags + (((u32)movie_id >> 2) << 2));
    *seen_word |= 1 << (movie_id & 0x1F);
    popup_queue_mark_seen(popup_queue);
    toc = disc_toc;
    movie_table = (s32)toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    movie_sector = *(s32 *)(entry_offset + movie_table);
#ifdef VERSION_JP
    movie_size = *(s32 *)&((InitMovieBuffersEntryOffsetView *)(disc_toc + entry_offset))->unk_0C;
#endif
    language = current_language[0];
    if (popup_queue[0]) language = 0;
#ifdef VERSION_JP
    movie_without_subtitles = movie_id == 0x2B;
    is_movie_1f = (u32)(movie_index - 0x1F) < 2;
    set_queued_movie(movie_sector + toc->unk_04, movie_size, (movie_index << 4) + movie_table, language, is_movie_1f);
#else
#ifdef VERSION_KR
    is_movie_1f = (u32)(movie_index - 0x1F) < 2;
#else
    is_movie_1f = movie_index == 0x1F;
#endif
    set_queued_movie(movie_sector + toc->unk_04, *(s32 *)&((InitMovieBuffersEntryOffsetView *)(disc_toc + entry_offset))->unk_0C, (movie_index << 4) + movie_table, language, is_movie_1f);
#endif
}
/* localdecomp:end func_003A88B8 */
