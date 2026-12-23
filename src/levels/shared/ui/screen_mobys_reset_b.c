#include "common.h"

/* localdecomp:start func_L01_004D9DA0 */
extern void func_003BC768();
extern void func_003BDF40();


/* Resets three words of state (func_003BDF40), then removes every moby held in the list that
   func_003BC768 empties. */
void func_L01_004D9DA0(void) {
    func_003BDF40();
    func_003BC768();
}
/* localdecomp:end func_L01_004D9DA0 */
