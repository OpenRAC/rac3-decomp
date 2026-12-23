#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
s32 mp_menu_fix_highlight();

/* localdecomp:start func_L39_0068AF68 */
/*
 * Default event handling of a menu screen: moves the highlight between its widgets. Down (2)
 * selects the next usable widget (`mp_menu_next_selectable`) and Up (1) the previous one
 * (`mp_menu_prev_selectable`), each with the move sound (3); Triangle (5) asks for back (screen request
 * +0x284 = 0x2C) with the back sound (0x17). Returns 1 when it used the event, otherwise 0.
 */
/* defined later in this file with S0_68B3C0 * parameters; declared without prototypes here so the types agree */
s32 mp_menu_fix_highlight();
s32 mp_menu_next_selectable();
s32 mp_menu_prev_selectable();
s32 mp_menu_select_item();
s32 level_sound_play_now(s32, s32, s32);
typedef struct { u8 pad[0x284]; s32 request; } MpMenuScreenRequest;
extern MpMenuScreenRequest *mp_menu_manager[];

s32 mp_menu_default_input(void *menu, s32 event) {
    s32 index;

    mp_menu_fix_highlight(menu);
    if (event == 2) {
        index = mp_menu_next_selectable(menu, -1);
        if (index != -1) {
            level_sound_play_now(3, 0, 0);
        }
        mp_menu_select_item(menu, index, 2);
    } else if (event == 1) {
        index = mp_menu_prev_selectable(menu, -1);
        if (index != -1) {
            level_sound_play_now(3, 0, 0);
        }
        mp_menu_select_item(menu, index, 1);
    } else if (event == 5) {
        mp_menu_manager[0]->request = 0x2C;
        level_sound_play_now(0x17, 0, 0);
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_0068AF68 */
