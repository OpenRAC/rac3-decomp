#include "common.h"
#include "names/levels/level_39.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8490 */
extern void mp_menu_close(void *);
extern s32 mp_menu_slot_pop();

/* mp_city_select_close: (screen) Close the widgets and invalidate all frame handles for the
 * next visit. */
void mp_city_select_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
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
