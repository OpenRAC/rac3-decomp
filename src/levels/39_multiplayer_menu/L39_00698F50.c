#include "common.h"

/* localdecomp:start func_L39_00698F50 */
/*
 * mp_message_box_screen_destroy: Destructor of the message box screen (screen 11, vtable
 * D_L39_0047CEB0: the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes, No, OK,
 * Cancel, Retry and Disconnect, texts 0x102B to 0x102F and 0xF5F): sets its vtable and runs the
 * menu base destructor.
 */
extern u8 D_L39_0047CEB0[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00698F50(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047CEB0;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_00698F50 */
