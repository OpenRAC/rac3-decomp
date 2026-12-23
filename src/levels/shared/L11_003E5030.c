#include "common.h"

/* localdecomp:start func_L11_003E5030 */
extern void func_003A9440(s32, unsigned long);
/* Queues a write of 0x513F1 to the GS register 0x47 (TEST_1), the pixel test settings used
   before drawing the glows. */
void func_L11_003E5030(void) {
    func_003A9440(0x47, 0x513F1);
}
/* localdecomp:end func_L11_003E5030 */
