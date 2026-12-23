#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A88B8();


/* localdecomp:start func_003A87D8 */
extern s32 D_001D8000;
extern s32 D_001D8004;
extern s32 D_001D8008;
extern s32 D_001D800C;
extern s32 D_001D8010;
extern void func_0038CBC8(s32, s32);
/* Sets up the movie player's two-part ring buffer from two memory areas, aligning each start to
   64 bytes, clearing both and resetting the allocation offset. */
void func_003A87D8(s32 first_start, s32 first_size, s32 second_start, s32 second_size) {
    first_start = (first_start + 63) & ~63;
    second_start = (second_start + 63) & ~63;
    D_001D8008 = second_start;
    D_001D800C = second_size;
    D_001D8000 = first_start;
    D_001D8004 = first_size;
    D_001D8010 = 0;
    func_0038CBC8(first_start, first_size);
    func_0038CBC8(D_001D8008, D_001D800C);
}
/* localdecomp:end func_003A87D8 */

/* localdecomp:start func_003A8830 */
extern u32 D_001D8010_003A8830;
extern u32 D_001D8004_003A8830;
extern s32 D_001D8000;
extern s32 D_001D8008;
/* Ring allocator over the two movie buffer areas: returns an address for size bytes (rounded up
   to 64) aligned to align. A block that would cross the end of the first area starts in the
   second. */
u32 func_003A8830(s32 size, u32 align) {
    s32 rounded_size;
    u32 offset;
    u32 new_offset;
    u32 first_size;
    u32 address;
    u32 padding;
    offset = D_001D8010_003A8830;
    first_size = D_001D8004_003A8830;
    rounded_size = (size + 0x3F) & 0xFFFFFFC0;
    if (offset < first_size) {
        if (first_size < (u32) (offset + rounded_size)) {
            D_001D8010_003A8830 = first_size;
        }
        new_offset = D_001D8010_003A8830;
        if (new_offset < first_size) {
            goto A;
        }
    }
    address = (D_001D8010_003A8830 - D_001D8004_003A8830) + D_001D8008;
    goto done;
A:
    address = new_offset + D_001D8000;
done:
    padding = address % align;
    if (padding != 0) {
        padding = align - padding;
        address += padding;
    }
    D_001D8010_003A8830 = (u32) (D_001D8010_003A8830 + (rounded_size + padding));
    return address;
}
/* localdecomp:end func_003A8830 */

/* localdecomp:start func_003A88B8 */
extern s32 func_003A8770(s32);
extern s32 D_001DA034;
extern u8 D_00142BA0[];
extern s32 D_00227400[];
extern u8 D_00143A07[];
extern u8 D_00160C40_003A88B8[];
extern void func_00392BB8(s32 *);
extern void func_003A8980(s32, s32, s32, s32, s32);
/* Queues movie movie_id to be played: marks it as seen and records its disc location, language
   and whether it is movie 0x1F. A negative id clears the queued movie. */
void func_003A88B8(s32 movie_id) {
    u32 *seen_word;
    s32 movie_index;
    s32 movie_sector;
    s32 language;
    s32 entry_offset;
    s32 movie_table;
    u8 *disc_toc;
    s32 is_movie_1f;
    if (movie_id < 0) {
        D_001DA034 = 0;
        return;
    }
    movie_index = func_003A8770(movie_id);
    seen_word = (u32 *)(D_00142BA0 + (((u32)movie_id >> 2) << 2));
    *seen_word |= 1 << (movie_id & 0x1F);
    func_00392BB8(D_00227400);
    disc_toc = D_00160C40_003A88B8;
    movie_table = (s32)disc_toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    movie_sector = *(s32 *)(entry_offset + movie_table);
    language = D_00143A07[0];
    if (D_00227400[0]) language = 0;
    is_movie_1f = movie_index == 0x1F;
    func_003A8980(movie_sector + *(s32 *)(disc_toc + 4), *(s32 *)(D_00160C40_003A88B8 + entry_offset + 0xC), (movie_index << 4) + movie_table, language, is_movie_1f);
}
/* localdecomp:end func_003A88B8 */
