#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006B0C50 */
extern void *mp_menu_manager_l39[];
s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* mp_main_menu_close: (screen) Copy the saved display flag back to the manager before closing
 * the widgets. */
void mp_main_menu_close(void *screen)
{
    mp_menu_slot_pop();
    *(u8 *)((u8 *)mp_menu_manager_l39[0] + 0x280) = *(u8 *)((u8 *)screen + 0x2A8);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B0C50 */
