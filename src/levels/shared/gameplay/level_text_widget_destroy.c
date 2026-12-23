#include "common.h"

/* localdecomp:start func_L01_004CD368 */
extern void func_003AB168();
extern u8 D_L01_001DB1F0_004CD368[];

/* Destructor of a widget subclass: restores this class's vtable, then runs the shared
   destructor. */
void func_L01_004CD368(u8 *widget) {
    *(void **)(widget + 0x24) = D_L01_001DB1F0_004CD368;
    func_003AB168(widget);
}
/* localdecomp:end func_L01_004CD368 */
