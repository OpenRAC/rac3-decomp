#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_00699298 */
extern void *mp_menu_manager_l39[];


s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* Leaves the message box: gives its GUI slot back and closes the menu. */
void mp_message_box_screen_leave(struct MpMainMenuInputItem *menu)
{
    mp_menu_slot_pop();
    mp_menu_close(menu);
    ((MpMenuManagerL39Data *)mp_menu_manager_l39[0])->unk_280 = 0;
    menu->unk_2B4 = 0;
}
/* localdecomp:end func_L39_00699298 */
