#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005BF418 */
void sound_set_disc_callback_us(void *);
extern u8 D_L39_005C0B70[];

/* Installs `stream_disc_read_done_mp` as the disc completion callback. */
void stream_set_disc_callback_mp_us(void) {
    sound_set_disc_callback_us(D_L39_005C0B70);
}
/* localdecomp:end func_L39_005BF418 */
