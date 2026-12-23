#include "common.h"
#include "names/levels/frontbin.h"
#include "names/variants/levels/shared/l03_00503d00.h"

/* localdecomp:start func_L03_00503D00 */
extern void begin_dma_section();

/* Resets the per-frame effect state (`begin_dma_section`) without keeping cached textures. */
void func_L03_00503D00(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_L03_00503D00 */
