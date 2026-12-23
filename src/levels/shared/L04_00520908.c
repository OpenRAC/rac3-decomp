#include "common.h"

/* localdecomp:start func_L04_00520908 */
extern void func_L04_00520908(void *p);
extern void func_L04_00520908(void *);

extern void func_003E6FF0_00520908(void *, s32);

/* Sets the GUI screen's state word to 0. */
void func_L04_00520908(void *screen) {
    func_003E6FF0_00520908(screen, 0);
}
/* localdecomp:end func_L04_00520908 */
