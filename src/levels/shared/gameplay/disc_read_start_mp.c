#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/disc_read_start_mp.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_005C29A0 */
extern s32 sound_disc_read(s32, s32, s32, void *);
extern u8 mp_stream_state[];

/* Starts an asynchronous disc read of the given sectors into buffer if no read is in progress.
   Returns the number of bytes being read, or 0 on failure. */
s32 disc_read_start_mp(s32 buffer, s32 lba, s32 sectors)
{
    struct MpStreamStateRecord *state = mp_stream_state;
    if (state->read_status == 0 && sectors != 0) {
        state->read_callback = 0;
        state->read_callback_arg = 0;
        if (sound_disc_read(lba, sectors, buffer, state->unk_40)) {
            state->buffer = buffer;
            state->read_status = 1;
            state->second = lba;
            state->sectors = sectors;
            return sectors << 11;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005C29A0 */
