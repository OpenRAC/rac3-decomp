#include "common.h"

/* localdecomp:start func_L01_004CD2C8 */
extern u8 *func_003AB020(u8 *);

extern u8 D_L01_001DB1F0[];
/* Constructor of a widget subclass: runs the base constructor, installs this class's vtable and
   returns the object. */
u8 *func_L01_004CD2C8(u8 *widget) {
    func_003AB020(widget);
    *(u8 **)(widget + 0x24) = D_L01_001DB1F0;
    return widget;
}
/* localdecomp:end func_L01_004CD2C8 */

LINKER_REMNANT("asm/levels", func_L01_004CD300);
