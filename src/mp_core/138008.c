#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00138008 */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_12AC40;
extern volatile int D_0019FC20;
extern volatile int D_0019FC28;
extern volatile int D_0019FC2C;
extern volatile int D_0019FC30;
extern volatile int D_0019FC34;
extern char D_001B5AD0[];
extern char D_001B5AE0[];
extern char D_001B5AF0[];
extern char D_001B5B00[];
extern int func_00126260();

void func_00138008(void)
{
    SemaParam_12AC40 sp;

    if (D_0019FC28 != -1 && D_0019FC2C != -1 && D_0019FC30 != -1) {
        return;
    }
    sp.init_count = 1;
    sp.max_count = 1;
    sp.option = (u32)D_001B5AD0;
    D_0019FC28 = func_00126260(&sp);
    sp.option = (u32)D_001B5AE0;
    D_0019FC2C = func_00126260(&sp);
    sp.option = (u32)D_001B5AF0;
    D_0019FC30 = func_00126260(&sp);
    sp.option = (u32)D_001B5B00;
    sp.init_count = 0;
    D_0019FC20 = func_00126260(&sp);
    D_0019FC34 = 0;
}
/* localdecomp:end func_00138008 */
