#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/audio_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L39_005BF920 */
extern u8 mp_stream_state_level_us[];
extern int mp_disc_directory_level_us[];
extern int sound_play_vag_parts_us(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void music_started_callback_us(int, long);

/* Starts a stream on channel 0 for sound table entry index: sets its handle, mode, volume and rate
 * fields from the table's offsets, and starts reading unless the channel is already busy. */
void stream_start_from_table_us(int index, int mode, int volume)
{
    StreamState *s;
    StreamStartFromTableSoundTable *d;
    long first, second;
    int offset;
    s = (StreamState *)mp_stream_state_level_us;
    if (s->channels[0].handle) return;
    d = (StreamStartFromTableSoundTable *)mp_disc_directory_level_us;
    offset = d->entries[index].offset;
    if (!offset) return;
    s->channels[0].handle = 0xffffffffU;
    s->channels[0].state = 1;
    s->channels[0].position = 10;
    s->channels[0].time_left = 48000;
    s->channels[0].track = index;
    s->channels[0].flags = mode;
    s->channels[0].volume = volume;
    s->channels[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index + 1].offset + d->base;
    sound_play_vag_parts_us(first, second, 0, 0, (short)volume, 0, 1, 0, 0, 1,
                  music_started_callback_us, (unsigned int)&s->channels[0]);
}
/* localdecomp:end func_L39_005BF920 */
