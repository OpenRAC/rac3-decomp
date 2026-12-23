#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sound/snd_pump.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 13AFF8.c's earlier functions */
extern s32 *snd_command_buffers[2];
extern u8 *snd_batch_reply_buffers[2];
extern s32 snd_load_pending;
extern s32 snd_load_callback;
extern long snd_load_callback_arg;
extern s32 snd_load_reply;

typedef struct { void (*fn)(s32, long); s32 pad; long arg; } SndCommandCallback;
extern s32 *snd_reply_buffer;
extern s32 snd_disc_callback;
extern s32 snd_disc_pending;
extern s32 snd_disc_complete;
extern s32 snd_single_command_pending;
extern s32 *snd_command_buffers[2];
extern SndCommandCallback *snd_command_callbacks[2];
extern u8 *snd_batch_reply_buffers[2];
extern s32 snd_current_command_buffer;
extern s32 snd_flush_hold;
extern s32 snd_load_pending;
extern s32 snd_load_callback;
extern long snd_load_callback_arg;
extern s32 snd_load_reply;
extern void (*snd_single_command_callback)(s32, long);
extern long snd_single_command_callback_arg;
extern s32 snd_ServiceRpcCompletion(void);
extern void flush_cache_syscall(s32);
extern void snd_FlushCommandRing(void);
extern s32 snd_CheckLoadInProgress(s32);
/* localdecomp:start func_0013B620 */
__asm__(".extern D_001D4DA0, 4");
__asm__(".extern D_001D4DB0, 4");
__asm__(".extern D_001D4DB4, 4");
__asm__(".extern D_001D4DB8, 4");
__asm__(".extern D_001D4DBC, 4");
__asm__(".extern D_001D4DC0, 8");
__asm__(".extern D_001D4DD0_0013B620, 8");
__asm__(".extern D_001D4DD8, 8");
__asm__(".extern D_001D4DE0, 4");
__asm__(".extern D_001D4DE4, 4");
__asm__(".extern D_001D4DE8, 4");
__asm__(".extern D_001D4DF0, 4");
__asm__(".extern D_001D4E04, 4");
__asm__(".extern D_001D4E08, 8");
extern s32 snd_command_reply[2];
extern SndCommandCallback snd_load_callback_0013B620 __attribute__((section(".sdata")));

/* Services the sound server link: when a reply has arrived it runs the callbacks of the commands
   that were sent, then finishes a pending bank load, sends the next queued commands and reports
   a completed disc read. Returns nonzero while a reply or a load is still outstanding. */
s32 snd_Pump(void) {
    if (snd_reply_buffer != 0 && snd_ServiceRpcCompletion() != 0) {
        if (snd_single_command_pending != 0) {
            if (snd_single_command_callback != 0) {
                snd_single_command_callback(snd_command_reply[1], snd_single_command_callback_arg);
            }
            snd_single_command_callback = 0;
            snd_single_command_pending = 0;
        } else {
            s32 i = snd_current_command_buffer != 1;
            s32 j;
            for (j = 0; j < *snd_command_buffers[i]; j++) {
                SndCommandCallback *entry = (SndCommandCallback *)((j << 4) + (s32)snd_command_callbacks[i]);
                if (entry->fn != 0) entry->fn(((s32 *)snd_batch_reply_buffers[i])[j + 1], entry->arg);
            }
        }
    }
    if (snd_load_pending != 0) {
        flush_cache_syscall(0);
        if ((u32)snd_load_reply != 0xFFFFFFFF) {
            void (*fn)(s32, long) = (void (*)(s32, long))snd_load_callback;
            if (fn != 0) {
                long a = snd_load_callback_0013B620.arg;
                snd_load_callback = 0;
                snd_load_callback_0013B620.arg = 0;
                fn(snd_load_reply, a);
            }
            snd_load_reply = 0;
            snd_load_pending = 0;
        }
    }
    if (snd_reply_buffer == 0) {
        if (*snd_command_buffers[snd_current_command_buffer] != 0 && snd_flush_hold == 0) snd_FlushCommandRing();
    }
    if (snd_disc_pending != 0) {
        snd_CheckLoadInProgress(1);
        if (snd_disc_complete != 0) {
            snd_disc_pending = 0;
            snd_disc_complete = 0;
            if (snd_disc_callback != 0) ((void (*)(s32))snd_disc_callback)(1);
        }
    }
    return snd_reply_buffer != 0 || snd_load_pending != 0;
}
/* localdecomp:end func_0013B620 */
