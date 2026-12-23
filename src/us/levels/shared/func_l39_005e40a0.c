#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005E6610 (src/levels/shared/L39_005E6388.c) */
/* localdecomp:start func_L39_005E40A0 */
__asm__(".extern D_001D8458_sda_005E40A0, 4");
extern s32 D_001D8458_sda_005E40A0;
__asm__(".extern D_L39_00242B2C, 16");
extern u8 D_L39_00242B2C;
extern s32 gui_context_index(void);
extern u8 *hero_local_get(s32);
extern void mp_request_slot_hold(s32, s32);
extern s32 func_003B9BD0_005E40A0(s32);
extern void list_widget_update_mp(s32, s32);
extern void pause_list_track_selection(void);
extern void pause_list_handle_buttons(s32, s32);
extern void mp_option_rows_refresh(void);
extern s32 func_003B97B0_005E40A0(void);
extern s32 level_custom_gravity_get(void);
extern void level_request_mp(s32, s32);
extern void func_001950F8(s32);
extern s32 func_L01_004300C0(void);
extern void func_L01_00417EB8(void);
extern void func_L01_00353138(s32);
extern s32 func_00381CC0_005E40A0(void);
extern void gui_screen_set_next(s32);

/* Per-frame menu update: in state 0 sets up the selected player's screen from the player count and
 * starts the menu pieces; in state 1 waits for func_003B97B0 to finish; then runs its follow-up
 * calls when func_L01_004300C0 is nonzero. */
void pause_screen_update_mp(s32 arg0) {
    s32 mode = 0;
    s32 sel;
    u8 *o;
    o = hero_local_get(gui_context_index());
    sel = D_001D8458_sda_005E40A0;
    switch (sel) {
    case 0:
        *(s32 *)(*(u8 **)(o + 0x2534) + 0x1CC) = 2;
        sel = *(s32 *)(*(u8 **)(o + 0x2534) + 0x1C4);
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
        pause_list_handle_buttons(arg0, sel);
        mp_option_rows_refresh();
        break;
    case 1:
        if (func_003B97B0_005E40A0() == 0) {
            D_001D8458_sda_005E40A0 = 0;
            if (level_custom_gravity_get() == 1) {
                level_request_mp(-1, 1);
                func_001950F8(8);
            }
        }
        break;
    }
    if (func_L01_004300C0() != 0) {
        func_L01_00417EB8();
        func_L01_00353138(arg0);
        if (D_L39_00242B2C == 0) {
            gui_screen_set_next(func_00381CC0_005E40A0());
        }
    }
}
/* localdecomp:end func_L39_005E40A0 */
