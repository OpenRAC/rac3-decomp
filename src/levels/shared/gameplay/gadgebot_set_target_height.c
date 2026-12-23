#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00349AF0 */
/* Stores a height in the moby's pvars at +0xB0; the caller passes the difference between two z
   positions. */
void gadgebot_set_target_height(void *moby, f32 height) {
    *(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0xB0) = height;
}
/* localdecomp:end func_L19_00349AF0 */
