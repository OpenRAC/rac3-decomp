#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/audio_types.h"
#include "structs/stream.h"

extern u8 mp_stream_state_level_us[];
extern int mp_disc_directory_level_us[];
extern int sound_play_vag_parts_us(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);

/* localdecomp:start func_L39_005BFB70 */
extern void func_0039D970(int, long);

/* from rac2-decomp's func_002B6D80 */
/* Switches the playing stream on channel 0 to entry index (state 9) when it is active: sets the
 * track, mode, volume, and a time left of 48000, then starts `sound_play_vag_parts_us` over the entry's
 * range with a crossfade into the running handle. */
void music_replace_mp_us(int index, int mode, int volume)
{
    StreamState *s = (StreamState *)mp_stream_state_level_us;
    StreamStartFromTableSoundTable *d;
    long first, second;
    int offset;

    if (s->channels[0].state == 9) return;
    if (s->channels[0].handle == 0 || s->channels[0].handle == 0xffffffffU) return;
    d = (StreamStartFromTableSoundTable *)mp_disc_directory_level_us;
    offset = d->entries[index + 1].offset;
    if (!offset) return;
    s->channels[0].track = index;
    s->channels[0].state = 9;
    s->channels[0].flags = mode;
    s->channels[0].position = 10;
    s->channels[0].time_left = 48000;
    s->channels[0].volume = volume;
    s->channels[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index].offset + d->base;
    sound_play_vag_parts_us(first, second, 0, 0, (short)volume, 0, 1, s->channels[0].handle, 0, 8,
                  func_0039D970, (unsigned int)&s->channels[0]);
}
/* localdecomp:end func_L39_005BFB70 */
