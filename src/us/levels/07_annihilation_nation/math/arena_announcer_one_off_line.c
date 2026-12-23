#include "common.h"
#include "names/us/levels/level_07.h"

typedef struct {
    u8 pad0[0xA4];
    u16 flags;
} ArenaAnnouncerOneOffVars;

/* localdecomp:start func_L07_003B9EB8 */
extern s32 func_L07_00440DB8(s32);
extern void sound_stream_queue_add(s32, s32, s32, s32);

/* Plays one-shot sound id 0x41 or 0x42 for the moby depending on func_L07_00440DB8(2), setting flag
 * 0x10 or 0x20 so each plays only once. */
void arena_announcer_one_off_line_us(void *object) {
    ArenaAnnouncerOneOffVars *state = *(ArenaAnnouncerOneOffVars **)((u8 *)object + 0x68);
    if (func_L07_00440DB8(2) != 0) {
        if (state->flags & 0x10) {
            return;
        }
        ((long (*)(s32, s32, s32, s32))sound_stream_queue_add)(0x41, (s32)object, 0, 0x78);
        state->flags |= 0x10;
    } else {
        if (state->flags & 0x20) {
            return;
        }
        ((long (*)(s32, s32, s32, s32))sound_stream_queue_add)(0x42, (s32)object, 0, 0x78);
        state->flags |= 0x20;
    }
}
/* localdecomp:end func_L07_003B9EB8 */
