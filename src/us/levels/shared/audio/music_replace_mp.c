#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005C1BB8 (src/levels/shared/L39_005C14A0.c) */
extern u8 mp_stream_state_level_us[];
extern u8 mp_stream_state_level_us[];
extern int mp_disc_directory_level_us[];
extern int func_00194858(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern u8 mp_stream_state_level_us[];
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x44]; StreamChannel channel[3]; } StreamState;
extern int mp_disc_directory_level_us[];
extern int func_00194858(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);

/* localdecomp:start func_L39_005BFB70 */
extern void func_0039D970(int, long);

/* from rac2-decomp's func_002B6D80 */
/* Switches the playing stream on channel 0 to entry index (state 9) when it is active: sets the
 * track, mode, volume, rate 48000 and poll interval, then starts func_00194858 over the entry's
 * range with a crossfade into the running handle. */
void music_replace_mp_us(int index, int mode, int volume)
{
    StreamState *s = (StreamState *)mp_stream_state_level_us;
    SoundTable *d;
    long first, second;
    int offset;

    if (s->channel[0].state == 9) return;
    if (s->channel[0].handle == 0 || s->channel[0].handle == 0xffffffffU) return;
    d = (SoundTable *)mp_disc_directory_level_us;
    offset = d->entries[index + 1].offset;
    if (!offset) return;
    s->channel[0].track = index;
    s->channel[0].state = 9;
    s->channel[0].flags = mode;
    s->channel[0].poll_interval = 10;
    s->channel[0].sample_rate = 48000;
    s->channel[0].volume = volume;
    s->channel[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index].offset + d->base;
    func_00194858(first, second, 0, 0, (short)volume, 0, 1, s->channel[0].handle, 0, 8,
                  func_0039D970, (unsigned int)&s->channel[0]);
}
/* localdecomp:end func_L39_005BFB70 */
