#include "common.h"

/* localdecomp:start func_L39_0060C330 */
extern s32 func_0038CAD0(void *);
extern s32 func_003BDF60(s16, s32, s32, s32);
extern s32 D_L39_0024CC70;
extern s16 D_001FC362 __attribute__((section(".data")));

/* Step callback of a transition screen: ticks its timer and sets the screen fade for the current
   frame of a 250-frame sequence with 12-frame fades. Returns 1 once the timer has run out. */
s32 func_L39_0060C330(void)
{
    s32 finished = func_0038CAD0(&D_L39_0024CC70) != 0;
    func_003BDF60(D_001FC362, 250, 12, 12);
    return finished;
}
/* localdecomp:end func_L39_0060C330 */
