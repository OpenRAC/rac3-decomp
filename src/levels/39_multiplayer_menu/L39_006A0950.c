#include "common.h"

/* localdecomp:start func_L39_006A0950 */
extern int D_L39_0047D628[];
extern void func_L39_00688400(char *, int);
/* mp_error_dialog_destroy: (screen, flags) Invalidate the frame and highlight ids before
 * passing the flags to the base destructor. */
void func_L39_006A0950(char *screen, int flags)
{
    *(int *)(screen + 0x60) = (int)D_L39_0047D628;
    *(int *)(screen + 0x2B0) = -1;
    *(int *)(screen + 0x2B4) = -1;
    *(int *)(screen + 0x2B8) = -1;
    *(int *)(screen + 0x2BC) = -1;
    *(int *)(screen + 0x2C4) = -1;
    *(int *)(screen + 0x2C8) = -1;
    *(int *)(screen + 0x2C0) = -1;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006A0950 */
