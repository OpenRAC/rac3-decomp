#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_after_pump_stub */
/* sound_after_pump_stub: Empty hook called after the sound pump in the music and effect update
 * loops. */
void sound_after_pump_stub(void) {
}
/* localdecomp:end sound_after_pump_stub */

/* localdecomp:start sound_before_pump_stub */
/* sound_before_pump_stub: Empty hook called before the sound pump in playback and disc update
 * loops. */
void sound_before_pump_stub(void) {
}
/* localdecomp:end sound_before_pump_stub */

/* localdecomp:start sound_init_vag_streaming */
extern s32 sound_streaming_active;
extern s32 sound_loader_busy;
extern s32 sound_pump(void);
extern s32 sound_disc_sync(s32);
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_init_vag_streaming: Wait for pending loads and disc reads. Configure the stream count,
 * buffer size and two options with command 0x2A. Return the saved result or 0 if already
 * initialized. */
s32 sound_init_vag_streaming(s32 streamCount, s32 bufferSize, s32 optionA, s32 optionB) {
    s32 request[4];
    if (sound_streaming_active == 1) return 0;
    if (sound_loader_busy != 0) {
        while (sound_pump() != 0);
    }
    sound_disc_sync(0);
    request[0] = streamCount;
    request[1] = bufferSize;
    request[2] = optionA;
    request[3] = optionB;
    return sound_streaming_active = sound_send_command_sync(0x2A, 0x10, request);
}
/* localdecomp:end sound_init_vag_streaming */

LINKER_REMNANT("asm/mp_core/remnants", func_00194720);

/* localdecomp:start sound_stop_all_streams */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_stop_all_streams: Queue command 0x34 to stop every audio stream. Return the submission
 * status. */
s32 sound_stop_all_streams(void) {
    return sound_queue_command(0x34, 0, 0, 0, 0);
}
/* localdecomp:end sound_stop_all_streams */

LINKER_REMNANT("asm/mp_core/remnants", func_00194760);
