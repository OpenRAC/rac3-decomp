#include "common.h"

/* localdecomp:start func_L39_00699298 */
/*
 * mp_message_box_screen_leave: Closes the message box screen (screen 11, vtable D_L39_0047CEB0:
 * the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes, No, OK, Cancel, Retry and
 * Disconnect, texts 0x102B to 0x102F and 0xF5F) (vtable +0xF0): pops the menu slot and closes
 * the menu.
 */
extern void *D_00247914[];
s32 func_L39_0067F168(void);
void func_L39_0068ADC8(void *);

void func_L39_00699298(void *object)
{
    func_L39_0067F168();
    func_L39_0068ADC8(object);
    *(u8 *)((u8 *)D_00247914[0] + 0x280) = 0;
    *(u8 *)((u8 *)object + 0x2B4) = 0;
}
/* localdecomp:end func_L39_00699298 */
