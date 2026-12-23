#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00698F50 */
/*
 * mp_message_box_screen_destroy: Destructor of the message box screen (screen 11, vtable
 * `mp_message_box_screen_vtable`: the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes, No, OK,
 * Cancel, Retry and Disconnect, texts 0x102B to 0x102F and 0xF5F): sets its vtable and runs the
 * menu base destructor.
 */
extern u8 mp_message_box_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_message_box_screen_destroy(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = mp_message_box_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_00698F50 */
