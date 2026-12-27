#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/audio_types.h"
#include "structs/stream.h"

extern u8 mp_stream_state_level_us[];
extern int mp_disc_directory_level_us[];
extern int sound_play_vag_parts_us(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void music_play_mp_us(s32 a0, s32 a1, s32 a2);

/* localdecomp:start func_L39_005BFA78 */
extern void func_003A2A50_005BFA78(int, long);

/* from rac2-decomp's func_002B6E78 */
/* Starts streaming sound entry index on stream channel 0 if the channel is free and the entry
 * exists: fills the channel's track, mode, volume, and a time left of 48000, then starts the
 * stream between the entry's offset and the next entry's. */
void music_play_mp_us(int index, int mode, int volume)
{
    StreamState *s;
    StreamStartFromTableSoundTable *d;
    long first, second;
    int offset;
    if (index < 0) return;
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
    sound_play_vag_parts_us(first, second, 0, 0, (short)volume, 0, 1, 0, 0, 0,
                  func_003A2A50_005BFA78, (unsigned int)&s->channels[0]);
}
/* localdecomp:end func_L39_005BFA78 */
