#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_pause_vag */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_pause_vag: Pause stream handle with command 0x2D. Return the submission status. */
s32 sound_pause_vag(s32 handle) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x2D, 4, request, 0, 0);
}
/* localdecomp:end sound_pause_vag */

/* localdecomp:start sound_resume_vag */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_resume_vag: Resume stream handle with command 0x2E. Return the submission status. */
s32 sound_resume_vag(s32 handle) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x2E, 4, request, 0, 0);
}
/* localdecomp:end sound_resume_vag */

/* localdecomp:start sound_query_stream_time */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_query_stream_time: Request the time for handle with command 0x30. The callback writes the
 * result to channel offset 0x14 through context. Return the submission status. */
s32 sound_query_stream_time(s32 handle, s32 callback, long context) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x30, 4, request, callback, context);
}
/* localdecomp:end sound_query_stream_time */

/* localdecomp:start sound_query_stream_remaining */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_query_stream_remaining: Request the remaining time for handle with command 0x32. The
 * callback stores it at channel offset 0x18 for fading. Return the submission status. */
s32 sound_query_stream_remaining(s32 handle, s32 callback, long context) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x32, 4, request, callback, context);
}
/* localdecomp:end sound_query_stream_remaining */

/* localdecomp:start sound_query_stream_buffered */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_query_stream_buffered: Ask if handle is buffered and send the result to callback with
 * context. Return the submission status. */
s32 sound_query_stream_buffered(s32 handle, s32 callback, long context) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x4F, 4, request, callback, context);
}
/* localdecomp:end sound_query_stream_buffered */

/* localdecomp:start sound_check_disc_idle */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_check_disc_idle: Query disc availability for streaming with mode. Return the synchronous
 * reply to command 0x36. */
s32 sound_check_disc_idle(s32 mode) {
    s32 request[4];
    request[0] = mode;
    return sound_send_command_sync(0x36, 4, request);
}
/* localdecomp:end sound_check_disc_idle */

/* localdecomp:start sound_disc_read */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
extern s32 mp_sce_cd_read(void);
extern s32 sound_disc_sync(s32);
extern void func_00126B28(void *, void *);
extern s32 sound_queue_command();
/* Ported from rac2-decomp/src/core/001334B8-g8.c (CdStartRead). */
extern s32 sound_streaming_active;
extern s32 sound_disc_pending;
extern s32 sound_disc_complete;
/* Sound-server read status, updated through the IOP transfer and polled by func_00194A38. */
extern volatile s32 sound_shared_status_00194970;
extern volatile s32 sound_shared_status_tail_00194970;
extern u8 sound_status_end;
__asm__(".extern sound_shared_status_00194970, 16");
__asm__(".extern sound_shared_status_tail_00194970, 16");
__asm__(".extern sound_status_end, 16");
/* sound_disc_read: Start a read of sectors from lba into buffer. Pass mode through for direct
 * reads. During streaming return 0 if busy or 1 after queuing the request. */
int sound_disc_read(int lba, int sectors, void *buffer, unsigned char *mode) {
    extern s32 mp_sce_cd_read(void);
    extern s32 sound_disc_sync(s32);
    extern void func_00126B28(void *, void *);
    extern s32 sound_queue_command(s32, s32, void *, s32, long);
    int payload[4];

    if (sound_streaming_active == 0) {
        /* Preserve the owning file's no-argument declaration of the SDK entry. */
        return ((s32 (*)(s32, s32, void *, u8 *))mp_sce_cd_read)(lba, sectors, buffer, mode);
    }
    if (sound_disc_sync(1) == 1) {
        return 0;
    }
    /* Publish the busy word and clear the error before the server takes the request. */
    sound_shared_status_00194970 = 1;
    sound_shared_status_tail_00194970 = 0;
    func_00126B28((void *)&sound_shared_status_00194970, &sound_status_end);
    payload[0] = lba;
    payload[1] = sectors;
    payload[2] = (int)buffer;
    sound_disc_pending = 1;
    sound_disc_complete = 0;
    sound_queue_command(0x38, 0xC, payload, 0, 0);
    return 1;
}
/* localdecomp:end sound_disc_read */
