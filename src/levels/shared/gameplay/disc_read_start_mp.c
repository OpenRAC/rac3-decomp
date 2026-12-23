#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/disc_read_start_mp.h"

/* localdecomp:start func_L39_005C29A0 */
extern s32 sound_disc_read(s32, s32, s32, void *);
extern u8 mp_stream_state[];

/* Starts an asynchronous disc read of the given sectors into buffer if no read is in progress.
   Returns the number of bytes being read, or 0 on failure. */
s32 disc_read_start_mp(s32 buffer, s32 lba, s32 sectors)
{
    u8 *state = mp_stream_state;
    if (*(s16 *)(state + 4) == 0 && sectors != 0) {
        *(s32 *)(state + 0x18) = 0;
        *(s32 *)(state + 0x1c) = 0;
        if (sound_disc_read(lba, sectors, buffer, state + 0x40)) {
            *(s32 *)(state + 0x14) = buffer;
            *(s16 *)(state + 4) = 1;
            *(s32 *)(state + 8) = lba;
            *(s32 *)(state + 0x10) = sectors;
            return sectors << 11;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005C29A0 */
