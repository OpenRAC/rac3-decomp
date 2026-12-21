#include "common.h"

/* localdecomp:start func_L39_006B0C50 */
extern void *D_00247914[];
s32 func_L39_0067F168(void);
void func_L39_0068ADC8(void *);

/* mp_main_menu_close: (screen) Copy the saved display flag back to the manager before closing
 * the widgets. */
void func_L39_006B0C50(void *screen)
{
    func_L39_0067F168();
    *(u8 *)((u8 *)D_00247914[0] + 0x280) = *(u8 *)((u8 *)screen + 0x2A8);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006B0C50 */
