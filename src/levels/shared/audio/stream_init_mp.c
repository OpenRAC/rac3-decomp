#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C12D0 */
void sound_init_vag_streaming(s32, s32, s32, s32);

/* Sets up VAG streaming with 4 streams and a 0x8000-byte buffer. */
void stream_init_mp(void) {
    sound_init_vag_streaming(4, 0x8000, 0, 1);
}
/* localdecomp:end func_L39_005C12D0 */
