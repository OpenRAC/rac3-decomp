#include "common.h"

/* localdecomp:start func_L20_003FB570 */
extern void func_L01_0045A9F0(void);
extern s32 func_L01_0045D218(char *, char *);

/* Moves the moby's walker for this frame: in place when pvar 0x3DA is 0, otherwise through the
   frame-relative move with the moby's own position as the goal. */
void func_L20_003FB570(char *moby)
{
    if (*(short *)(*(char **)(moby + 0x68) + 0x3DA) == 0) {
        func_L01_0045A9F0();
    } else {
        func_L01_0045D218(moby, moby + 0x10);
    }
}
/* localdecomp:end func_L20_003FB570 */
