#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/system/put_draw_buffer_large_thunk.h"

/* localdecomp:start func_L01_004028B0 */
extern void gfx_put_draw_env();

/* Calls `gfx_put_draw_env`. */
void put_draw_buffer_large_thunk(void) {
    gfx_put_draw_env();
}
/* localdecomp:end func_L01_004028B0 */
