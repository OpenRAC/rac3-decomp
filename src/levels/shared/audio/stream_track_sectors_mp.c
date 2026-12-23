#include "common.h"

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

/* localdecomp:start func_L39_005C14A0 */
typedef struct { s32 off; s32 size; } E_005C14A0;
typedef struct { E_005C14A0 e[41]; s32 pad; } Row_005C14A0;
typedef struct {
    u8 pad0[0x1284];
    s32 base1284;
    u8 pad1288[0x1E78 - 0x1288];
    E_005C14A0 e1E78[1];
    u8 pad1E80[0x224C - 0x1E80];
    s32 base224C;
    s32 w2250[1];
    u8 pad2254[0x7A04 - 0x2254];
    s32 base7A04;
    E_005C14A0 e7A08[1];
    u8 pad7A10[0x921C - 0x7A10];
    s32 base921C;
} Tab_005C14A0;
typedef struct { u8 pad0[0xB7]; u8 fB7; } Cfg_005C14A0;
typedef struct { s32 w[16][400]; u8 pad6400[0x564]; s32 base; } Big_005C14A0;
extern Cfg_005C14A0 D_L39_001A5810;
extern Big_005C14A0 D_001EC2E8;
extern int D_001F0A00[];
extern Row_005C14A0 D_L39_000AD980[];
extern Row_005C14A0 D_001F9C20[];
extern Row_005C14A0 D_001F9C24[];
extern Row_005C14A0 D_L39_000AD984[];

/* Looks up the disc sector of audio track track_id, adding the current language where the track
   is localized. The id range (thousands) picks the table; some ranges also give a companion
   sector. Both are 0 when the track is missing. */
void func_L39_005C14A0(s32 track_id, s32 *sector, s32 *second_sector) {
    *sector = 0;
    *second_sector = 0;
    if (track_id >= 7000) {
        s32 language = D_L39_001A5810.fB7;
        if (language) language--;
        if (D_001EC2E8.w[language][track_id]) *sector = D_001EC2E8.w[language][track_id] + D_001EC2E8.base;
    } else if (track_id >= 6000) {
        Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
        s32 language = D_L39_001A5810.fB7;
        if (language) language--;
        if (directory->e7A08[track_id - 6000 + language].off) *sector = directory->base7A04 + directory->e7A08[track_id - 6000 + language].off;
    } else if (track_id >= 5000) {
        Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
        if (directory->e1E78[track_id - 5000].off) *sector = directory->base1284 + directory->e1E78[track_id - 5000].off;
    } else if (track_id >= 4000) {
        if ((D_L39_000AD980[track_id].e + D_L39_001A5810.fB7)->off) {
            Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
            *sector = directory->base1284 + D_L39_000AD980[track_id].e[D_L39_001A5810.fB7].off;
            if (D_L39_000AD984[track_id].e[D_L39_001A5810.fB7].off) *second_sector = directory->base1284 + D_L39_000AD984[track_id].e[D_L39_001A5810.fB7].off;
        }
    } else if (track_id >= 3000) {
        Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
        if (directory->e7A08[track_id - 3000].off) *sector = directory->base7A04 + directory->e7A08[track_id - 3000].off;
    } else if (track_id >= 2000) {
        Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
        s32 language = D_L39_001A5810.fB7;
        if (language) language--;
        if (directory->e7A08[track_id - 2000 + language].off) *sector = directory->base7A04 + directory->e7A08[track_id - 2000 + language].off;
    } else if (track_id >= 1000) {
        Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
        s32 language = D_L39_001A5810.fB7;
        if (language) language--;
        if (directory->w2250[track_id - 1000 + language]) *sector = directory->base224C + directory->w2250[track_id - 1000 + language];
    } else {
        if ((D_001F9C20[track_id].e + D_L39_001A5810.fB7)->off) {
            Tab_005C14A0 *directory = (Tab_005C14A0 *)D_001F0A00;
            *sector = directory->base921C + D_001F9C20[track_id].e[D_L39_001A5810.fB7].off;
            if (D_001F9C24[track_id].e[D_L39_001A5810.fB7].off) *second_sector = directory->base921C + D_001F9C24[track_id].e[D_L39_001A5810.fB7].off;
        }
    }
}
/* localdecomp:end func_L39_005C14A0 */

