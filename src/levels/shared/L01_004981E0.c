#include "common.h"

/* localdecomp:start func_L01_004981E0 */
extern s32 D_L01_001D92CC;
extern s32 D_L01_001D92D0;

/* Stores two values in D_L01_001D92CC and D_L01_001D92D0; the pause menu passes 0x40 and 0x1C0. */
void func_L01_004981E0(s32 first, s32 second) {
    D_L01_001D92CC = first;
    D_L01_001D92D0 = second;
}
/* localdecomp:end func_L01_004981E0 */
