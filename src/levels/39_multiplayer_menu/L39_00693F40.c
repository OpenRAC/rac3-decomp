#include "common.h"

/* localdecomp:start func_L39_00693F40 */
/*
 * mp_clan_screen_leave: Closes the CLAN MEMBERS and CLAN STATS screen (screen 6, vtable
 * D_L39_0047CA68) (vtable +0xF0): pops the menu slot and closes the menu.
 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_00693F40(void *);

extern s32 func_L39_0067F168();
void func_L39_00693F40(void *menu) {
    func_L39_0067F168(menu);
    func_L39_0068ADC8(menu);
}
/* localdecomp:end func_L39_00693F40 */