/* localdecomp:start func_L39_005C1700 */
#include "vu0.h"

typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 padC[4];
    s16 f10;
    u8 pad12[2];
    s32 poll_interval;
    s32 sample_rate;
    u8 *obj;
    s32 slot;
    s32 f24;
} Chan_005C1700;

typedef struct {
    u32 w0;
    void *p4;
    u16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u8 b10;
    u8 pad11[3];
    s32 w14;
    u8 pad18[4];
    u8 *obj;
    vu0_v4 v20;
    vu0_q q30;
    s32 w40;
    u8 pad44[0x14];
    u32 w58;
    u8 pad5C[0x24];
} Ent_005C1700;

typedef struct {
    u8 pad0[0xC0];
    Ent_005C1700 e[1];
} Tab_005C1700;

typedef struct {
    u8 pad0[0x1A];
    u16 h1A;
} G_005C1700;

extern Tab_005C1700 D_L39_001FE020;
extern s32 D_001D7D40_sda;
__asm__(".extern D_001D7D40_sda, 4");
extern void func_L39_005C14A0(s32 idx, s32 *a1, s32 *a2);
extern void func_003A1350(s32, s32 *);
extern s32 func_L39_005F30E0(u8 *);
extern void func_L39_005C2C78(void *, long);
extern s32 func_L39_00194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

/* Starts a stream that plays from a moby: does nothing if the channel is busy, the track is
   missing or no sound slot is free, otherwise fills the channel and the slot and queues the
   playback. */
void func_L39_005C1700(s32 track, s32 flags, u8 *moby, Chan_005C1700 *channel, s32 volume) {
    G_005C1700 *bank;
    s32 sector;
    s32 second_sector;
    s32 group;
    s32 slot;
    s32 slot_flags;
    s32 j;
    s32 type;

    if (channel->handle != 0) {
        return;
    }
    func_L39_005C14A0(track, &sector, &second_sector);
    func_003A1350(track, &group);
    if (sector == 0) {
        return;
    }
    slot = func_L39_005F30E0(moby);
    if (slot == -1) {
        return;
    }
    channel->handle = 0xFFFFFFFF;
    channel->state = 1;
    channel->track = track;
    channel->poll_interval = 10;
    channel->sample_rate = 48000;
    channel->volume = volume;
    channel->f10 = 0;
    channel->flags = flags;
    channel->f24 = 600;
    channel->obj = moby;
    bank = (G_005C1700 *)&D_001D7D40_sda;
    channel->slot = slot;
    j = slot;
    slot_flags = 0;
    D_L39_001FE020.e[slot].hA = -1;
    D_L39_001FE020.e[slot].hC = volume;
    D_L39_001FE020.e[slot].h8 = bank->h1A;
    D_L39_001FE020.e[slot].p4 = bank;
    D_L39_001FE020.e[slot].obj = moby;
    D_L39_001FE020.e[slot].w40 = 0;
    qzero(&D_L39_001FE020.e[slot].q30);
    if (moby != 0) {
        *(vu0_q *)&D_L39_001FE020.e[slot].v20 = *(vu0_q *)(moby + 0x10);
        D_L39_001FE020.e[slot].v20.z = D_L39_001FE020.e[slot].v20.z + 1.0f;
    } else {
        slot_flags = 0x11;
        qzero(&D_L39_001FE020.e[slot].v20);
    }
    type = 8;
    D_L39_001FE020.e[j].w0 = 0xFFFFFFFF;
    D_L39_001FE020.e[j].b10 = type;
    D_L39_001FE020.e[j].w58 = slot_flags;
    D_L39_001FE020.e[j].w14 = 0;
    D_L39_001FE020.e[j].hE = 0;
    func_L39_00194768(sector, second_sector, 0, 0, channel->volume, 0, group, 0, 0, 1, func_L39_005C2C78, (u32)channel);
}
/* localdecomp:end func_L39_005C1700 */

