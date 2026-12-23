#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A8DC8 */
extern s32 mp_hud_gui;
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00242A50, 16");
__asm__(".extern D_L39_00241120, 16");
extern void hud_gui_update_message_box_mp(void *, s32);

/* Calls `hud_gui_update_message_box_mp` on the interface object's block at +0x1FCA8 once for each local
   player. */
void hud_gui_update_message_boxes_mp(void) {
    s32 i;
    if (mp_hud_gui != 0) {
        for (i = 0; i < *mp_local_player_count; i++) {
            hud_gui_update_message_box_mp((void *)(mp_hud_gui + 0x1FCA8), i);
        }
    }
}
/* localdecomp:end func_L39_005A8DC8 */
