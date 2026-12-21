#include "common.h"

/* localdecomp:start func_L39_006AC438 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006AC438(void *);

extern s32 func_L39_0067F168();
/* mp_local_create_close: (screen) Pop the GUI slot and close the local Create Game widgets. */
void func_L39_006AC438(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006AC438 */
