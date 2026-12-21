#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_object_stream_callback(void *, long);
extern void mp_music_start_callback(void *a0, long a1);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_object_stream_callback */
typedef struct ObjectStream {
    void *handle;
    u8 pad4[0xA - 4];
    s16 state;
    u8 pad0C[0x20 - 0xC];
    s32 slot;
} ObjectStream;
typedef struct VoiceState {
    u8 pad0[0x94];
    u8 channel[4];
    s16 track;
    s16 volume;
    s16 flags;
    u8 pad9E[0xB0 - 0x9E];
    s32 object;
} VoiceState;
typedef struct VoiceSlot {
    u8 pad0[0xC0];
    void *handle;
} VoiceSlot;
extern u8 mp_sound_state[];
extern u8 mp_stream_state[];
extern void mp_start_object_stream(s32 a0, s32 a1, s32 a2, void *a3, s32 a4);

/* mp_object_stream_callback: Install handle in the channel at context and its sound slot. Retry
   the object stream if no handle arrived. */
void mp_object_stream_callback(void *handle, long context)
{
    ObjectStream *channel = (ObjectStream *)(u32)context;
    VoiceState *service;
    s32 slotIndex;

    if (channel == 0)
        return;
    channel->handle = handle;
    slotIndex = channel->slot;
    if (slotIndex >= 0) {
        VoiceSlot *slot = (VoiceSlot *)(mp_sound_state + (slotIndex << 7));
        slot->handle = handle;
    }
    if (handle != 0) {
        if (channel->state == 1)
            channel->state = 2;
    } else {
        service = (VoiceState *)mp_stream_state;
        mp_start_object_stream(service->track, service->flags, service->object, service->channel, service->volume);
    }
}
/* localdecomp:end mp_object_stream_callback */

/* localdecomp:start mp_music_start_callback */
typedef struct MusicChannel {
    void *handle;
    u8 pad4[0xA - 4];
    s16 state;
} MusicChannel;
typedef struct MusicState {
    u8 pad0[0x48];
    s16 track;
    s16 volume;
    s16 flags;
} MusicState;
extern s32 mp_stopping_streams;
extern u8 mp_stream_state[];
extern void mp_start_music_pair(s32 a0, s32 a1, s32 a2);

/* mp_music_start_callback: Install the music handle in the channel at context. Retry a failed
   start unless stream shutdown is underway. */
void mp_music_start_callback(void *handle, long context)
{
    MusicChannel *channel = (MusicChannel *)(u32)context;
    MusicState *music;

    if (channel == 0)
        return;
    channel->handle = handle;
    if (handle != 0) {
        if (channel->state == 1)
            channel->state = 2;
    } else {
        if (mp_stopping_streams == 0) {
            music = (MusicState *)mp_stream_state;
            mp_start_music_pair(music->track, music->flags, music->volume);
        } else {
            channel->state = 0;
        }
    }
}
/* localdecomp:end mp_music_start_callback */
