#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060A5D0 */
void mpeg_set_stream_handler();

/* Registers a stream callback with the MPEG decoder, passing its arguments straight through, and
   returns 1. */
s32 video_dec_add_stream_callback_mp(void) {
    mpeg_set_stream_handler();
    return 1;
}
/* localdecomp:end func_L39_0060A5D0 */
