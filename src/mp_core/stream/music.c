#include "common.h"
#include "structs/mp_stream_music.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_resolve_stream_sectors */
typedef struct { s32 offset; s32 size; } StreamFile;
typedef struct { StreamFile entries[41]; s32 pad; } LocalizedStreams;
typedef struct {
    u8 pad0[0x1284];
    s32 voiceBase;
    u8 pad1288[0x1E78 - 0x1288];
    StreamFile voiceFiles[1];
    u8 pad1E80[0x224C - 0x1E80];
    s32 dialogBase;
    s32 dialogOffsets[1];
    u8 pad2254[0x7A04 - 0x2254];
    s32 musicBase;
    StreamFile musicFiles[1];
    u8 pad7A10[0x921C - 0x7A10];
    s32 localBase;
} StreamDirectory;
typedef struct { u8 pad0[0xB7]; u8 language; } StreamOptions;
typedef struct { s32 offsets[16][400]; u8 pad6400[0x564]; s32 base; } ExtendedStreams;
extern StreamOptions mp_player_settings;
extern ExtendedStreams mp_high_track_directory;
extern int mp_disc_directory[];
extern LocalizedStreams mp_voice_primary_offsets[];
extern LocalizedStreams mp_local_stream_primary_offsets[];
extern LocalizedStreams mp_local_stream_secondary_offsets[];
extern LocalizedStreams mp_voice_secondary_offsets[];

/* mp_resolve_stream_sectors: Translate track into primary and optional secondary disc sectors.
   Select the archive by thousands digit and use language-specific offsets where available. */
void mp_resolve_stream_sectors(s32 track, s32 *primary, s32 *secondary) {
    *primary = 0;
    *secondary = 0;
    if (track >= 7000) {
        s32 language = mp_player_settings.language;
        if (language) language--;
        if (mp_high_track_directory.offsets[language][track]) *primary = mp_high_track_directory.offsets[language][track] + mp_high_track_directory.base;
    } else if (track >= 6000) {
        StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
        s32 language = mp_player_settings.language;
        if (language) language--;
        if (directory->musicFiles[track - 6000 + language].offset) *primary = directory->musicBase + directory->musicFiles[track - 6000 + language].offset;
    } else if (track >= 5000) {
        StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
        if (directory->voiceFiles[track - 5000].offset) *primary = directory->voiceBase + directory->voiceFiles[track - 5000].offset;
    } else if (track >= 4000) {
        if ((mp_voice_primary_offsets[track].entries + mp_player_settings.language)->offset) {
            StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
            *primary = directory->voiceBase + mp_voice_primary_offsets[track].entries[mp_player_settings.language].offset;
            if (mp_voice_secondary_offsets[track].entries[mp_player_settings.language].offset) *secondary = directory->voiceBase + mp_voice_secondary_offsets[track].entries[mp_player_settings.language].offset;
        }
    } else if (track >= 3000) {
        StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
        if (directory->musicFiles[track - 3000].offset) *primary = directory->musicBase + directory->musicFiles[track - 3000].offset;
    } else if (track >= 2000) {
        StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
        s32 language = mp_player_settings.language;
        if (language) language--;
        if (directory->musicFiles[track - 2000 + language].offset) *primary = directory->musicBase + directory->musicFiles[track - 2000 + language].offset;
    } else if (track >= 1000) {
        StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
        s32 language = mp_player_settings.language;
        if (language) language--;
        if (directory->dialogOffsets[track - 1000 + language]) *primary = directory->dialogBase + directory->dialogOffsets[track - 1000 + language];
    } else {
        if ((mp_local_stream_primary_offsets[track].entries + mp_player_settings.language)->offset) {
            StreamDirectory *directory = (StreamDirectory *)mp_disc_directory;
            *primary = directory->localBase + mp_local_stream_primary_offsets[track].entries[mp_player_settings.language].offset;
            if (mp_local_stream_secondary_offsets[track].entries[mp_player_settings.language].offset) *secondary = directory->localBase + mp_local_stream_secondary_offsets[track].entries[mp_player_settings.language].offset;
        }
    }
}
/* localdecomp:end mp_resolve_stream_sectors */

/* localdecomp:start mp_start_object_stream */
#include "vu0.h"

typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 padC[4];
    s16 crossfade;
    u8 pad12[2];
    s32 poll_interval;
    s32 sample_rate;
    u8 *obj;
    s32 slot;
    s32 timeout;
} ObjectChannel;

