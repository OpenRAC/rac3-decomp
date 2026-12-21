#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sound_disc_sync(s32);
/* --- end of declarations from other files --- */

extern s32 sound_streaming_active;
extern s32 sound_disc_complete;
extern s32 sound_shared_status[] __attribute__((section(".sdata")));
extern u8 sound_status_end[] __attribute__((section(".sdata")));
extern s32 sce_cd_sync(s32);
extern void func_00126C58(void *, void *);
extern s32 sound_pump(void);

/* localdecomp:start sound_disc_sync */
/* sound_disc_sync: Check the current disc read. With streaming active return 1 if busy in
 * waitMode 1, otherwise pump until complete and return 0. Forward other reads to the disc
 * service. */
s32 sound_disc_sync(s32 waitMode)
{
    u8 *statusEnd;
    s32 complete;

    if (sound_streaming_active == 0) {
        return sce_cd_sync(waitMode);
    }
    statusEnd = sound_status_end;
    func_00126C58(sound_shared_status, statusEnd);
    complete = (u32)sound_shared_status[0] < 1;
    sound_disc_complete = complete;
    if (complete == 1) {
        return 0;
    }
    if (waitMode == 1) {
        return 1;
    }
    while (sound_disc_complete == 0) {
        sound_pump();
        func_00126C58(sound_shared_status, statusEnd);
        complete = (u32)sound_shared_status[0] < 1;
        sound_disc_complete = complete;
    }
    return 0;
}
/* localdecomp:end sound_disc_sync */

/* localdecomp:start sound_disc_break */
extern s32 sound_streaming_active;
extern s32 sound_queue_command(s32, s32, void *, s32, long);
extern s32 mp_sce_cd_break(void);
/* sound_disc_break: Request cancellation of the current read. Return the direct disc result or 1
 * after queuing command 0x37 during streaming. */
s32 sound_disc_break(void) {
    if (sound_streaming_active == 0) {
        return mp_sce_cd_break();
    }
    sound_queue_command(0x37, 0, 0, 0, 0);
    return 1;
}
/* localdecomp:end sound_disc_break */

extern s32 sound_streaming_active;
typedef struct {
    s32 status;
    u8 pad04[12];
    s32 result;
} DiscStatus;

extern DiscStatus sound_shared_status_00194B40 __attribute__((section(".sdata")));
extern s32 mp_sce_cd_get_error(void);

/* localdecomp:start sound_disc_error */
/* sound_disc_error: Return the latest read error from the shared status during streaming or from
 * the disc service otherwise. */
s32 sound_disc_error(void)
{
    if (!sound_streaming_active) {
        return mp_sce_cd_get_error();
    }
    return sound_shared_status_00194B40.result;
}
/* localdecomp:end sound_disc_error */

LINKER_REMNANT("asm/mp_core/remnants", func_00194B78);

/* localdecomp:start sound_set_disc_callback */
extern s32 sound_streaming_active;
extern s32 sound_disc_callback;
extern s32 cd_set_callback(s32);
/* sound_set_disc_callback: Install callback for disc completion and return the previous function.
 * Use the disc service directly outside streaming mode. */
s32 sound_set_disc_callback(s32 callback) {
    s32 previous;
    if (sound_streaming_active == 0) {
        return cd_set_callback(callback);
    }
    previous = sound_disc_callback;
    sound_disc_callback = callback;
    return previous;
}
/* localdecomp:end sound_set_disc_callback */

LINKER_REMNANT("asm/mp_core/remnants", func_00194BB8);
