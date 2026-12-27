#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00606D68 */
extern void sound_disc_break_us(void);
extern void sound_disc_sync_us(s32);

/* Calls `sound_disc_break_us` and `sound_disc_sync_us` with 0, then returns 1. */
s32 movie_file_close_mp_us(void) {
    sound_disc_break_us();
    sound_disc_sync_us(0);
    return 1;
}
/* localdecomp:end func_L39_00606D68 */
