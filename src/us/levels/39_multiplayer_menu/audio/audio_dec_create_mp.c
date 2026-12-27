#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006059C0 */
typedef struct {
    s32 unk_00;
    s32 mode;
    u8 unk_08[0x28];
    s32 unk_30;
    s32 buffer;
    s32 unk_38;
    s32 unk_3C;
    s32 buffer_size;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    u8 unk_54[4];
    s32 unk_58;
    s32 unk_5C;
} MpAudioDecoder;

extern s32 sound_open_movie_us(s32, s32, s32, s32, s32, s32);

/* Initialises a buffer object with the two arguments and a mode, zeroes its counters, picks a size
 * (0x6000, 0x400 or 0xC000) by mode, allocates it with `sound_open_movie_us` and returns whether the
 * allocation succeeded (id >= 0). */
s32 audio_dec_create_mp_us(MpAudioDecoder *o, s32 a1, s32 a2, s32 mode) {
    s32 z = 0;
    o->buffer = a1;
    o->buffer_size = a2;
    o->unk_00 = 0;
    o->mode = mode;
    o->unk_30 = 0;
    o->unk_38 = 0;
    o->unk_3C = 0;
    o->unk_44 = 0;
    o->unk_50 = 0;
    o->unk_58 = 0;
    o->unk_5C = 0;
    if (mode == 2) {
        o->unk_4C = 0x6000;
    } else if (mode == 3) {
        o->unk_4C = 0x400;
    } else {
        o->unk_4C = 0xC000;
    }
    o->unk_48 = sound_open_movie_us(o->unk_4C, 0x1000, 0x400, 0, 2, o->mode);
    return o->unk_48 >= z;
}
/* localdecomp:end func_L39_006059C0 */