/* localdecomp:start func_L39_005C18C8 */
typedef struct {
    s32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 padC[0x14];
    s32 f20;
    u8 pad24[4];
} Chan_005C18C8;
typedef struct {
    u8 pad0[0x6C];
    Chan_005C18C8 ch[2];
} State_005C18C8;
extern u8 D_00225660[];
extern void func_0038CC88(void *, void *, s32);
extern void func_0038CB78(void *, s32, s32);
extern void func_194888(s32);

/* If the channel at +0x6C is idle and the one at +0x94 is ready, moves the latter into the
   former and resumes it. Returns 1 if it did. */
s32 func_L39_005C18C8(void) {
    State_005C18C8 *stream = (State_005C18C8 *)D_00225660;
    if (stream->ch[0].state != 0) {
        return 0;
    }
    if (stream->ch[1].state != 3) {
        return 0;
    }
    if (stream->ch[1].handle == 0) {
        return 0;
    }
    func_0038CC88(&stream->ch[0], &stream->ch[1], 0x28);
    func_0038CB78(&stream->ch[1], 0, 0x28);
    stream->ch[1].track = -1;
    stream->ch[1].f20 = -1;
    func_194888(stream->ch[0].handle);
    stream->ch[0].state = 4;
    return 1;
}
/* localdecomp:end func_L39_005C18C8 */

/* localdecomp:start func_L39_005C1968 */
extern u8 D_00225660[];
typedef struct { int offset, size; } SoundEntry_005C1968;
typedef struct { char pad[0x7a04]; int base; SoundEntry_005C1968 entries[1]; } SoundTable_005C1968;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel_005C1968;
typedef struct { u8 pad[0x44]; StreamChannel_005C1968 channel[3]; } StreamState_005C1968;
extern int D_001F0A00[];
extern int func_00194768(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));
extern void func_003A2938(int, long);

/* from rac2-decomp's func_002B6D80 */
/* Starts track index on the main stream channel, if that channel is free and the track exists.
   Used to start the track that follows a fade. */
void func_L39_005C1968(int track, int flags, int volume)
{
    StreamState_005C1968 *stream = (StreamState_005C1968 *)D_00225660;
    SoundTable_005C1968 *directory;
    long sector, second_sector;
    int offset;
    if (stream->channel[0].handle) return;
    directory = (SoundTable_005C1968 *)D_001F0A00;
    offset = directory->entries[track].offset;
    if (!offset) return;
    stream->channel[0].handle = 0xffffffffU;
    stream->channel[0].state = 1;
    stream->channel[0].track = track;
    stream->channel[0].flags = flags;
    stream->channel[0].poll_interval = 10;
    stream->channel[0].sample_rate = 48000;
    stream->channel[0].volume = volume;
    stream->channel[0].crossfade = 0;
    sector = offset + directory->base;
    second_sector = directory->entries[track + 1].offset + directory->base;
    func_00194768(sector, second_sector, 0, 0, (short)volume, 0, 1, 0, 0, 1,
                  func_003A2938, (unsigned int)&stream->channel[0]);
}
/* localdecomp:end func_L39_005C1968 */

/* localdecomp:start func_L39_005C1A60 */
extern s32 D_L39_00243478;
extern s32 D_L39_0024347C;
extern s16 D_L39_002256AE[];
extern s32 func_L39_005B43C8(s32 a0, s32 a1);
extern void func_L01_0045F1E8(s32 a0, s32 a1);
extern void func_L39_005C1AC0(s32 a0, s32 a1, s32 a2);

/* Plays a random song from first to last (songs are pairs of tracks) and remembers the range; if
   the main channel is playing, the song is requested from the music state instead of being
   started at once. */
void func_L39_005C1A60(s32 first_song, s32 last_song) {
    s32 track;
    D_L39_00243478 = first_song;
    D_L39_0024347C = last_song - first_song + 1;
    track = func_L39_005B43C8(first_song, last_song) * 2;
    if (D_L39_002256AE[0] == 4) {
        func_L01_0045F1E8(track, -1);
    } else {
        func_L39_005C1AC0(track, 1, 1024);
    }
}
/* localdecomp:end func_L39_005C1A60 */

/* localdecomp:start func_L39_005C1AC0 */
extern u8 D_00225660[];
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x44]; StreamChannel channel[3]; } StreamState;
extern int D_001F0A00[];
extern int func_00194768(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));
extern void func_003A2A50(int, long);

