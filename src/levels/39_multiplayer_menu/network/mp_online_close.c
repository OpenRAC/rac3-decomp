#include "common.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void func_L39_00688400(void *, s32);

/* localdecomp:start func_L39_006B19B0 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006B19B0(void *);

extern s32 func_L39_0067F168();
/* mp_online_close: (screen) Pop the GUI slot and close the Online Play widgets. */
void func_L39_006B19B0(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006B19B0 */
