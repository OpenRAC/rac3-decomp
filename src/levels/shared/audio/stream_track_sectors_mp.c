#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/stream_track_sectors_mp.h"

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
} MpTransitionStreamChannel;
typedef struct {
    u8 pad0[0xBC];
    MpTransitionStreamChannel channel[1];
} MpTransitionStreamState;
typedef struct {
    s32 offset;
    s32 size;
} MpTransitionSoundEntry;
typedef struct {
    u8 pad0[0x7A04];
    s32 base;
    MpTransitionSoundEntry entries[1];
} MpTransitionSoundDirectory;

/* localdecomp:start func_L39_005C14A0 */
typedef struct { s32 off; s32 size; } MpDiscRange;
typedef struct { MpDiscRange e[41]; s32 pad; } MpStreamOffsetRow;
typedef struct {
    u8 pad0[0x1284];
    s32 base1284;
    u8 pad1288[0x1E78 - 0x1288];
    MpDiscRange e1E78[1];
    u8 pad1E80[0x224C - 0x1E80];
    s32 base224C;
    s32 w2250[1];
    u8 pad2254[0x7A04 - 0x2254];
    s32 base7A04;
    MpDiscRange e7A08[1];
    u8 pad7A10[0x921C - 0x7A10];
    s32 base921C;
} MpDiscDirectory;
typedef struct { u8 pad0[0xB7]; u8 fB7; } MpLanguageSettings;
typedef struct { s32 w[16][400]; u8 pad6400[0x564]; s32 base; } MpHighTrackDirectory;
extern MpLanguageSettings video_pal_flag_mp;
extern MpHighTrackDirectory mp_high_track_directory;
extern int mp_disc_directory[];
extern MpStreamOffsetRow mp_voice_primary_offsets_mp[];
extern MpStreamOffsetRow mp_local_stream_primary_offsets[];
extern MpStreamOffsetRow mp_local_stream_secondary_offsets[];
extern MpStreamOffsetRow mp_voice_secondary_offsets_mp[];

/* Looks up the disc sector of audio track track_id, adding the current language where the track
   is localized. The id range (thousands) picks the table; some ranges also give a companion
   sector. Both are 0 when the track is missing. */
