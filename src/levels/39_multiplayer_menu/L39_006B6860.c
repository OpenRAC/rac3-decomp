#include "common.h"

/* localdecomp:start func_L39_006B6860 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006B6860(void *);

extern s32 func_L39_0067F168();
/* mp_private_message_close: (screen) Pop the GUI slot and close the Private Message widgets. */
void func_L39_006B6860(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006B6860 */
