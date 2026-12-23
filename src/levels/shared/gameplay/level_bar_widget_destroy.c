#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_004CCDA0);

/* localdecomp:start func_L01_004CCDA8 */
extern void func_003AB168();
extern u8 D_L01_001DB1D8_004CCDA8[];

/* Destructor of a widget subclass: restores this class's vtable, then runs the shared
   destructor. */
void func_L01_004CCDA8(u8 *widget) {
    *(void **)(widget + 0x24) = D_L01_001DB1D8_004CCDA8;
    func_003AB168(widget);
}
/* localdecomp:end func_L01_004CCDA8 */
