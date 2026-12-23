#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_screen.h"

/* localdecomp:start func_L01_0047DB60 */
extern s32 pause_menu_state_0047DB60[];
/* Returns the pause menu's current screen number (the first word of its state). */
s32 pause_menu_screen(void) {
    return pause_menu_state_0047DB60[0];
}
/* localdecomp:end func_L01_0047DB60 */

/* localdecomp:start func_L01_0047DB70 */
typedef struct {
    u8 pad0[0x50];
    s32 x50[1];
} D_002E9FD8_t;
extern D_002E9FD8_t pause_menu_state;

/* Returns the item chosen in the pause menu for equip slot i (state +0x50). */
s32 pause_menu_selected_item(s32 slot) {
    return pause_menu_state.x50[slot];
}
/* localdecomp:end func_L01_0047DB70 */
