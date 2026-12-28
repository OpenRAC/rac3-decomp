#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c4_handle_input.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_0049E228 */
extern s32 menu_1c4_locked_rows_browsable;
extern s32 menu_1c4_selected_row;
__asm__(".extern D_L01_001D94C4, 4");
__asm__(".extern D_L01_001D94C8, 4");
extern struct Menu1c4Rows menu_1c4_rows[];
extern struct Pad *hero_pad;
extern void menu_1c4_activate_row(void *);
extern void *unlock_menu_screen_get(void);
extern void gui_screen_set_next(void *);
extern void gui_screen_set_stopped(void *);

/* Input handling of the menu titled with text 0x1C4: left or L1 and right or R1 step to the
   previous or next row, skipping locked rows unless `menu_1c4_locked_rows_browsable` is set; cross activates the
   row; triangle, select or start goes back. */
void menu_1c4_handle_input(void *screen) {
    s32 searching = 1;
    s32 previous_row = menu_1c4_selected_row;

    if (previous_row >= 0) {
        if (*(unsigned long *)&hero_pad->menu_held & 0x800400000000UL) {
            do {
                menu_1c4_selected_row--;
                if (menu_1c4_selected_row < 0) {
                    menu_1c4_selected_row = previous_row;
                    searching = 0;
                } else if (menu_1c4_rows[menu_1c4_selected_row].flag != 0 || menu_1c4_locked_rows_browsable != 0) {
                    searching = 0;
                }
            } while (searching);
        } else if (*(unsigned long *)&hero_pad->menu_held & 0x200800000000UL) {
            do {
                menu_1c4_selected_row++;
                if (menu_1c4_rows[menu_1c4_selected_row].label_id == 0) {
                    menu_1c4_selected_row = previous_row;
                    searching = 0;
                } else if (menu_1c4_rows[menu_1c4_selected_row].flag != 0 || menu_1c4_locked_rows_browsable != 0) {
                    searching = 0;
                }
            } while (searching);
        } else if (hero_pad->menu_pressed & PAD_CONFIRM) {
            menu_1c4_activate_row(screen);
        }
    }
    if (hero_pad->menu_pressed & 0x910) {
        gui_screen_set_next(unlock_menu_screen_get());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_0049E228 */
