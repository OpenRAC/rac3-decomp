#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_pump */
extern s32 *sound_command_buffers[2];
extern u8 *sound_reply_buffers[2];
extern s32 sound_loader_busy;
extern s32 sound_loader_callback;
extern s32 sound_loader_result;
typedef struct { void (*callback)(s32, long); s32 pad; long context; } SoundCompletion;
extern s32 *sound_pending_reply;
extern s32 sound_disc_callback;
extern s32 sound_disc_pending;
extern s32 sound_disc_complete;
extern s32 sound_single_pending;
extern struct SoundCallbackArrays *sound_callback_arrays_00193590[2];
extern s32 sound_write_buffer;
extern s32 sound_batch_hold;
extern void (*sound_single_callback)(s32, long);
extern long sound_single_context;
extern s32 sound_reply_ready(void);
extern void func_001264E0(s32);
extern void sound_submit_batch(void);
extern s32 sound_disc_sync(s32);
__asm__(".extern sound_pending_reply, 4");
__asm__(".extern sound_disc_callback, 4");
__asm__(".extern sound_disc_pending, 4");
__asm__(".extern sound_disc_complete, 4");
__asm__(".extern sound_single_pending, 4");
__asm__(".extern sound_command_buffers, 8");
__asm__(".extern sound_callback_arrays_00193590, 8");
__asm__(".extern sound_reply_buffers, 8");
__asm__(".extern sound_write_buffer, 4");
__asm__(".extern sound_batch_hold, 4");
__asm__(".extern sound_loader_busy, 4");
__asm__(".extern sound_loader_callback, 4");
__asm__(".extern sound_single_callback, 4");
__asm__(".extern sound_single_context, 8");
extern s32 sound_single_reply[2];
extern SoundCompletion sound_loader_callback_00193590 __attribute__((section(".sdata")));

/*
 * Dispatch completed sound replies, flush queued commands when allowed and poll a pending disc
 * request. Return whether either RPC channel is still busy.
 */
s32 sound_pump(void) {
    if (sound_pending_reply != 0 && sound_reply_ready() != 0) {
        if (sound_single_pending != 0) {
            if (sound_single_callback != 0) {
                sound_single_callback(sound_single_reply[1], sound_single_context);
            }
            sound_single_callback = 0;
            sound_single_pending = 0;
        } else {
            /* The completed batch is in the buffer opposite the writer. */
            s32 completedBuffer = sound_write_buffer != 1;
            s32 commandIndex;
            for (commandIndex = 0; commandIndex < *sound_command_buffers[completedBuffer]; commandIndex++) {
                SoundCompletion *completion = (SoundCompletion *)((commandIndex << 4) + (s32)sound_callback_arrays_00193590[completedBuffer]);
                if (completion->callback != 0) completion->callback(((s32 *)sound_reply_buffers[completedBuffer])[commandIndex + 1], completion->context);
            }
        }
    }
    if (sound_loader_busy != 0) {
        func_001264E0(0);
        if (sound_loader_result != 0xFFFFFFFF) {
            void (*callback)(s32, long) = (void (*)(s32, long))sound_loader_callback;
            if (callback != 0) {
                long context = sound_loader_callback_00193590.context;
                sound_loader_callback = 0;
                sound_loader_callback_00193590.context = 0;
                callback(sound_loader_result, context);
            }
            sound_loader_result = 0;
            sound_loader_busy = 0;
        }
    }
    if (sound_pending_reply == 0) {
        if (*sound_command_buffers[sound_write_buffer] != 0 && sound_batch_hold == 0) sound_submit_batch();
    }
    if (sound_disc_pending != 0) {
        sound_disc_sync(1);
        if (sound_disc_complete != 0) {
            sound_disc_pending = 0;
            sound_disc_complete = 0;
            if (sound_disc_callback != 0) ((void (*)(s32))sound_disc_callback)(1);
        }
    }
    return sound_pending_reply != 0 || sound_loader_busy != 0;
}
/* localdecomp:end sound_pump */

LINKER_REMNANT("asm/mp_core/remnants", func_00193778);