typedef struct {
    u32 handle;
    void *definition;
    u16 soundId;
    s16 classIndex;
    s16 volume;
    s16 pitch;
    u8 state;
    u8 pad11[3];
    s32 timer;
    u8 pad18[4];
    u8 *obj;
    vu0_v4 position;
    vu0_q velocity;
    s32 distance;
    u8 pad44[0x14];
    u32 flags;
    u8 pad5C[0x24];
} StreamSound;

typedef struct {
    u8 pad0[0xC0];
    StreamSound entries[1];
} SoundSlots;

typedef struct {
    u8 pad0[0x1A];
    u16 soundId;
} StreamDefinition;

extern SoundSlots mp_sound_state;
extern s32 mp_object_stream_definition;
__asm__(".extern mp_object_stream_definition, 4");
extern void mp_resolve_stream_sectors(s32 idx, s32 *a1, s32 *a2);
extern void mp_select_stream_group(s32, s32 *);
extern s32 mp_find_free_sound_slot_0028C658(u8 *);
extern void mp_object_stream_callback(void *, long);
extern s32 sound_play_vag_parts(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, long);

/* mp_start_object_stream: Resolve track, reserve a sound slot for the optional object and start
   playback on the idle channel using flags and volume. */
void mp_start_object_stream(s32 track, s32 flags, u8 *object, ObjectChannel *channel, s32 volume) {
    StreamDefinition *definition;
    s32 first;
    s32 second;
    s32 group;
    s32 slot;
    s32 soundFlags;
    s32 slotIndex;
    s32 state;

    if (channel->handle != 0) {
        return;
    }
    mp_resolve_stream_sectors(track, &first, &second);
    mp_select_stream_group(track, &group);
    if (first == 0) {
        return;
    }
    slot = mp_find_free_sound_slot_0028C658(object);
    if (slot == -1) {
        return;
    }
    /* The callback replaces the pending handle once playback starts. */
    channel->handle = 0xFFFFFFFF;
    channel->state = 1;
    channel->track = track;
    channel->poll_interval = 10;
    channel->sample_rate = 48000;
    channel->volume = volume;
    channel->crossfade = 0;
    channel->flags = flags;
    channel->timeout = 600;
    channel->obj = object;
    definition = (StreamDefinition *)&mp_object_stream_definition;
    channel->slot = slot;
    slotIndex = slot;
    soundFlags = 0;
    mp_sound_state.entries[slot].classIndex = -1;
    mp_sound_state.entries[slot].volume = volume;
    mp_sound_state.entries[slot].soundId = definition->soundId;
    mp_sound_state.entries[slot].definition = definition;
    mp_sound_state.entries[slot].obj = object;
    mp_sound_state.entries[slot].distance = 0;
    qzero(&mp_sound_state.entries[slot].velocity);
    if (object != 0) {
        *(vu0_q *)&mp_sound_state.entries[slot].position = *(vu0_q *)(object + 0x10);
        mp_sound_state.entries[slot].position.z = mp_sound_state.entries[slot].position.z + 1.0f;
    } else {
        soundFlags = 0x11;
        qzero(&mp_sound_state.entries[slot].position);
    }
    state = 8;
    mp_sound_state.entries[slotIndex].handle = 0xFFFFFFFF;
    mp_sound_state.entries[slotIndex].state = state;
    mp_sound_state.entries[slotIndex].flags = soundFlags;
    mp_sound_state.entries[slotIndex].timer = 0;
    mp_sound_state.entries[slotIndex].pitch = 0;
    sound_play_vag_parts(first, second, 0, 0, channel->volume, 0, group, 0, 0, 1, mp_object_stream_callback, (u32)channel);
}
/* localdecomp:end mp_start_object_stream */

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
} MusicChannel;
typedef struct {
    u8 pad0[0x44];
    MusicChannel channel[1];
} MusicState;
extern u8 mp_stream_state[];
extern s32 mp_disc_directory[];
extern void mp_music_start_callback(void *a0, long a1);
extern void mp_music_restart_callback(s32 a0, long a1);
extern s32 sound_play_vag_parts(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, long);

/* localdecomp:start mp_start_music_pair */
/* mp_start_music_pair: Start channel zero from adjacent entries at index with mode and volume.
   Leave an active channel unchanged. */
