#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006AA9B8 */
extern void mp_menu_close(void *);
extern s32 mp_menu_slot_pop();

/* mp_keyboard_close: (screen) Release the GUI slot and invalidate the extra keyboard element
 * ids. */
void mp_keyboard_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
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
