#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_005E40A0 */
__asm__(".extern D_001D8458_sda_005E40A0, 4");
extern s32 D_001D8458_sda_005E40A0;
__asm__(".extern D_L39_00242B2C, 16");
extern u8 D_L39_00242B2C;
extern s32 gui_context_index(void);
extern struct MpHero *hero_local_get_us(s32);
extern void mp_request_slot_hold(s32, s32);
extern s32 func_003B9BD0_005E40A0(s32);
extern void list_widget_update_mp(s32, s32);
extern void pause_list_track_selection(void);
extern void pause_list_handle_buttons(s32, s32);
extern void mp_option_rows_refresh_us(void);
extern s32 func_003B97B0_005E40A0(void);
extern s32 level_custom_gravity_get(void);
extern void level_request_mp_us(s32, s32);
extern void mp_set_menu_value_us(s32);
extern s32 func_L01_004300C0(void);
extern void temp_buffer_flag_clear_level(void);
extern void tyhrranoid_one_eyed_remove_quiet(s32);
extern s32 func_00381CC0_005E40A0(void);
extern void gui_screen_set_next(s32);

/* Per-frame menu update: in state 0 sets up the selected player's screen from the player count and
 * starts the menu pieces; in state 1 waits for `popup_update_input` to finish; then runs its follow-up
 * calls when func_L01_004300C0 is nonzero. */
void pause_screen_update_mp_us(s32 screen) {
    s32 mode = 0;
    s32 sel;
    struct MpHero *o;
    o = hero_local_get_us(gui_context_index());
    sel = D_001D8458_sda_005E40A0;
    switch (sel) {
    case 0:
        ((struct MenuReadButtonsRepeatRecord *)o->pad)->unk_1CC = 2;
        sel = ((struct MenuReadButtonsRepeatRecord *)o->pad)->pressed;
        mp_request_slot_hold(gui_context_index(), 10);
        switch (gui_context_index()) {
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        case 3:
            mode = 3;
            break;
        }
        list_widget_update_mp(func_003B9BD0_005E40A0(mode), sel);
        pause_list_track_selection();
        pause_list_handle_buttons(screen, sel);
        mp_option_rows_refresh_us();
        break;
    case 1:
        if (func_003B97B0_005E40A0() == 0) {
            D_001D8458_sda_005E40A0 = 0;
            if (level_custom_gravity_get() == 1) {
                level_request_mp_us(-1, 1);
                mp_set_menu_value_us(8);
            }
        }
        break;
    }
    if (func_L01_004300C0() != 0) {
        temp_buffer_flag_clear_level();
        tyhrranoid_one_eyed_remove_quiet(screen);
        if (D_L39_00242B2C == 0) {
            gui_screen_set_next(func_00381CC0_005E40A0());
        }
    }
}
/* localdecomp:end func_L39_005E40A0 */
