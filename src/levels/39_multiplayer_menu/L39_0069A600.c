#include "common.h"

/* localdecomp:start func_L39_0069A600 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_0069A600(void *);

extern s32 func_L39_0067F168();
/* mp_create_close: (screen) Pop the GUI slot and close the Create Game widgets. */
void func_L39_0069A600(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_0069A600 */
