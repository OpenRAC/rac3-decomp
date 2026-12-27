#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_select_movie(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_select_movie */
extern s32 mp_local_movie_index(s32);
extern s32 mp_movie_sector_count;
extern u8 mp_seen_movies[];
extern s32 mp_movie_event_ring[];
extern u8 mp_menu_language_index[];
extern u8 mp_disc_directory_00298AD8[];
extern void mp_mark_ring_entries(s32 *);
extern void mp_prepare_movie_playback(s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} SelectMovieDirectory;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} SelectMovieSectorOffset;


/*
 * Mark a movie ID seen and prepare its disc record for the current language. A negative ID clears
 * the pending movie length.
 */
void mp_select_movie(s32 movieId) {
    u32 *seenWord;
    s32 localIndex;
    s32 relativeSector;
    s32 language;
    s32 sectorOffset;
    s32 records;
    SelectMovieDirectory *directory;
    s32 specialMovie;
    if (movieId < 0) {
        mp_movie_sector_count = 0;
        return;
    }
    localIndex = mp_local_movie_index(movieId);
    seenWord = (u32 *)(mp_seen_movies + (((u32)movieId >> 2) << 2));
    *seenWord |= 1 << (movieId & 0x1F);
    mp_mark_ring_entries(mp_movie_event_ring);
    directory = mp_disc_directory_00298AD8;
    records = (s32)directory + 8;
    /* Each movie has a 16-byte entry with its sector at offset 8. */
    sectorOffset = (localIndex * 4 + 2) << 2;
    relativeSector = *(s32 *)(sectorOffset + records);
    language = mp_menu_language_index[0];
    if (mp_movie_event_ring[0]) language = 0;
    specialMovie = localIndex == 0x1F;
    mp_prepare_movie_playback(relativeSector + directory->unk_04, *(s32 *)&((SelectMovieSectorOffset *)(mp_disc_directory_00298AD8 + sectorOffset))->unk_0C, (localIndex << 4) + records, language, specialMovie);
}
/* localdecomp:end mp_select_movie */