/* from rac2-decomp's func_002B6E78 */
/* Starts track index on the main stream channel if it is free; a negative index or a missing
   track does nothing. */
void func_L39_005C1AC0(int track, int flags, int volume)
{
    StreamState *stream;
    SoundTable *directory;
    long sector, second_sector;
    int offset;
    if (track < 0) return;
    stream = (StreamState *)D_00225660;
    if (stream->channel[0].handle) return;
    directory = (SoundTable *)D_001F0A00;
    offset = directory->entries[track].offset;
    if (!offset) return;
    stream->channel[0].handle = 0xffffffffU;
    stream->channel[0].state = 1;
    stream->channel[0].poll_interval = 10;
    stream->channel[0].sample_rate = 48000;
    stream->channel[0].track = track;
    stream->channel[0].flags = flags;
    stream->channel[0].volume = volume;
    stream->channel[0].crossfade = 0;
    sector = offset + directory->base;
    second_sector = directory->entries[track + 1].offset + directory->base;
    func_00194768(sector, second_sector, 0, 0, (short)volume, 0, 1, 0, 0, 0,
                  func_003A2A50, (unsigned int)&stream->channel[0]);
}
/* localdecomp:end func_L39_005C1AC0 */

/* localdecomp:start func_L39_005C1BB8 */
extern void func_003A29F8(int, long);

/* from rac2-decomp's func_002B6D80 */
/* Queues track index to replace the stream now playing on the main channel, unless that channel
   is idle or already replacing. */
void func_L39_005C1BB8(int track, int flags, int volume)
{
    StreamState *stream = (StreamState *)D_00225660;
    SoundTable *directory;
    long sector, second_sector;
    int offset;

    if (stream->channel[0].state == 9) return;
    if (stream->channel[0].handle == 0 || stream->channel[0].handle == 0xffffffffU) return;
    directory = (SoundTable *)D_001F0A00;
    offset = directory->entries[track + 1].offset;
    if (!offset) return;
    stream->channel[0].track = track;
    stream->channel[0].state = 9;
    stream->channel[0].flags = flags;
    stream->channel[0].poll_interval = 10;
    stream->channel[0].sample_rate = 48000;
    stream->channel[0].volume = volume;
    stream->channel[0].crossfade = 0;
    sector = offset + directory->base;
    second_sector = directory->entries[track].offset + directory->base;
    func_00194768(sector, second_sector, 0, 0, (short)volume, 0, 1, stream->channel[0].handle, 0, 8,
                  func_003A29F8, (unsigned int)&stream->channel[0]);
}
/* localdecomp:end func_L39_005C1BB8 */

/* localdecomp:start func_L39_005C1CB8 */
extern Stream_005C1CB8 D_225660;
extern SoundTable_005C1CB8 D_1F0A00;
extern void func_003A29A8(s32 a0, long a1);
extern s32 func_194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

/* Starts the directory sound sound_index on the fourth stream channel, used for transitions, and
   records queued_track as its track number. Returns 1 if started, 0 if the channel is busy or
   the track is missing. */
s32 func_L39_005C1CB8(s32 queued_track, s32 sound_index, s32 flags, s32 volume) {
    Stream_005C1CB8 *stream = &D_225660;
    SoundTable_005C1CB8 *directory;
    long sector;
    s32 offset;

    if (stream->channel[0].handle == 0) {
        directory = &D_1F0A00;
        offset = directory->entries[sound_index].offset;
        if (offset) {
            stream->channel[0].flags = flags;
            stream->channel[0].handle = 0xFFFFFFFFU;
            stream->channel[0].track = queued_track;
            stream->channel[0].poll_interval = 10;
            stream->channel[0].sample_rate = 48000;
            stream->channel[0].state = 1;
            stream->channel[0].crossfade = 1;
            stream->channel[0].volume = volume;
            sector = offset + directory->base;
            func_194768(sector, 0, 0, 0, (s16)volume, 0, 1, 0, 0, 32,
                        func_003A29A8, (u32)&stream->channel[0]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_005C1CB8 */
