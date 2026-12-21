#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_music_restart_callback(s32 a0, long a1);
extern void mp_music_queue_callback(int, long);
extern void mp_transition_track_callback(s32 a0, long a1);
extern void mp_stream_interval_callback(s32, long);
extern void mp_stream_remaining_callback(s32, long);
extern void mp_stream_handle_callback(s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_transition_track_callback */
#include "vu0.h"
extern s16 mp_music_transition_state[];
/* mp_transition_track_callback: Store handle in the channel at context. Start the crossfade on
   successful playback or return the channel to idle on failure. */
void mp_transition_track_callback(s32 handle, long context) {
    u8 *channel = (u8 *)(s32)context;
    if (channel != 0) {
        *(s32 *)channel = handle;
        if (handle != 0) {
            if (*(s16 *)(channel + 0xA) == 1) {
                *(s16 *)(channel + 0xA) = 4;
                if (*(s16 *)(channel + 0x10) != 0) {
                    mp_music_transition_state[0] = 1;
                }
            }
        } else {
            *(s16 *)(channel + 0xA) = 0;
        }
    }
}
/* localdecomp:end mp_transition_track_callback */

/* localdecomp:start mp_music_queue_callback */
typedef struct { s32 handle; s16 pad4; s16 pad6; s16 pad8; s16 state; s16 padC; s16 padE; s16 crossfade; } QueuedMusic;
extern s16 mp_music_transition_state[];
/* mp_music_queue_callback: Apply the queue result to the channel at context. Resume playback
   from state 9 and signal a pending crossfade on success. */
void mp_music_queue_callback(s32 result, long context) {
    QueuedMusic *channel = (QueuedMusic *)(s32)context;
    if (channel) {
        if (result < 0) channel->handle = result;
        if (result != 0) {
            if (channel->state == 9) {
                channel->state = 4;
                if (channel->crossfade) mp_music_transition_state[0] = 1;
            }
        } else {
            channel->state = 0;
        }
    }
}
/* localdecomp:end mp_music_queue_callback */

/* localdecomp:start mp_music_restart_callback */
/* mp_music_restart_callback: Store handle at the channel context. Move a pending restart to
   state 8 or return to idle if the handle is zero. */
void mp_music_restart_callback(s32 handle, long context) {
    u8 *channel = (u8 *)(s32)context;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 8;
    } else {
        *(s16 *)(channel + 0xA) = 0;
    }
}
/* localdecomp:end mp_music_restart_callback */

/* localdecomp:start mp_stream_handle_callback */
/* mp_stream_handle_callback: Replace the pending handle at the channel context. A zero result
   marks playback finished in state 7. */
void mp_stream_handle_callback(s32 handle, long context) {
    u8 *channel = (u8 *)(s32)context;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) *(s16 *)(channel + 0xA) = 7;
    }
}
/* localdecomp:end mp_stream_handle_callback */

/* localdecomp:start mp_stream_interval_callback */
/* mp_stream_interval_callback: Record the returned polling interval in the channel at context. */
void mp_stream_interval_callback(s32 interval, long context) {

    s32 *channel = (s32 *)(u32)context;
    if (channel != 0) {
        channel[5] = interval;
    }
}
/* localdecomp:end mp_stream_interval_callback */

/* localdecomp:start mp_stream_remaining_callback */
typedef struct { u8 pad[0x10]; s16 crossfade; u8 pad2[6]; s32 remaining; } StreamTiming;
typedef struct { u8 pad[0x2C]; s16 state; s16 pad2; s32 length; s32 fadeLength; } FadeTiming;
extern FadeTiming mp_stream_state_0028DE80[];
/* mp_stream_remaining_callback: Store the remaining playback time in the channel at context.
   Use a quarter of the first nonzero sample as the crossfade length. */
void mp_stream_remaining_callback(s32 remaining, long context) {
    StreamTiming *channel = (StreamTiming *)(s32)context;
    if (channel) {
        channel->remaining = remaining;
        if (channel->crossfade) {
            FadeTiming *transition = mp_stream_state_0028DE80;
            if (transition->state == 1 && remaining != 0) {
                transition->state = 2;
                transition->length = channel->remaining;
                transition->fadeLength = channel->remaining / 4;
            }
        }
    }
}
/* localdecomp:end mp_stream_remaining_callback */
