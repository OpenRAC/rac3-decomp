#include "common.h"

/* localdecomp:start func_L01_004CCD08 */
extern u8 *func_003AB020(u8 *);

extern u8 D_L01_001DB1D8[];
/* Constructor of a widget subclass: runs the base constructor, installs this class's vtable and
   returns the object. */
u8 *func_L01_004CCD08(u8 *widget) {
    func_003AB020(widget);
    *(u8 **)(widget + 0x24) = D_L01_001DB1D8;
    return widget;
}
/* localdecomp:end func_L01_004CCD08 */
