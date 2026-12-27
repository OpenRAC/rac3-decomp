#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/phoenix_begin_dma_section.h"

/* localdecomp:start func_L03_00503D00 */
extern void begin_dma_section();

/* Resets the per-frame effect state (`begin_dma_section`) without keeping cached textures. */
void phoenix_begin_dma_section(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_L03_00503D00 */
