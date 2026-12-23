#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0045F1E8 */
extern u8 music_state[];

/* Asks the music state for a track: nothing if it is already playing with no request pending;
   otherwise sets it directly when idle, or stores it with argument as the pending request. */
void music_request_track(s32 track, s32 argument)
{
    u8 *music = music_state;

    if (*(s16 *)(music + 0x48) == track && *(s16 *)(music + 0x3C) == -1)
        return;
    if (track != -1)
        track &= 0xFF;
    /* This masks the track again, not the argument; probably a slip in the original. */
    if (argument != -1)
        track &= 0xFF;
    if (*(s16 *)(music + 0x4E) == 0 && *(s16 *)(music + 0xC6) == 0) {
        *(s16 *)(music + 0x48) = track;
        return;
    }
    {
        u8 *pending = music_state;

        *(s16 *)(pending + 0x3C) = track;
        *(s16 *)(pending + 0x3E) = argument;
    }
}
/* localdecomp:end func_L01_0045F1E8 */
