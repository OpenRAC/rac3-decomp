#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/movie_types.h"
#include "structs/frontbin_records.h"

/* localdecomp:start func_L39_005F8F70 */
#ifdef VERSION_ASIA
extern s32 movie_table_index(s32);
extern s32 queued_movie_size;
extern u8 movie_seen_flags[];
extern s32 popup_queue[];
extern u8 current_language[];
extern u8 disc_toc[];
extern void func_L39_00599130(s32 *);
extern void func_L39_005F9038(s32, s32, s32, s32, s32);

extern s32 movie_without_subtitles;
__asm__(".extern movie_without_subtitles, 4");

typedef struct {
     u8 pad_00[0xC];
     s32 unk_0C;
} InitMovieBuffersEntryOffsetView;

void mp_movie_start_us(s32 movie_id) {
    u32 *seen_word;
    s32 movie_index;
    s32 movie_sector;
    s32 language;
    s32 entry_offset;
    s32 movie_table;
    struct DiscToc2 *toc;
    s32 is_movie_1f;
#ifdef VERSION_JP
    s32 size;
#endif
    if (movie_id < 0) {
        queued_movie_size = 0;
        return;
    }
    movie_index = movie_table_index(movie_id);
    seen_word = (u32 *)(movie_seen_flags + (((u32)movie_id >> 2) << 2));
    *seen_word |= 1 << (movie_id & 0x1F);
    func_L39_00599130(popup_queue);
    toc = disc_toc;
    movie_table = (s32)toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    movie_sector = *(s32 *)(entry_offset + movie_table);
#ifdef VERSION_JP
    size = *(s32 *)&((InitMovieBuffersEntryOffsetView *)(disc_toc + entry_offset))->unk_0C;
#endif
    language = current_language[0];
    if (popup_queue[0]) language = 0;
#ifdef VERSION_JP
    movie_without_subtitles = movie_id == 0x2B;
#endif
    is_movie_1f = (u32)(movie_index - 0x1F) < 2;
    func_L39_005F9038(movie_sector + toc->unk_04, BY_VERSION(0, size, *(s32 *)&((InitMovieBuffersEntryOffsetView *)(disc_toc + entry_offset))->unk_0C), (movie_index << 4) + movie_table, language, is_movie_1f);
}
#else
extern MovieToc mp_disc_directory_level_us;
extern u32 hero_intended_velocity_us[];
extern u8 mp_menu_language_index_us[];
extern s32 movie_queue_mp_us[];
extern s32 movie_sector_size_mp_us;
extern s32 func_003A8770_005F8F70(s32);
extern void popup_queue_mark_seen_mp_us(void *);
extern void mp_movie_mode_enter_us(s32, s32, s32, s32, s32);

/* from rac2-decomp's func_002F5D40 */
/* Marks file n as requested in a bit table and starts loading it: looks up its table index and
 * takes its sector and size from the file table, then calls `mp_movie_mode_enter_us`. A negative n only
 * clears a global. */
void mp_movie_start_us(s32 n)
{
    s32 index;
    s32 flag;
    s32 i2;
    u8 v;
    s32 a0;

    if (n < 0) {
        movie_sector_size_mp_us = 0;
        return;
    }
    index = func_003A8770_005F8F70(n);
    hero_intended_velocity_us[(u32)n >> 2] |= 1 << (n & 0x1F);
    popup_queue_mark_seen_mp_us(movie_queue_mp_us);
    flag = index == 0x1F;
    a0 = mp_disc_directory_level_us.files[index * 2 + 1].sector + mp_disc_directory_level_us.base;
    v = mp_menu_language_index_us[0];
    if (movie_queue_mp_us[0] != 0) {
        v = 0;
    }
    i2 = index * 2;
    mp_movie_mode_enter_us(a0, mp_disc_directory_level_us.files[i2 + 1].size, (s32)&mp_disc_directory_level_us.files[i2], v, flag);
}
#endif
/* localdecomp:end func_L39_005F8F70 */