void mp_start_music_pair(s32 index, s32 mode, s32 volume)
{
    MusicState *streams = (MusicState *)mp_stream_state;
    SoundTable *directory;
    long first, second;
    s32 offset;

    if (streams->channel[0].handle != 0)
        return;
    directory = (SoundTable *)mp_disc_directory;
    offset = directory->entries[index].offset;
    if (!offset)
        return;
    streams->channel[0].handle = 0xFFFFFFFF;
    streams->channel[0].track = index;
    streams->channel[0].state = 1;
    streams->channel[0].flags = mode;
    streams->channel[0].poll_interval = 10;
    streams->channel[0].sample_rate = 48000;
    streams->channel[0].volume = volume;
    streams->channel[0].crossfade = 0;
    first = offset + directory->base;
    second = directory->entries[index + 1].offset + directory->base;
    sound_play_vag_parts(first, second, 0, 0, (s16)volume, 0, 1, 0, 0, 1,
                  mp_music_start_callback, (u32)&streams->channel[0]);
}
/* localdecomp:end mp_start_music_pair */

/* localdecomp:start mp_restart_music_pair */
/* mp_restart_music_pair: Restart the pair at index with mode and volume using the restart
   callback. Ignore negative indices or an occupied channel. */
void mp_restart_music_pair(s32 index, s32 mode, s32 volume)
{
    MusicState *streams;
    SoundTable *directory;
    long first, second;
    s32 offset;

    if (index < 0)
        return;
    streams = (MusicState *)mp_stream_state;
    if (streams->channel[0].handle != 0)
        return;
    directory = (SoundTable *)mp_disc_directory;
    offset = directory->entries[index].offset;
    if (!offset)
        return;
    streams->channel[0].handle = 0xFFFFFFFF;
    streams->channel[0].track = index;
    streams->channel[0].state = 1;
    streams->channel[0].flags = mode;
    streams->channel[0].poll_interval = 10;
    streams->channel[0].sample_rate = 48000;
    streams->channel[0].volume = volume;
    streams->channel[0].crossfade = 0;
    first = offset + directory->base;
    second = directory->entries[index + 1].offset + directory->base;
    sound_play_vag_parts(first, second, 0, 0, (s16)volume, 0, 1, 0, 0, 0,
                  mp_music_restart_callback, (u32)&streams->channel[0]);
}
/* localdecomp:end mp_restart_music_pair */

/* localdecomp:start mp_queue_music_pair */
extern int mp_disc_directory[];
extern u8 mp_stream_state[];
extern s32 sound_play_vag_parts(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, long);
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, reservedE, crossfade, reserved12;
    int poll_interval, sample_rate;
    char tail[8];
} TrackStreamChannel;
typedef struct { u8 pad[0x44]; TrackStreamChannel channel[3]; } TrackStreamState;
extern void mp_music_queue_callback(int, long);

/* from rac2-decomp's func_002B6D80 */
/* mp_queue_music_pair: Queue the next pair at index on the current music handle, reversing
   sector order. Save mode and volume for the transition. */
void mp_queue_music_pair(int index, int mode, int volume)
{
    TrackStreamState *streams = (TrackStreamState *)mp_stream_state;
    SoundTable *directory;
    long first, second;
    int offset;

    if (streams->channel[0].state == 9) return;
    if (streams->channel[0].handle == 0 || streams->channel[0].handle == 0xffffffffU) return;
    directory = (SoundTable *)mp_disc_directory;
    offset = directory->entries[index + 1].offset;
    if (!offset) return;
    streams->channel[0].track = index;
    streams->channel[0].state = 9;
    streams->channel[0].flags = mode;
    streams->channel[0].poll_interval = 10;
    streams->channel[0].sample_rate = 48000;
    streams->channel[0].volume = volume;
    streams->channel[0].crossfade = 0;
    first = offset + directory->base;
    second = directory->entries[index].offset + directory->base;
    sound_play_vag_parts(first, second, 0, 0, (short)volume, 0, 1, streams->channel[0].handle, 0, 8,
                  mp_music_queue_callback, (unsigned int)&streams->channel[0]);
}
/* localdecomp:end mp_queue_music_pair */