void stream_track_sectors_mp(s32 track_id, s32 *sector, s32 *second_sector) {
    *sector = 0;
    *second_sector = 0;
    if (track_id >= 7000) {
        s32 language = video_pal_flag_mp.fB7;
        if (language) language--;
        if (mp_high_track_directory.w[language][track_id]) *sector = mp_high_track_directory.w[language][track_id] + mp_high_track_directory.base;
    } else if (track_id >= 6000) {
        MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
        s32 language = video_pal_flag_mp.fB7;
        if (language) language--;
        if (directory->e7A08[track_id - 6000 + language].off) *sector = directory->base7A04 + directory->e7A08[track_id - 6000 + language].off;
    } else if (track_id >= 5000) {
        MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
        if (directory->e1E78[track_id - 5000].off) *sector = directory->base1284 + directory->e1E78[track_id - 5000].off;
    } else if (track_id >= 4000) {
        if ((mp_voice_primary_offsets_mp[track_id].e + video_pal_flag_mp.fB7)->off) {
            MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
            *sector = directory->base1284 + mp_voice_primary_offsets_mp[track_id].e[video_pal_flag_mp.fB7].off;
            if (mp_voice_secondary_offsets_mp[track_id].e[video_pal_flag_mp.fB7].off) *second_sector = directory->base1284 + mp_voice_secondary_offsets_mp[track_id].e[video_pal_flag_mp.fB7].off;
        }
    } else if (track_id >= 3000) {
        MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
        if (directory->e7A08[track_id - 3000].off) *sector = directory->base7A04 + directory->e7A08[track_id - 3000].off;
    } else if (track_id >= 2000) {
        MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
        s32 language = video_pal_flag_mp.fB7;
        if (language) language--;
        if (directory->e7A08[track_id - 2000 + language].off) *sector = directory->base7A04 + directory->e7A08[track_id - 2000 + language].off;
    } else if (track_id >= 1000) {
        MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
        s32 language = video_pal_flag_mp.fB7;
        if (language) language--;
        if (directory->w2250[track_id - 1000 + language]) *sector = directory->base224C + directory->w2250[track_id - 1000 + language];
    } else {
        if ((mp_local_stream_primary_offsets[track_id].e + video_pal_flag_mp.fB7)->off) {
            MpDiscDirectory *directory = (MpDiscDirectory *)mp_disc_directory;
            *sector = directory->base921C + mp_local_stream_primary_offsets[track_id].e[video_pal_flag_mp.fB7].off;
            if (mp_local_stream_secondary_offsets[track_id].e[video_pal_flag_mp.fB7].off) *second_sector = directory->base921C + mp_local_stream_secondary_offsets[track_id].e[video_pal_flag_mp.fB7].off;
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
} MpMobyStreamChannel;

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
} MpSoundSlot;

typedef struct {
    u8 pad0[0xC0];
    MpSoundSlot e[1];
} MpSoundState;

typedef struct {
    u8 pad0[0x1A];
    u16 h1A;
} MpSoundBank;

extern MpSoundState mp_sound_block;
extern s32 D_001D7D40_sda;
__asm__(".extern D_001D7D40_sda, 4");
extern void stream_track_sectors_mp(s32 idx, s32 *a1, s32 *a2);
extern void stream_sound_group(s32, s32 *);
extern s32 sound_find_free_slot_mp(u8 *);
extern void stream_play_at_moby_done_mp(void *, long);
extern s32 func_L39_00194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

/* Starts a stream that plays from a moby: does nothing if the channel is busy, the track is
   missing or no sound slot is free, otherwise fills the channel and the slot and queues the
   playback. */
void stream_play_at_moby_mp(s32 track, s32 flags, u8 *moby, MpMobyStreamChannel *channel, s32 volume) {
    MpSoundBank *bank;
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
    stream_track_sectors_mp(track, &sector, &second_sector);
    stream_sound_group(track, &group);
    if (sector == 0) {
        return;
    }
    slot = sound_find_free_slot_mp(moby);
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
    bank = (MpSoundBank *)&D_001D7D40_sda;
    channel->slot = slot;
    j = slot;
    slot_flags = 0;
    mp_sound_block.e[slot].hA = -1;
    mp_sound_block.e[slot].hC = volume;
    mp_sound_block.e[slot].h8 = bank->h1A;
    mp_sound_block.e[slot].p4 = bank;
    mp_sound_block.e[slot].obj = moby;
    mp_sound_block.e[slot].w40 = 0;
    qzero(&mp_sound_block.e[slot].q30);
    if (moby != 0) {
        *(vu0_q *)&mp_sound_block.e[slot].v20 = *(vu0_q *)(moby + 0x10);
        mp_sound_block.e[slot].v20.z = mp_sound_block.e[slot].v20.z + 1.0f;
    } else {
        slot_flags = 0x11;
        qzero(&mp_sound_block.e[slot].v20);
    }
    type = 8;
    mp_sound_block.e[j].w0 = 0xFFFFFFFF;
    mp_sound_block.e[j].b10 = type;
    mp_sound_block.e[j].w58 = slot_flags;
    mp_sound_block.e[j].w14 = 0;
    mp_sound_block.e[j].hE = 0;
    func_L39_00194768(sector, second_sector, 0, 0, channel->volume, 0, group, 0, 0, 1, stream_play_at_moby_done_mp, (u32)channel);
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
} MpPromotedStreamChannel;
typedef struct {
    u8 pad0[0x6C];
    MpPromotedStreamChannel ch[2];
} MpPromotedStreamState;
extern u8 mp_stream_state[];
extern void copy_memory_aligned(void *, void *, s32);
extern void fill_words(void *, s32, s32);
extern void sound_resume_vag(s32);

/* If the channel at +0x6C is idle and the one at +0x94 is ready, moves the latter into the
   former and resumes it. Returns 1 if it did. */
s32 stream_promote_queued_mp(void) {
    MpPromotedStreamState *stream = (MpPromotedStreamState *)mp_stream_state;
    if (stream->ch[0].state != 0) {
        return 0;
    }
    if (stream->ch[1].state != 3) {
        return 0;
    }
    if (stream->ch[1].handle == 0) {
        return 0;
    }
    copy_memory_aligned(&stream->ch[0], &stream->ch[1], 0x28);
    fill_words(&stream->ch[1], 0, 0x28);
    stream->ch[1].track = -1;
    stream->ch[1].f20 = -1;
    sound_resume_vag(stream->ch[0].handle);
    stream->ch[0].state = 4;
    return 1;
}
/* localdecomp:end func_L39_005C18C8 */

/* localdecomp:start func_L39_005C1968 */
extern u8 mp_stream_state[];
typedef struct { int offset, size; } MpSoundEntry;
typedef struct { char pad[0x7a04]; int base; MpSoundEntry entries[1]; } MpSoundDirectory;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} MpStreamChannel;
typedef struct { u8 pad[0x44]; MpStreamChannel channel[3]; } MpStreamState;
extern int mp_disc_directory[];
extern int sound_play_vag_parts(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));
extern void music_started_callback(int, long);

