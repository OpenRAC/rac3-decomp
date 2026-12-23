#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct { s32 a; s32 b; } GuiManagerView;

/* localdecomp:start func_L01_00517830 */
extern GuiManagerView gui_manager_l01[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_close_screen(void *, s32);

/* Cancels the given screen place on the GUI manager's current page (flags it and drops its
   queued screen). Returns 1 when that place had a screen and was not already flagged. */
s32 gui_screen_cancel(s32 place) {
    GuiManagerView *manager;
    s32 result = 0;
    s32 page;
    if (gui_manager_l01[0].b) manager = gui_manager_l01;
    else manager = gui_manager_init(gui_manager_l01);
    page = gui_manager_current_page(manager);
    if (page) result = gui_page_close_screen((void *)page, place);
    return result;
}
/* localdecomp:end func_L01_00517830 */

/* localdecomp:start func_L01_005178A0 */
extern GuiManagerView gui_manager_l01[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_current_place(s32);
/* Writes to place_out the screen place currently being run on the GUI manager's page. Returns 1
   when there is a page, else 0 and it is untouched. */
s32 gui_screen_get_place(s32 *place_out) {
    GuiManagerView *manager = gui_manager_l01;
    s32 page;
    s32 result = 0;
    { GuiManagerView *t; if (manager->b != 0) t = manager; else t = gui_manager_init(manager); page = gui_manager_current_page(t); }
    if (page) { result = 1; *place_out = gui_page_current_place(page); }
    return result;
}
/* localdecomp:end func_L01_005178A0 */

LINKER_REMNANT("asm/levels", func_L01_00517910);

/* localdecomp:start func_L01_00517918 */
extern GuiManagerView gui_manager_l01[];
extern s32 gui_slot_release();
extern s32 gui_manager_current_page(void *);
extern void *gui_manager_init();
extern s32 gui_manager_current_page();

typedef struct { s32 a; s32 b; } S_3E3040;
extern void gui_page_release_root(void *, s32);
/* Releases the reference held in a GUI slot (below 35) and runs the manager's cleanup passes.
   Returns 1 when the manager's page exists. */
s32 gui_slot_release(s32 slot) {
    S_3E3040 *manager = ((S_3E3040 *)&gui_manager_l01);
    void *page;
    s32 result = 0;
    { S_3E3040 *t; if (manager->b != 0) t = manager; else t = gui_manager_init(); page = gui_manager_current_page(t); }
    if (page) { gui_page_release_root(page, slot); result = 1; }
    return result;
}
/* localdecomp:end func_L01_00517918 */