/* localdecomp:start mp_start_transition_track */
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
} TransitionChannel;
typedef struct {
    u8 pad0[0xBC];
    TransitionChannel channel[1];
} TransitionState;
typedef struct {
    s32 offset;
    s32 size;
} TransitionFile;
typedef struct {
    u8 pad0[0x7A04];
    s32 base;
    TransitionFile entries[1];
} TransitionFiles;
extern TransitionState mp_stream_state_0028CD70;
extern TransitionFiles mp_disc_directory_0028CD70;
extern void mp_transition_track_callback(s32 a0, long a1);
extern s32 sound_play_vag_parts_0028CD70(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

/* mp_start_transition_track: Start track on the fourth channel using the file at index, mode
   and volume. Return 1 on submission or 0 if busy or missing. */
s32 mp_start_transition_track(s32 track, s32 index, s32 mode, s32 volume) {
    TransitionState *streams = &mp_stream_state_0028CD70;
    TransitionFiles *directory;
    long first;
    s32 offset;

    if (streams->channel[0].handle == 0) {
        directory = &mp_disc_directory_0028CD70;
        offset = directory->entries[index].offset;
        if (offset) {
            streams->channel[0].flags = mode;
            streams->channel[0].handle = 0xFFFFFFFFU;
            streams->channel[0].track = track;
            streams->channel[0].poll_interval = 10;
            streams->channel[0].sample_rate = 48000;
            streams->channel[0].state = 1;
            streams->channel[0].crossfade = 1;
            streams->channel[0].volume = volume;
            first = offset + directory->base;
            sound_play_vag_parts_0028CD70(first, 0, 0, 0, (s16)volume, 0, 1, 0, 0, 32,
                        mp_transition_track_callback, (u32)&streams->channel[0]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end mp_start_transition_track */

/* localdecomp:start mp_stop_streams */
/* A stream channel (rac2-decomp's StreamChannel, 0x28 bytes here). */
typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    s16 fade;
    s16 reservedE;
    s16 crossfade;
    s16 reserved12;
    s32 poll_interval;
    s32 sample_rate;
    u8 pad1C[0xC];
} StreamChannel;
typedef struct {
    u8 pad00[0x2C];
    s16 transitionState;
    u8 pad2E[0x3C - 0x2E];
    s16 nextTrack;
    s16 transitionIndex;
    u8 pad40[4];
    StreamChannel channel[4];
} StreamState;
extern StreamState mp_stream_state_0028CE58;
__asm__(".extern mp_stream_state_0028CE58, 16");
extern s32 mp_stopping_streams;
/* Retail sets the wait counter through $gp and counts it down through %hi/%lo. */
extern s32 mp_stream_stop_timeout;
extern s32 mp_stream_stop_timeout_0028CE58;
__asm__(".extern mp_stream_stop_timeout_0028CE58, 16");
extern void sound_before_pump_stub(void);
extern s32 sound_stop_all_streams(void);
extern s32 sound_pump(void);
extern s32 mp_sce_gs_sync_v();
extern s32 sound_check_disc_idle(s32);

/* Stops the streams: waits (at most 180 polls) for the stream service, then resets the four
   channels. */
/* mp_stop_streams: Stop playback and wait at most 180 frames for the service. Reset all four
   channels and preserve a pending music selection. */
void mp_stop_streams(void) {
    StreamState *streams;

    mp_stopping_streams = 1;
    mp_stream_stop_timeout = 0xB4;
    sound_before_pump_stub();
    sound_stop_all_streams();
    while (sound_pump() != 0) {
        mp_sce_gs_sync_v(0);
        if (mp_stream_stop_timeout_0028CE58 == 0) {
            break;
        }
        mp_stream_stop_timeout_0028CE58--;
    }
    sound_check_disc_idle(1);
    streams = &mp_stream_state_0028CE58;
    streams->channel[0].state = 0;
    streams->channel[0].flags = 0;
    streams->channel[0].handle = 0;
    if (streams->nextTrack != -1) {
        streams->channel[0].track = streams->nextTrack;
    }
    streams->channel[1].state = 0;
    streams->channel[1].flags = 0;
    streams->channel[1].handle = 0;
    streams->channel[2].state = 0;
    streams->channel[2].flags = 0;
    streams->channel[2].handle = 0;
    streams->channel[3].state = 0;
    streams->channel[3].flags = 0;
    streams->channel[3].handle = 0;
    streams->transitionState = 0;
    streams->nextTrack = -1;
    streams->transitionIndex = -1;
    mp_stopping_streams = 0;
}
/* localdecomp:end mp_stop_streams */
LINKER_REMNANT("asm/mp_core/remnants", func_0028CF28);

/* localdecomp:start mp_begin_stream_fades */
#include "vu0.h"
typedef struct {
    u8 pad0[0x24];
    s32 pendingVoice;
    s32 voiceObject;
    u8 pad1[0x24];
    u16 musicFade;
    u8 pad2[0x78 - 0x52];
    u16 secondFade;
    u8 pad3[0xc8 - 0x7a];
    u16 transitionFade;
} FadeState;
// Apply a single-zero address suffix identity here
extern FadeState mp_stream_state_0028CF30;

/* mp_begin_stream_fades: Set the fade fields of the two main channels and the transition track
   to four. */
void mp_begin_stream_fades(void) {
    // Route assignments to point directly to the single-zero alias target
    mp_stream_state_0028CF30.musicFade = 4;
    mp_stream_state_0028CF30.transitionFade = 4;
    mp_stream_state_0028CF30.secondFade = 4;
}
/* localdecomp:end mp_begin_stream_fades */

/* localdecomp:start mp_poll_stream_channel */
typedef struct { u32 handle; s16 track; s16 volume; s16 flags; s16 state; s16 fade; u8 pauseTimer[2]; } StreamPollChannel;
extern void sound_stop_handle(s32);
extern void sound_pause_vag(s32);
extern void sound_resume_vag(s32);
extern void sound_query_stream_time(s32, void *, unsigned long);
extern void sound_query_stream_remaining(s32, void *, unsigned long);
extern void sound_query_playing(s32, void *, unsigned long);
extern void sound_query_stream_buffered(s32, void *, unsigned long);
extern s32 func_002800B8(void *);
extern void mp_stream_interval_callback(s32, long);
extern void mp_stream_remaining_callback(s32, long);
extern void mp_stream_handle_callback(s32, long);
extern void mp_stream_ready_callback(s32, long);
/* mp_poll_stream_channel: Handle stop, pause and resume requests for channel. Poll a live
   handle for playback status and clear the track when idle. */
void mp_poll_stream_channel(StreamPollChannel *channel) {
    s32 handle;
    if (channel->state != 9 && channel->handle != 0 && channel->handle != 0xFFFFFFFF) {
        if (channel->state == 5) {
            if (channel->handle == 0) {
                channel->state = 0;
            } else {
                sound_stop_handle(channel->handle);
                channel->state = 6;
            }
        } else if (channel->state == 6) {
            if (channel->handle == 0) channel->state = 0;
        }
        if (channel->handle != 0) {
            /* Bit 15 requests pause in the fade field and records it in the state. */
            if (channel->fade & 0x8000) {
                if (!(channel->state & 0x8000)) {
                    sound_pause_vag(channel->handle);
                    channel->state |= 0x8000;
                }
                if (func_002800B8(channel->pauseTimer) == 2) channel->fade = 4;
            } else if (channel->state & 0x8000) {
                sound_resume_vag(channel->handle);
                channel->state ^= 0x8000;
            }
            if (!(channel->state & 0x8000)) {
                if (channel->state == 1 || channel->state == 8 || channel->state == 9) {
                } else if (channel->state != 2 && channel->state != 3) {
                    handle = channel->handle;
                    channel->handle = 0xFFFFFFFF;
                    sound_query_stream_time(handle, mp_stream_interval_callback, (u32)channel);
                    sound_query_stream_remaining(handle, mp_stream_remaining_callback, (u32)channel);
                    sound_query_playing(handle, mp_stream_handle_callback, (u32)channel);
                } else if (channel->handle != 0xFFFFFFFF && channel->state == 2) {
                    sound_query_stream_buffered(channel->handle, mp_stream_ready_callback, (u32)channel);
                }
            }
        }
    } else if (channel->state == 7 || channel->handle == 0) {
        channel->state = 0;
    }
    if (channel->state == 0) channel->track = -1;
}
/* localdecomp:end mp_poll_stream_channel */

/* localdecomp:start mp_update_streams */
typedef struct { u32 handle; s16 track; s16 volume; s16 flags; s16 state; s16 fade; u8 pauseTimer[2]; } StreamHeader;
typedef struct {
    u32 handle; s16 track; s16 volume; s16 flags; s16 state; s16 fade; s16 pauseTimer; s16 crossfade; s16 reserved12;
    s32 pollInterval; s32 remaining; s32 object; s32 slot; s32 timeout;
} StreamPlaybackChannel;
typedef struct {
    u8 p0[4]; s16 readState; u8 cancelRead; u8 suspended; s32 sector; u8 pC[4]; s32 sectors; s32 destination;
    void (*readCallback)(s32, s32); s32 callbackArg; u8 p20[4]; s32 pendingVoice; s32 voiceObject; s16 transitionState; u8 p2E[2];
    s32 transitionLength; s32 fadeLength; s32 transitionDelay; s16 nextTrack; s16 transitionIndex; u8 p40[4];
    StreamPlaybackChannel channels[4];
} StreamService;
extern StreamService mp_stream_state_0028D160;
__asm__(".extern career_stat_storage_0028D160, 4");
__asm__(".extern career_second_stat_slot, 16");
__asm__(".extern mp_previous_stream_slot, 16");
__asm__(".extern career_stat_storage, 16");
extern u8 career_second_stat_slot;
extern u8 career_stat_storage;
extern u8 mp_previous_stream_slot;
extern u8 career_stat_storage_0028D160;
typedef union { u32 words[2]; u8 bytes[8]; } PackedWord;
extern s32 mp_first_music_pair;
extern s32 mp_music_pair_count;
extern f32 mp_primary_stream_gain;
extern f32 mp_secondary_stream_gain;
extern u32 mp_frame_number;
__asm__(".extern mp_frame_number, 16");
extern void mp_restart_music_pair(s32, s32, s32);
extern s32 mp_random_integer(s32, s32);
extern void mp_queue_music_pair(s32, s32, s32);
extern s32 func_00280088(void *);
extern s32 mp_start_transition_track(s32, s32, s32, s32);
extern void mp_start_object_stream(s32, s32, u8 *, ObjectChannel *, s32);
extern void mp_start_music_pair(s32, s32, s32);
extern void mp_stream_handle_callback(s32, long);
extern void sound_set_parameters_async(s32, s32, s32, s32, s32, s32, void *, long);
extern void sound_set_parameters(s32, s32, s32, s32, s32, s32);
extern void sound_resume_vag(s32);
extern s32 sound_disc_sync(s32);
extern s32 mp_start_disc_read(s32, s32, s32);
extern int mp_set_sound_volume(unsigned int, int);
extern void mp_poll_stream_channel(StreamPollChannel *);
/* the hash helpers in the form of func_L39_006D9328's hide_006D9328: reveal reads a hidden word, hide stores one */
/* reveal_0028D160: Read the stored word for slot using the supplied byte step. Return zero for
   an unused slot. */
static __inline__ u32 reveal_0028D160(u8 *slot, s32 step) {
    PackedWord packed;
    u8 *address = slot;
    u32 combined, high;
    s32 start;
    s32 base;
    s32 index;
    u8 *bytes;

    if (*slot == 0) {
        return 0;
    }
    start = ((u32)address - *address) & 7;
    base = *address + 1;
    bytes = packed.bytes;
    for (index = 0; index < step * 8; index += step) {
        s32 offset = ((start + index) & 7) * 4;

        *bytes++ = (&career_stat_storage)[base + offset];
    }
    packed.words[0] ^= (u32)address;
    combined = packed.words[1] ^ packed.words[0];
    high = combined >> 16;
    packed.words[1] = ~(high | (combined ^ high));
    return packed.words[1];
}

/* hide_0028D160: Store value for slot using the supplied byte step. Rotate the slot index on
   subsequent writes. */
static __inline__ void hide_0028D160(u8 *slot, u32 value, s32 step) {
    PackedWord packed;
    u8 *address = slot;
    u32 key;
    s32 start;
    s32 base;
    s32 index;
    u8 *bytes;

    if (*slot == 0) {
        *slot = career_stat_storage_0028D160 = career_stat_storage + 1;
    } else {
        s32 previous = *slot;
        *slot = mp_previous_stream_slot;
        mp_previous_stream_slot = previous;
    }
    value = ~value;
    key = ((u32 *)&career_stat_storage)[((u32)slot * mp_frame_number) % 8];
    start = ((u32)address - *address) & 7;
    packed.words[0] = (u32)address ^ key;
    packed.words[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    base = *address + 1;
    bytes = packed.bytes;
    for (index = 0; index < step * 8; index += step) {
        s32 offset = ((start + index) & 7) * 4;

        (&career_stat_storage)[base + offset] = *bytes++;
    }
}

/* mp_update_streams: Service all four playback channels and any pending disc read. Start queued
   voices, crossfade music and retry or complete reads. */
void mp_update_streams(void) {
    s16 readState;
    if (mp_stream_state_0028D160.suspended == 0) {
        if (!(mp_stream_state_0028D160.channels[0].fade & 0x8000) && !(mp_stream_state_0028D160.channels[0].state & 0x8000)) {
            if (mp_stream_state_0028D160.channels[0].handle == 0 && (mp_stream_state_0028D160.channels[0].flags & 1) && mp_stream_state_0028D160.nextTrack == -1) {
                mp_restart_music_pair(mp_stream_state_0028D160.channels[0].track, mp_stream_state_0028D160.channels[0].flags, mp_stream_state_0028D160.channels[0].volume);
            } else if ((mp_stream_state_0028D160.channels[0].handle != 0 && mp_stream_state_0028D160.channels[0].handle != -1 && mp_stream_state_0028D160.channels[0].state == 8)
                       || ((mp_stream_state_0028D160.channels[0].flags & 1) && mp_stream_state_0028D160.channels[0].remaining < 3000 && mp_stream_state_0028D160.channels[0].pollInterval < 2)) {
                s32 trackDelta = mp_random_integer(1, mp_music_pair_count - 2);
                mp_queue_music_pair((mp_stream_state_0028D160.channels[0].track - mp_first_music_pair * 2 + trackDelta * 2) % (mp_music_pair_count * 2) + mp_first_music_pair * 2,
                                  mp_stream_state_0028D160.channels[0].flags, mp_stream_state_0028D160.channels[0].volume);
            }
        }
        if (func_00280088(&mp_stream_state_0028D160.transitionDelay)) {
            if (mp_stream_state_0028D160.nextTrack != -1 && mp_stream_state_0028D160.transitionState == 0) {
                if (mp_stream_state_0028D160.channels[0].track != mp_stream_state_0028D160.nextTrack) {
                  if (mp_stream_state_0028D160.transitionIndex == -1) {
                    if (mp_stream_state_0028D160.channels[0].state & 0x8000) {
                        mp_stream_state_0028D160.transitionState = 3;
                        mp_stream_state_0028D160.channels[0].state = 5;
                    } else {
                        mp_stream_state_0028D160.fadeLength = 12;
                        mp_stream_state_0028D160.channels[3].remaining = 12;
                        mp_stream_state_0028D160.transitionState = 6;
                    }
                    mp_stream_state_0028D160.transitionDelay = 0xFA;
                } else if (mp_start_transition_track(mp_stream_state_0028D160.nextTrack, mp_stream_state_0028D160.transitionIndex, mp_stream_state_0028D160.channels[0].flags, mp_stream_state_0028D160.channels[0].volume)) {
                    mp_stream_state_0028D160.transitionDelay = 0x15E;
                  }
                } else {
                    mp_stream_state_0028D160.nextTrack = -1;
                }
            }
        }
        if (mp_stream_state_0028D160.pendingVoice >= 0) {
            if (mp_stream_state_0028D160.channels[2].handle == 0) {
                mp_start_object_stream(mp_stream_state_0028D160.pendingVoice, 0, mp_stream_state_0028D160.voiceObject, &mp_stream_state_0028D160.channels[2], 0x400);
                mp_stream_state_0028D160.voiceObject = 0;
                mp_stream_state_0028D160.pendingVoice = -1;
            } else if (mp_stream_state_0028D160.channels[2].state != 6 && mp_stream_state_0028D160.channels[2].state != 7) {
                mp_stream_state_0028D160.channels[2].state = 5;
            }
        }
        if (mp_stream_state_0028D160.channels[0].state != 9 && mp_stream_state_0028D160.channels[0].handle != -1 && !(mp_stream_state_0028D160.channels[0].fade & 0x8000)
            && !(mp_stream_state_0028D160.channels[0].state & 0x8000)
            && (mp_stream_state_0028D160.transitionIndex == -1 || (!(mp_stream_state_0028D160.channels[3].fade & 0x8000) && !(mp_stream_state_0028D160.channels[3].state & 0x8000)))) {
            switch (mp_stream_state_0028D160.transitionState) {
            /* Fade out without an intermediate track. State 3 starts the replacement. */
            case 6: {
                s32 oldHandle = mp_stream_state_0028D160.channels[0].handle;
                mp_stream_state_0028D160.channels[0].handle = -1;
                sound_set_parameters_async(oldHandle, 5, mp_stream_state_0028D160.channels[0].volume * mp_stream_state_0028D160.channels[3].remaining / mp_stream_state_0028D160.fadeLength, 0, 0, 0,
                            mp_stream_handle_callback, (long)&mp_stream_state_0028D160.channels[0]);
                if (func_00280088(&mp_stream_state_0028D160.channels[3].remaining)) {
                    mp_stream_state_0028D160.transitionState = 3;
                    mp_stream_state_0028D160.channels[0].state = 5;
                }
                break;
            }
            case 2: {
                s32 fadeVolume = mp_stream_state_0028D160.channels[0].volume * (mp_stream_state_0028D160.fadeLength - (mp_stream_state_0028D160.transitionLength - mp_stream_state_0028D160.channels[3].remaining)) / mp_stream_state_0028D160.fadeLength;
                if (!(fadeVolume > 0 && ((mp_stream_state_0028D160.channels[3].state == 4 && mp_stream_state_0028D160.channels[3].crossfade != 0) || mp_stream_state_0028D160.channels[3].handle != 0)
                    && mp_stream_state_0028D160.channels[0].handle != 0)) {
                    mp_stream_state_0028D160.transitionState = 3;
                    mp_stream_state_0028D160.channels[0].state = 5;
                } else if (mp_stream_state_0028D160.channels[0].state != 9) {
                    s32 oldHandle = mp_stream_state_0028D160.channels[0].handle;
                    mp_stream_state_0028D160.channels[0].handle = -1;
                    sound_set_parameters_async(oldHandle, 5, fadeVolume, 0, 0, 0, mp_stream_handle_callback, (long)&mp_stream_state_0028D160.channels[0]);
                }
                break;
            }
            case 3:
                if (mp_stream_state_0028D160.channels[0].state == 0) {
                    if (mp_stream_state_0028D160.channels[3].crossfade != 0 || mp_stream_state_0028D160.channels[3].handle == 0) {
                        mp_start_music_pair(mp_stream_state_0028D160.nextTrack, mp_stream_state_0028D160.channels[0].flags, mp_stream_state_0028D160.channels[0].volume);
                        mp_stream_state_0028D160.nextTrack = -1;
                        mp_stream_state_0028D160.transitionState = 4;
                    }
                }
                break;
            case 4:
                if (mp_stream_state_0028D160.channels[0].state == 3) {
                    if (mp_stream_state_0028D160.channels[3].remaining < mp_stream_state_0028D160.fadeLength || mp_stream_state_0028D160.channels[3].state != 4
                        || (mp_stream_state_0028D160.channels[3].crossfade == 0 && mp_stream_state_0028D160.channels[3].handle == 0)) {
                        sound_resume_vag(mp_stream_state_0028D160.channels[0].handle);
                        mp_stream_state_0028D160.channels[0].state = 8;
                        mp_stream_state_0028D160.transitionState = 5;
                    }
                }
                break;
            case 5:
                if (mp_stream_state_0028D160.channels[3].state != 4 || mp_stream_state_0028D160.channels[3].crossfade == 0) mp_stream_state_0028D160.transitionState = 0;
                break;
            }
        }
        {
            hide_0028D160(&career_second_stat_slot, reveal_0028D160(&career_second_stat_slot, 5), 5);
        }
        {
            s32 volume;
            StreamPlaybackChannel *channel;
            channel = &mp_stream_state_0028D160.channels[0];
            volume = (s32)(mp_primary_stream_gain * 1024.0f);
            if (channel->state == 4 && channel->handle != -1)
                sound_set_parameters(channel->handle, 1, volume, 0, 0, 0);
            channel = &mp_stream_state_0028D160.channels[1];
            volume = (s32)(mp_secondary_stream_gain * 1024.0f);
            if (channel->state == 4 && channel->handle != -1 && channel->slot != -1)
                mp_set_sound_volume(channel->slot, volume);
        }
        mp_poll_stream_channel((StreamHeader *)&mp_stream_state_0028D160.channels[0]);
        mp_poll_stream_channel((StreamHeader *)&mp_stream_state_0028D160.channels[3]);
        mp_poll_stream_channel((StreamHeader *)&mp_stream_state_0028D160.channels[1]);
        mp_poll_stream_channel((StreamHeader *)&mp_stream_state_0028D160.channels[2]);
        if (mp_stream_state_0028D160.channels[2].state == 2 && mp_stream_state_0028D160.channels[2].timeout < 0) {
            if ((u16)(mp_stream_state_0028D160.channels[1].state - 6) >= 2) mp_stream_state_0028D160.channels[1].state = 5;
            if ((u16)(mp_stream_state_0028D160.channels[2].state - 6) >= 2) mp_stream_state_0028D160.channels[2].state = 5;
        } else {
            mp_stream_state_0028D160.channels[2].timeout--;
        }
        if (mp_stream_state_0028D160.cancelRead) {
            if (sound_disc_sync(1)) return;
            mp_stream_state_0028D160.readState = 0;
            mp_stream_state_0028D160.cancelRead = 0;
            if (mp_stream_state_0028D160.readCallback == 0) return;
            {
                void (*onReadComplete)(s32, s32) = mp_stream_state_0028D160.readCallback;
                s32 callbackArg = mp_stream_state_0028D160.callbackArg;
                mp_stream_state_0028D160.readCallback = 0;
                mp_stream_state_0028D160.callbackArg = 0;
                onReadComplete(callbackArg, 0);
            }
        } else {
            readState = mp_stream_state_0028D160.readState;
            /* Retry the saved sector range when the completion handler requests it. */
            if (readState == 2) {
                mp_stream_state_0028D160.readState = 0;
                mp_start_disc_read(mp_stream_state_0028D160.destination, mp_stream_state_0028D160.sector, mp_stream_state_0028D160.sectors);
                if (mp_stream_state_0028D160.readState == 0) mp_stream_state_0028D160.readState = readState;
            }
        }
    }
}
/* localdecomp:end mp_update_streams */
