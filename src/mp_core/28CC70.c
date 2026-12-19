#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028CC70 */
extern int D_001F0A00[];
extern u8 D_00225660[];
extern int func_00194768(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x44]; StreamChannel channel[3]; } StreamState;
extern void func_0028DD90(int, long);

/* from rac2-decomp's func_002B6D80 */
void func_0028CC70(int index, int mode, int volume)
{
    StreamState *s = (StreamState *)D_00225660;
    SoundTable *d;
    long first, second;
    int offset;

    if (s->channel[0].state == 9) return;
    if (s->channel[0].handle == 0 || s->channel[0].handle == 0xffffffffU) return;
    d = (SoundTable *)D_001F0A00;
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
    func_00194768(first, second, 0, 0, (short)volume, 0, 1, s->channel[0].handle, 0, 8,
                  func_0028DD90, (unsigned int)&s->channel[0]);
}
/* localdecomp:end func_0028CC70 */

/* localdecomp:start func_0028CD70 */
typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 pad8[4];
    s16 crossfade;
    u8 padE[2];
    s32 poll_interval;
    s32 sample_rate;
} Channel_005C1CB8;
typedef struct {
    u8 pad0[0xBC];
    Channel_005C1CB8 channel[1];
} Stream_005C1CB8;
typedef struct {
    s32 offset;
    s32 size;
} SoundEntry_005C1CB8;
typedef struct {
    u8 pad0[0x7A04];
    s32 base;
    SoundEntry_005C1CB8 entries[1];
} SoundTable_005C1CB8;
extern Stream_005C1CB8 D_00225660_0028CD70;
extern SoundTable_005C1CB8 D_001F0A00_0028CD70;
extern void func_0028DD40(s32 a0, long a1);
extern s32 func_00194768_0028CD70(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

s32 func_0028CD70(s32 track, s32 index, s32 mode, s32 volume) {
    Stream_005C1CB8 *st = &D_00225660_0028CD70;
    SoundTable_005C1CB8 *d;
    long first;
    s32 offset;

    if (st->channel[0].handle == 0) {
        d = &D_001F0A00_0028CD70;
        offset = d->entries[index].offset;
        if (offset) {
            st->channel[0].flags = mode;
            st->channel[0].handle = 0xFFFFFFFFU;
            st->channel[0].track = track;
            st->channel[0].poll_interval = 10;
            st->channel[0].sample_rate = 48000;
            st->channel[0].state = 1;
            st->channel[0].crossfade = 1;
            st->channel[0].volume = volume;
            first = offset + d->base;
            func_00194768_0028CD70(first, 0, 0, 0, (s16)volume, 0, 1, 0, 0, 32,
                        func_0028DD40, (u32)&st->channel[0]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0028CD70 */
