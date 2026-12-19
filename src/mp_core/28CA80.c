#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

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
} Channel_0028CA80;
typedef struct {
    u8 pad0[0x44];
    Channel_0028CA80 channel[1];
} Stream_0028CA80;
typedef struct {
    s32 offset;
    s32 size;
} SoundEntry_0028CA80;
typedef struct {
    u8 pad0[0x7A04];
    s32 base;
    SoundEntry_0028CA80 entries[1];
} SoundTable_0028CA80;
extern u8 D_00225660[];
extern s32 D_001F0A00[];
extern void func_0028DCD0(void *a0, long a1);
extern void func_0028DDE8(s32 a0, long a1);
extern s32 func_00194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                         s32 a8, s32 a9, void *a10, long a11);

/* localdecomp:start func_0028CA80 */
void func_0028CA80(s32 index, s32 mode, s32 volume)
{
    Stream_0028CA80 *s = (Stream_0028CA80 *)D_00225660;
    SoundTable_0028CA80 *d;
    long first, second;
    s32 offset;

    if (s->channel[0].handle != 0)
        return;
    d = (SoundTable_0028CA80 *)D_001F0A00;
    offset = d->entries[index].offset;
    if (!offset)
        return;
    s->channel[0].handle = 0xFFFFFFFF;
    s->channel[0].track = index;
    s->channel[0].state = 1;
    s->channel[0].flags = mode;
    s->channel[0].poll_interval = 10;
    s->channel[0].sample_rate = 48000;
    s->channel[0].volume = volume;
    s->channel[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index + 1].offset + d->base;
    func_00194768(first, second, 0, 0, (s16)volume, 0, 1, 0, 0, 1,
                  func_0028DCD0, (u32)&s->channel[0]);
}
/* localdecomp:end func_0028CA80 */

/* localdecomp:start func_0028CB78 */
void func_0028CB78(s32 index, s32 mode, s32 volume)
{
    Stream_0028CA80 *s;
    SoundTable_0028CA80 *d;
    long first, second;
    s32 offset;

    if (index < 0)
        return;
    s = (Stream_0028CA80 *)D_00225660;
    if (s->channel[0].handle != 0)
        return;
    d = (SoundTable_0028CA80 *)D_001F0A00;
    offset = d->entries[index].offset;
    if (!offset)
        return;
    s->channel[0].handle = 0xFFFFFFFF;
    s->channel[0].track = index;
    s->channel[0].state = 1;
    s->channel[0].flags = mode;
    s->channel[0].poll_interval = 10;
    s->channel[0].sample_rate = 48000;
    s->channel[0].volume = volume;
    s->channel[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index + 1].offset + d->base;
    func_00194768(first, second, 0, 0, (s16)volume, 0, 1, 0, 0, 0,
                  func_0028DDE8, (u32)&s->channel[0]);
}
/* localdecomp:end func_0028CB78 */
