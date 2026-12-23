#include "common.h"

/* localdecomp:start func_L39_005A5C38 */
extern s32 D_001D4CE8_sda;
extern s32 D_001D4CEC_sda;
extern s32 D_001A43E8[];
extern s32 D_L39_002403F8;
extern s32 D_L39_002403FC;

/* Save screen state 26, warning about an unformatted card: either answer (flags 0x2020) goes
   back to the unformatted state. */
void func_L39_005A5C38(void)
{
    s32 flags;
    s32 card_type;

    card_type = D_001A43E8[0];
    if (2 != card_type) {
        D_001D4CE8_sda = 4;
        return;
    }
    flags = D_001D4CEC_sda;
    if (flags & 0x2020) {
        s32 new_flags = flags & ~0x20;
        D_L39_002403F8 = 7;
        D_L39_002403FC = new_flags & ~0x2000;
    }
}
/* localdecomp:end func_L39_005A5C38 */
