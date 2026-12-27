#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L01_0045F1E8 */
extern u8 music_state[];

/* Asks the music state for a track: nothing if it is already playing with no request pending;
   otherwise sets it directly when idle, or stores it with argument as the pending request. */
void music_request_track(s32 track, s32 argument)
{
    struct MusicState2 *music = music_state;

    if (music->track_48 == track && music->track_3C == -1)
        return;
    if (track != -1)
        track &= 0xFF;
    /* This masks the track again, not the argument; probably a slip in the original. */
    if (argument != -1)
        track &= 0xFF;
    if (music->unk_4E == 0 && music->unk_C6 == 0) {
        music->track_48 = track;
        return;
    }
    {
        struct MusicState2 *pending = music_state;

        pending->track_3C = track;
        pending->argument = argument;
    }
}
/* localdecomp:end func_L01_0045F1E8 */
