#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_set_reverb */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_reverb: Queue command 0x50 with core, effect type, depth and two effect parameters.
 * Passing zeros after core clears the effect. Return the submission status. */
s32 sound_set_reverb(s32 core, s32 effectType, s32 depth, s32 delay, s32 feedback) {
    s32 request[5];
    request[0] = core;
    request[1] = effectType;
    request[2] = depth;
    request[3] = delay;
    request[4] = feedback;
    return sound_queue_command(0x50, 0x14, request, 0, 0);
}
/* localdecomp:end sound_set_reverb */

/* localdecomp:start sound_reserve_reverb */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_reserve_reverb: Allocate reverb work space for core and effectType with command 0x51.
 * Return the submission status. */
s32 sound_reserve_reverb(s32 core, s32 effectType) {
    s32 request[4];
    request[0] = core;
    request[1] = effectType;
    return sound_queue_command(0x51, 8, request, 0, 0);
}
/* localdecomp:end sound_reserve_reverb */

/* localdecomp:start sound_auto_reverb */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_auto_reverb: Queue the transition to depth on core using duration and mode. Return the
 * submission status. */
s32 sound_auto_reverb(s32 core, s32 depth, s32 duration, s32 mode) {
    s32 request[4];
    request[0] = core;
    request[1] = depth;
    request[2] = duration;
    request[3] = mode;
    return sound_queue_command(0x10, 0x10, request, 0, 0);
}
/* localdecomp:end sound_auto_reverb */

LINKER_REMNANT("asm/mp_core/remnants", func_00194C80);

/* localdecomp:start sound_open_movie */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_open_movie: Configure movie audio with buffer and block sizes, volume, pan, channel count
 * and format. Return the buffer address or a negative error. */
s32 sound_open_movie(s32 bufferSize, s32 blockSize, s32 volume, s32 pan, s32 channels, s32 format) {
    s32 request[6];
    request[0] = bufferSize;
    request[1] = blockSize;
    request[2] = volume;
    request[3] = pan;
    request[4] = channels;
    request[5] = format;
    return sound_send_command_sync(0x3B, 0x18, request);
}
/* localdecomp:end sound_open_movie */

/* localdecomp:start sound_reset_movie */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_reset_movie: Reset movie audio with command 0x3D before the player clears its cursors.
 * Return the server reply. */
s32 sound_reset_movie(void) {
    return sound_send_command_sync(0x3D, 0, 0);
}
/* localdecomp:end sound_reset_movie */

LINKER_REMNANT("asm/mp_core/remnants", func_00194D30);

/* localdecomp:start sound_movie_command_3c */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_movie_command_3c: Send the movie player's command 0x3C with no payload and return the
 * server reply. */
s32 sound_movie_command_3c(void) {
    return sound_send_command_sync(0x3C, 0, 0);
}
/* localdecomp:end sound_movie_command_3c */

/* localdecomp:start sound_start_movie */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_start_movie: Start movie playback with the buffer base, aligned size and start position.
 * Format 3 supplies two extra arguments. Return the server reply. */
s32 sound_start_movie(s32 base, s32 size, s32 start, s32 formatArgA, s32 formatArgB) {
    s32 request[5];
    request[0] = base;
    request[1] = size;
    request[2] = start;
    request[3] = formatArgA;
    request[4] = formatArgB;
    return sound_send_command_sync(0x3E, 0x14, request);
}
/* localdecomp:end sound_start_movie */

/* localdecomp:start sound_movie_position */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_movie_position: Return the reply to command 0x40. The movie player takes the low 24 bits
 * as the current playback address. */
s32 sound_movie_position(void) {
    return sound_send_command_sync(0x40, 0, 0);
}
/* localdecomp:end sound_movie_position */

/* localdecomp:start sound_update_movie_adpcm */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_update_movie_adpcm: Submit size and offset for the next movie ADPCM update. Return the
 * server reply. */
s32 sound_update_movie_adpcm(s32 size, s32 offset) {
    s32 request[4];
    request[0] = size;
    request[1] = offset;
    return sound_send_command_sync(0x5A, 8, request);
}
/* localdecomp:end sound_update_movie_adpcm */

/* localdecomp:start sound_get_movie_nax */
extern s32 sound_send_command_sync(s32, s32, void *);
/* sound_get_movie_nax: Return the movie sound channel's next address. The caller uses a 12-bit
 * difference to track playback. */
s32 sound_get_movie_nax(void) {
    return sound_send_command_sync(0x5B, 0, 0);
}
/* localdecomp:end sound_get_movie_nax */

LINKER_REMNANT("asm/mp_core/remnants", func_00194E20);



/* localdecomp:start sound_scale_pitch_modifier */
/* sound_scale_pitch_modifier: Return distanceTerm scaled by 1524 over 741. The effect update
 * passes a distance term for the pitch modifier. */
s32 sound_scale_pitch_modifier(s32 distanceTerm)
{
    return (distanceTerm * 0x5F4) / 0x2E5;
}
/* localdecomp:end sound_scale_pitch_modifier */
