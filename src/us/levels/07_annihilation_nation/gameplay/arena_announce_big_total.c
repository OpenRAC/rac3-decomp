#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_003344A8 */
extern s32 rand_int_us(s32, s32);
extern void sound_stream_queue_add(s32, s32, s32, s32);

/* Calls `sound_stream_queue_add` with a random sound/effect id from 0x4A to 0x4D, the given value, and
 * 0x78. */
void arena_announce_big_total_us(s32 value) {
    sound_stream_queue_add(rand_int_us(0x4A, 0x4E) & 0xFF, value, 0, 0x78);
}
/* localdecomp:end func_L07_003344A8 */
