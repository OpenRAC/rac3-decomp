#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
/*
 * Store handle in the channel at context. Start the crossfade on successful playback or return the
 * channel to idle on failure.
 */
void mp_transition_track_callback(s32 handle, long context) {
    struct MpTransitionTrackChannel *channel = (struct MpTransitionTrackChannel *)(s32)context;
    if (channel != 0) {
        channel->handle = handle;
        if (handle != 0) {
            if (channel->unk_0A == 1) {
                channel->unk_0A = 4;
                if (channel->unk_10 != 0) {
                    mp_music_transition_state[0] = 1;
                }
            }
        } else {
            channel->unk_0A = 0;
        }
    }
}
/* localdecomp:end mp_transition_track_callback */

/* localdecomp:start mp_music_queue_callback */
typedef struct {
    /* 0x00 */ s32 handle;
    /* 0x04 */ s16 pad4;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ s16 pad8;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 padC;
    /* 0x0E */ s16 padE;
    /* 0x10 */ s16 crossfade;
} QueuedMusic;
/*
 * Apply the queue result to the channel at context. Resume playback from state 9 and signal a
 * pending crossfade on success.
 */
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
/*
 * Store handle at the channel context. Move a pending restart to state 8 or return to idle if the
 * handle is zero.
 */
void mp_music_restart_callback(s32 handle, long context) {
    struct MpTransitionTrackChannel *channel = (struct MpTransitionTrackChannel *)(s32)context;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 8;
    } else {
        channel->unk_0A = 0;
    }
}
/* localdecomp:end mp_music_restart_callback */

/* localdecomp:start mp_stream_handle_callback */
/*
 * Replace the pending handle at the channel context. A zero result marks playback finished in
 * state 7.
 */
void mp_stream_handle_callback(s32 handle, long context) {
    struct MpTransitionTrackChannel *channel = (struct MpTransitionTrackChannel *)(s32)context;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) channel->unk_0A = 7;
    }
}
/* localdecomp:end mp_stream_handle_callback */

/* localdecomp:start mp_stream_interval_callback */
/* Record the returned polling interval in the channel at context. */
void mp_stream_interval_callback(s32 interval, long context) {

    s32 *channel = (s32 *)(u32)context;
    if (channel != 0) {
        channel[5] = interval;
    }
}
/* localdecomp:end mp_stream_interval_callback */

/* localdecomp:start mp_stream_remaining_callback */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s16 crossfade;
    /* 0x12 */ u8 pad2[6];
    /* 0x18 */ s32 remaining;
} StreamTiming;
typedef struct {
    /* 0x00 */ u8 pad[0x2C];
    /* 0x2C */ s16 state;
    /* 0x2E */ s16 pad2;
    /* 0x30 */ s32 length;
    /* 0x34 */ s32 fadeLength;
} FadeTiming;
extern FadeTiming mp_stream_state_0028DE80[];
/*
 * Store the remaining playback time in the channel at context. Use a quarter of the first nonzero
 * sample as the crossfade length.
 */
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
