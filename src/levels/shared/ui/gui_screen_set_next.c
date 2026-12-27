#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00517748 */
extern s32 gui_screen_set_next();
extern s32 gui_manager_current_page(void *);
extern void *gui_manager_init();
extern s32 gui_manager_current_page();

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} GuiManager;
extern GuiManager gui_manager_l01;
extern s32 gui_page_set_next_screen();
/* Queues a screen to run next in the place currently being run on the GUI manager's page.
   Returns 1 when queued, else 0. */
s32 gui_screen_set_next(s32 screen) {
    GuiManager *manager;
    s32 result = 0;
    s32 page;
    if (gui_manager_l01.unk_04) manager = &gui_manager_l01;
    else manager = gui_manager_init(&gui_manager_l01);
    page = gui_manager_current_page(manager);
    if (page) result = gui_page_set_next_screen(page, screen);
    return result;
}
/* localdecomp:end func_L01_00517748 */

LINKER_REMNANT("asm/levels", func_L01_005177B8);
