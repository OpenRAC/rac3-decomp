#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_stream_ready_callback(s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_disc_read_callback */
#include "vu0.h"
s32 func_001264E0(s32);                       /* extern */
s32 sound_disc_error();                                  /* extern */
typedef struct { s32 header; s16 readState; u8 cancelRead; u8 suspended; u8 pad[0x10]; void *readCallback; s32 callbackArg; } ReadCompletion;
extern ReadCompletion mp_stream_state_0028DB90[];

/* mp_disc_read_callback: Handle event 1 from the disc service. Mark a failed read for retry or
   notify the stored callback with its argument and success flag. */
void mp_disc_read_callback(s32 event) {
    s32 (*onReadComplete)(s32, s32);
    s32 callbackArg;
    s32 success;

    if (event == 1) {
        if (mp_stream_state_0028DB90->readState == 0) {
            mp_stream_state_0028DB90->readCallback = 0;
            mp_stream_state_0028DB90->callbackArg = 0;
            return;
        }
        if (sound_disc_error() != 0) {
            mp_stream_state_0028DB90->readState = 2;
            return;
        }
        func_001264E0(0);
        onReadComplete = (s32 (*)(s32, s32))mp_stream_state_0028DB90->readCallback;
        mp_stream_state_0028DB90->readState = 0;
        success = mp_stream_state_0028DB90->cancelRead == 0;
        mp_stream_state_0028DB90->cancelRead = 0U;
        if (onReadComplete != 0) {
            callbackArg = mp_stream_state_0028DB90->callbackArg;
            mp_stream_state_0028DB90->readCallback = 0;
            mp_stream_state_0028DB90->callbackArg = 0;
            onReadComplete(callbackArg, success);
        }
    }
}
/* localdecomp:end mp_disc_read_callback */

/* localdecomp:start mp_stream_ready_callback */
/* mp_stream_ready_callback: Advance the channel at context from state 2 to 3 when ready is
   nonzero. */
void mp_stream_ready_callback(s32 ready, long context) {
    s16 *channel = (s16 *)(u32)context;
    if (channel != 0 && ready != 0 && channel[5] == 2) {
        channel[5] = 3;
    }
}
/* localdecomp:end mp_stream_ready_callback */
