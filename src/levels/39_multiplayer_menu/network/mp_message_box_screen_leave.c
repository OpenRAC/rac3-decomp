#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00699298 */
/*
 * mp_message_box_screen_leave: Closes the message box screen (screen 11, vtable `mp_message_box_screen_vtable`:
 * the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes, No, OK, Cancel, Retry and
 * Disconnect, texts 0x102B to 0x102F and 0xF5F) (vtable +0xF0): pops the menu slot and closes
 * the menu.
 */
extern void *mp_menu_manager_l39[];
s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);

void mp_message_box_screen_leave(void *menu)
{
    mp_menu_slot_pop();
    mp_menu_close(menu);
    *(u8 *)((u8 *)mp_menu_manager_l39[0] + 0x280) = 0;
    *(u8 *)((u8 *)menu + 0x2B4) = 0;
}
/* localdecomp:end func_L39_00699298 */
