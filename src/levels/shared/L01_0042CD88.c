#include "common.h"

/* localdecomp:start func_L01_0042CD88 */
extern void func_003A2750(s32);
extern void func_0039A9B0(s32, s32);

/* Loads a gadget's data into a buffer slot and waits for the disc before and after. */
void func_L01_0042CD88(s32 class_id, s32 slot) {
    func_003A2750(1);
    func_0039A9B0(class_id, slot);
    func_003A2750(1);
}
/* localdecomp:end func_L01_0042CD88 */

LINKER_REMNANT("asm/levels", func_L01_0042CDD0);
