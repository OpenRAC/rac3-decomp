#include "common.h"

/* localdecomp:start func_L39_006AA9B8 */
extern void func_L39_0068ADC8(void *);
extern s32 func_L39_0067F168();

/* mp_keyboard_close: (screen) Release the GUI slot and invalidate the extra keyboard element
 * ids. */
void func_L39_006AA9B8(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
    *(s32 *)((u8 *)screen + 0x39C) = -1;
    *(s32 *)((u8 *)screen + 0x3A0) = -1;
    *(s32 *)((u8 *)screen + 0x3AC) = -1;
    *(s32 *)((u8 *)screen + 0x3A8) = -1;
    *(s32 *)((u8 *)screen + 0x3A4) = -1;
    *(s32 *)((u8 *)screen + 0x3B0) = -1;
    *(s32 *)((u8 *)screen + 0x3B4) = -1;
    *(s32 *)((u8 *)screen + 0x3B8) = -1;
}
/* localdecomp:end func_L39_006AA9B8 */
