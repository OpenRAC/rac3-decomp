#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005C0958 */
extern s32 func_00194A60(s32, s32, s32, void *);
extern u8 mp_stream_state_level_us[];

/* Starts a transfer when the slot at `mp_stream_state_level_us` is idle and count is non-zero: calls
 * func_00194A60 and, on success, records first, second and count in the slot and returns count
 * times 0x800, else 0. */
s32 disc_read_start_mp_us(s32 first, s32 second, s32 count) {
    u8 *state = mp_stream_state_level_us;
    if (*(s16 *)(state + 4) == 0 && count != 0) {
        *(s32 *)(state + 0x18) = 0;
        *(s32 *)(state + 0x1C) = 0;
        if (func_00194A60(second, count, first, state + 0x40)) {
            *(s32 *)(state + 0x14) = first;
            *(s16 *)(state + 4) = 1;
            *(s32 *)(state + 8) = second;
            *(s32 *)(state + 0x10) = count;
            return count << 11;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005C0958 */
