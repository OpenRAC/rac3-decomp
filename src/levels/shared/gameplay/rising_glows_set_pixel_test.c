#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003E5030 */
extern void packet_set_gs_register(s32, unsigned long);
/* Queues a write of 0x513F1 to the GS register 0x47 (TEST_1), the pixel test settings used
   before drawing the glows. */
void rising_glows_set_pixel_test(void) {
    packet_set_gs_register(0x47, 0x513F1);
}
/* localdecomp:end func_L11_003E5030 */
