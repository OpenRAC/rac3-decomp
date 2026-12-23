#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/fx_frame_reset_thunk.h"

/* localdecomp:start func_L01_005162B0 */
extern void begin_dma_section();

/* Calls `begin_dma_section` (fx_frame_reset) with 0. */
void fx_frame_reset_thunk(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_L01_005162B0 */

/* localdecomp:start func_L01_005162D0 */
extern void dma_close_draw_section();

/* Calls `dma_close_draw_section` (DoGifPaging). */
void dma_close_draw_section_thunk(void) {
    dma_close_draw_section();
}
/* localdecomp:end func_L01_005162D0 */
