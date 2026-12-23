#include "common.h"

/* localdecomp:start func_L01_004D5A50 */
extern s32 func_L01_004D5A50();
extern u8 *D_L01_001E11E4[];

extern void func_003B1B88(void *);

/* Movie decoder callback: stops the video input ring's DMA (the decoder at D_L01_001E11E4, ring
   at +0x48) and returns 1. */
s32 func_L01_004D5A50(void) {
    func_003B1B88(D_L01_001E11E4[0] + 0x48);
    return 1;
}
/* localdecomp:end func_L01_004D5A50 */

/* localdecomp:start func_L01_004D5A78 */
extern s32 func_L01_004D5A78();
extern u8 *D_L01_001E11E4[];

extern void func_003B1C98(void *);

/* Movie decoder callback: restarts the video input ring's DMA (the decoder at D_L01_001E11E4,
   ring at +0x48) and returns 1. */
s32 func_L01_004D5A78(void) {
    func_003B1C98(D_L01_001E11E4[0] + 0x48);
    return 1;
}
/* localdecomp:end func_L01_004D5A78 */
