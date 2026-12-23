#include "common.h"

/* declared by functions of L39_0066F948.c, which this file was cut from */
extern u8 *D_L39_00241640[];

/* localdecomp:start func_L39_00672208 */
extern u8 *D_L39_00241640[];
extern s32 func_L39_00672118(void);

/* Returns the bit of the match settings byte at +0x199 for the source code passed in the first
   argument register; 1 when there are no settings. */
s32 func_L39_00672208(void) {
    u8 *settings = D_L39_00241640[0];
    s32 result = 1;
    if (settings != 0) {
        s32 mask = settings[409];
        result = (mask >> func_L39_00672118()) & 1;
    }
    return result;
}
/* localdecomp:end func_L39_00672208 */
