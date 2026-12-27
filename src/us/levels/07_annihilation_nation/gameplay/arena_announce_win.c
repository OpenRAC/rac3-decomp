#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_00334AF0 */
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void sound_stream_queue_add(s32, s32, s32, s32);

/* Picks a random number below 4 and calls `sound_stream_queue_add` with value, selecting id 0x4F, 0x50, or
 * a random id 0x67 to 0x69, and a 0x78 duration. */
void arena_announce_win_us(s32 value) {
    s32 result = rand_below_us(4);
    switch (result) {
    case 0:
        sound_stream_queue_add(0x4F, value, 0, 0x78);
        break;
    case 1:
        sound_stream_queue_add(0x50, value, 0, 0x78);
        break;
    default:
        sound_stream_queue_add(rand_int_us(0x67, 0x69) & 0xFF, value, 0, 0x78);
        break;
    }
}
/* localdecomp:end func_L07_00334AF0 */
