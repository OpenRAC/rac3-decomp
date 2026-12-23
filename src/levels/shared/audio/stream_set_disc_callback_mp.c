#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C1460 */
void sound_set_disc_callback(void *);
extern u8 stream_disc_read_done_callback_mp[];

/* Installs `stream_disc_read_done_mp` as the disc completion callback. */
void stream_set_disc_callback_mp(void) {
    sound_set_disc_callback(stream_disc_read_done_callback_mp);
}
/* localdecomp:end func_L39_005C1460 */
