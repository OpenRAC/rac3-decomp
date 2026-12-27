#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_005C0958 */
extern s32 sound_disc_read_us(s32, s32, s32, void *);
extern u8 mp_stream_state_level_us[];

/* Starts a transfer when the slot at `mp_stream_state_level_us` is idle and count is non-zero: calls
 * `sound_disc_read_us` and, on success, records first, second and count in the slot and returns count
 * times 0x800, else 0. */
s32 disc_read_start_mp_us(s32 first, s32 second, s32 count) {
    struct MpStreamStateRecord *state = mp_stream_state_level_us;
    if (state->read_status == 0 && count != 0) {
        state->read_callback = 0;
        state->read_callback_arg = 0;
        if (sound_disc_read_us(second, count, first, state->unk_40)) {
            state->buffer = first;
            state->read_status = 1;
            state->second = second;
            state->sectors = count;
            return count << 11;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005C0958 */
