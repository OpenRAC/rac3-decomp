#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005FB708 (src/levels/shared/L39_005FB708.c) */
/* localdecomp:start func_L39_005F8F70 */
typedef struct { s32 sector; s32 size; } MovieTocEntry;
typedef struct {
    s32 header;
    s32 base;
    MovieTocEntry files[1];
} MovieToc;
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
/* localdecomp:end func_L39_005F8F70 */
