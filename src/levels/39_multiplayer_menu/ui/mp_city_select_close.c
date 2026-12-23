#include "common.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8490 */
extern void func_L39_0068ADC8(void *);
extern s32 func_L39_0067F168();

/* mp_city_select_close: (screen) Close the widgets and invalidate all frame handles for the
 * next visit. */
void func_L39_006C8490(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
    *(s32 *)((u8 *)screen + 0x380) = -1;
    *(s32 *)((u8 *)screen + 0x384) = -1;
    *(s32 *)((u8 *)screen + 0x388) = -1;
    *(s32 *)((u8 *)screen + 0x38C) = -1;
    *(s32 *)((u8 *)screen + 0x398) = -1;
    *(s32 *)((u8 *)screen + 0x390) = -1;
    *(s32 *)((u8 *)screen + 0x39C) = -1;
    *(s32 *)((u8 *)screen + 0x3A0) = -1;
    *(s32 *)((u8 *)screen + 0x3A4) = -1;
}
/* localdecomp:end func_L39_006C8490 */
