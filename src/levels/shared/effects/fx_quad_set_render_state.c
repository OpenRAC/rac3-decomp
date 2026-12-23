#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034C428 */
/* Sets the three render-state words at +0x70, +0x80 and +0x88 of an effect quad. */
void fx_quad_set_render_state(u8 *quad) {
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 136) = 0x8000000044;
    *(unsigned long *)(quad + 112) = 0;
}
/* localdecomp:end func_L30_0034C428 */
