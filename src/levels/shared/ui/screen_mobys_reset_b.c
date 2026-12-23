#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D9DA0 */
extern void screen_mobys_remove();
extern void func_003BDF40();


/* Resets three words of state (func_003BDF40), then removes every moby held in the list that
   `screen_mobys_remove` empties. */
void screen_mobys_reset_b(void) {
    func_003BDF40();
    screen_mobys_remove();
}
/* localdecomp:end func_L01_004D9DA0 */