/* from rac2-decomp's func_002B6D80 */
/* Starts track index on the main stream channel, if that channel is free and the track exists.
   Used to start the track that follows a fade. */
void music_play_queued_mp(int track, int flags, int volume)
{
    MpStreamState *stream = (MpStreamState *)mp_stream_state;
    MpSoundDirectory *directory;
    long sector, second_sector;
    int offset;
    if (stream->channel[0].handle) return;
    directory = (MpSoundDirectory *)mp_disc_directory;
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
    sound_play_vag_parts(sector, second_sector, 0, 0, (short)volume, 0, 1, 0, 0, 1,
                  music_started_callback, (unsigned int)&stream->channel[0]);
}
/* localdecomp:end func_L39_005C1968 */

/* localdecomp:start func_L39_005C1A60 */
extern s32 mp_music_range_first;
extern s32 mp_music_range_count;
extern s16 mp_music_channel_state[];
extern s32 rand_int_mp(s32 a0, s32 a1);
extern void music_request_track(s32 a0, s32 a1);
extern void music_play_mp(s32 a0, s32 a1, s32 a2);

/* Plays a random song from first to last (songs are pairs of tracks) and remembers the range; if
   the main channel is playing, the song is requested from the music state instead of being
   started at once. */
void music_play_random_mp(s32 first_song, s32 last_song) {
    s32 track;
    mp_music_range_first = first_song;
    mp_music_range_count = last_song - first_song + 1;
    track = rand_int_mp(first_song, last_song) * 2;
    if (mp_music_channel_state[0] == 4) {
        music_request_track(track, -1);
    } else {
        music_play_mp(track, 1, 1024);
    }
}
/* localdecomp:end func_L39_005C1A60 */

/* localdecomp:start func_L39_005C1AC0 */
extern u8 mp_stream_state[];
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x44]; StreamChannel channel[3]; } StreamState;
extern int mp_disc_directory[];
extern int sound_play_vag_parts(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));
extern void music_primary_start_callback(int, long);

/* from rac2-decomp's func_002B6E78 */
/* Starts track index on the main stream channel if it is free; a negative index or a missing
   track does nothing. */
void music_play_mp(int track, int flags, int volume)
{
    StreamState *stream;
    SoundTable *directory;
    long sector, second_sector;
    int offset;
    if (track < 0) return;
    stream = (StreamState *)mp_stream_state;
    if (stream->channel[0].handle) return;
    directory = (SoundTable *)mp_disc_directory;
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
    sound_play_vag_parts(sector, second_sector, 0, 0, (short)volume, 0, 1, 0, 0, 0,
                  music_primary_start_callback, (unsigned int)&stream->channel[0]);
}
/* localdecomp:end func_L39_005C1AC0 */

/* localdecomp:start func_L39_005C1BB8 */
extern void music_primary_replace_callback(int, long);

/* from rac2-decomp's func_002B6D80 */
/* Queues track index to replace the stream now playing on the main channel, unless that channel
   is idle or already replacing. */
void music_replace_mp(int track, int flags, int volume)
{
    StreamState *stream = (StreamState *)mp_stream_state;
    SoundTable *directory;
    long sector, second_sector;
    int offset;

    if (stream->channel[0].state == 9) return;
    if (stream->channel[0].handle == 0 || stream->channel[0].handle == 0xffffffffU) return;
    directory = (SoundTable *)mp_disc_directory;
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
    sound_play_vag_parts(sector, second_sector, 0, 0, (short)volume, 0, 1, stream->channel[0].handle, 0, 8,
                  music_primary_replace_callback, (unsigned int)&stream->channel[0]);
}
/* localdecomp:end func_L39_005C1BB8 */

/* localdecomp:start func_L39_005C1CB8 */
extern MpTransitionStreamState mp_stream_state_short;
extern MpTransitionSoundDirectory mp_disc_directory_short;
extern void music_transition_start_callback(s32 a0, long a1);
extern s32 sound_play_vag_parts_short(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

/* Starts the directory sound sound_index on the fourth stream channel, used for transitions, and
   records queued_track as its track number. Returns 1 if started, 0 if the channel is busy or
   the track is missing. */
s32 music_transition_start_mp(s32 queued_track, s32 sound_index, s32 flags, s32 volume) {
    MpTransitionStreamState *stream = &mp_stream_state_short;
    MpTransitionSoundDirectory *directory;
    long sector;
    s32 offset;

    if (stream->channel[0].handle == 0) {
        directory = &mp_disc_directory_short;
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
            sound_play_vag_parts_short(sector, 0, 0, 0, (s16)volume, 0, 1, 0, 0, 32,
                        music_transition_start_callback, (u32)&stream->channel[0]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_005C1CB8 */
