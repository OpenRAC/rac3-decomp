#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sound_commit_command(void);
/* --- end of declarations from other files --- */

/* localdecomp:start sound_commit_command */
extern s32 *sound_command_buffers[2];
extern s32 sound_write_buffer;
extern s32 sound_pump(void);
/* sound_commit_command: Increment the count in the active batch after writing a command. Return
 * the pump's busy status. */
s32 sound_commit_command(void) {
    s32 *commandCount = sound_command_buffers[sound_write_buffer];
    *commandCount = *commandCount + 1;
    return sound_pump();
}
/* localdecomp:end sound_commit_command */
