#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_set_voice_range */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_voice_range: Assign voices first through last to group with command 0x4E. The menu
 * uses voices 24 through 47. Return the submission status. */
s32 sound_set_voice_range(s32 group, s32 first, s32 last) {
    s32 request[4];
    request[0] = group;
    request[1] = first;
    request[2] = last;
    return sound_queue_command(0x4E, 0xC, request, 0, 0);
}
/* localdecomp:end sound_set_voice_range */

/* localdecomp:start sound_set_voice_mode */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_voice_mode: Queue voice mode with command 0x64 before setting group ranges. Return
 * the submission status. */
s32 sound_set_voice_mode(s32 mode) {
    s32 request[4];
    request[0] = mode;
    return sound_queue_command(0x64, 4, request, 0, 0);
}
/* localdecomp:end sound_set_voice_mode */

LINKER_REMNANT("asm/mp_core/remnants", func_00193D18);

/* localdecomp:start sound_play_with_callback */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_play_with_callback: Queue sound from bank with volume, pan, pitch modifier and bend. Save
 * callback and context for the new handle. Return the submission status. */
s32 sound_play_with_callback(s32 bank, s32 sound, s32 volume, s32 pan, s32 pitchModifier, s32 pitchBend, s32 callback, s32 context) {
    s32 request[6];
    request[0] = bank;
    request[1] = sound;
    request[2] = volume;
    request[3] = pan;
    request[4] = pitchModifier;
    request[5] = pitchBend;
    return sound_queue_command(0x11, 0x18, request, callback, context);
}
/* localdecomp:end sound_play_with_callback */

LINKER_REMNANT("asm/mp_core/remnants", func_00193D80);

/* localdecomp:start sound_stop_handle */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_stop_handle: Queue command 0x15 to stop playback of handle. Return the submission status. */
s32 sound_stop_handle(s32 handle) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x15, 4, request, 0, 0);
}
/* localdecomp:end sound_stop_handle */

LINKER_REMNANT("asm/mp_core/remnants", func_00193DC8);

/* localdecomp:start sound_stop_all */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_stop_all: Queue command 0x18 to stop all sounds during shutdown. Return the submission
 * status. */
s32 sound_stop_all(void) {
    return sound_queue_command(0x18, 0, 0, 0, 0);
}
/* localdecomp:end sound_stop_all */

/* localdecomp:start sound_pause_groups */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_pause_groups: Pause sounds selected by groupMask with command 0x16. Level 39 passes 0x4D.
 * Return the submission status. */
s32 sound_pause_groups(s32 groupMask) {
    s32 request[4];
    request[0] = groupMask;
    return sound_queue_command(0x16, 4, request, 0, 0);
}
/* localdecomp:end sound_pause_groups */

/* localdecomp:start sound_resume_groups */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_resume_groups: Resume sounds selected by groupMask with command 0x17. Return the
 * submission status. */
s32 sound_resume_groups(s32 groupMask) {
    s32 request[4];
    request[0] = groupMask;
    return sound_queue_command(0x17, 4, request, 0, 0);
}
/* localdecomp:end sound_resume_groups */

/* localdecomp:start sound_query_playing */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_query_playing: Ask whether handle is still playing. Report the result through callback
 * with context. Return the submission status. */
s32 sound_query_playing(s32 handle, s32 callback, long context) {
    s32 request[4];
    request[0] = handle;
    return sound_queue_command(0x19, 4, request, callback, context);
}
/* localdecomp:end sound_query_playing */

LINKER_REMNANT("asm/mp_core/remnants", func_00193EB0);

/* localdecomp:start sound_set_parameters */
extern s32 sound_set_parameters_async(s32, s32, s32, s32, s32, s32, s32, s32);
/* sound_set_parameters: Update the playback fields selected by mask for handle without requesting
 * a callback. Return the submission status. */
s32 sound_set_parameters(s32 handle, s32 mask, s32 volume, s32 pan, s32 pitchModifier, s32 pitchBend) {
    return sound_set_parameters_async(handle, mask, volume, pan, pitchModifier, pitchBend, 0, 0);
}
/* localdecomp:end sound_set_parameters */

/* localdecomp:start sound_set_parameters_async */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_parameters_async: Queue mask, volume, pan, pitch modifier and bend for handle. Save
 * callback and context for the result. Return the submission status. */
s32 sound_set_parameters_async(s32 handle, s32 mask, s32 volume, s32 pan, s32 pitchModifier, s32 pitchBend, s32 callback, s32 context) {
    s32 request[6];
    request[0] = handle;
    request[1] = mask;
    request[2] = volume;
    request[3] = pan;
    request[4] = pitchModifier;
    request[5] = pitchBend;
    return sound_queue_command(0x21, 0x18, request, callback, context);
}
/* localdecomp:end sound_set_parameters_async */

LINKER_REMNANT("asm/mp_core/remnants", func_00193F50);
