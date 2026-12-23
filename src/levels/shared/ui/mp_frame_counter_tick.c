#include "common.h"

/* localdecomp:start func_L39_005D6408 */
extern u8 D_L39_002429AE;
extern s32 D_001D5C98_sda;
extern s32 D_001A5810[];

/* While D_L39_002429AE is 0, advances the frame counter D_001D5C98; when D_001A5810 is nonzero
   it adds 10 extra every 50 calls, probably so that 50 Hz video counts in 60ths. */
void func_L39_005D6408(void) {
    if (D_L39_002429AE == 0) {
        s32 ticks = D_001D5C98_sda;
        D_001D5C98_sda = ticks + 1;
        if ((ticks + 1) % 50 == 0 && D_001A5810[0] != 0) {
            D_001D5C98_sda = ticks + 11;
        }
    }
}
/* localdecomp:end func_L39_005D6408 */
