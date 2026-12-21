#include "common.h"

/* localdecomp:start func_L39_0069CE20 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_0069CE20(void *);

extern s32 func_L39_0067F168();
/* mp_rules_close: (screen) Pop the GUI slot and close the extra game options widgets. */
void func_L39_0069CE20(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_0069CE20 */
