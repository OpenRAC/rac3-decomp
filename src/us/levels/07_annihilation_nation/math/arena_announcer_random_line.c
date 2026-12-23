#include "common.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_003B9E78 */
extern s32 func_L07_00440DE8(s32, s32);
extern void sound_stream_queue_add(s32, s32, s32, s32);

/* Calls `sound_stream_queue_add` with a random 0x62..0x69 value (low byte), the given value, 0 and 0x78. */
void arena_announcer_random_line_us(s32 value) {
    sound_stream_queue_add(func_L07_00440DE8(0x62, 0x69) & 0xFF, value, 0, 0x78);
}
/* localdecomp:end func_L07_003B9E78 */
