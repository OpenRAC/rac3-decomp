#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } MpGuiManagerRef;

/* localdecomp:start func_L39_006121B0 */
/*
 * gui_slot_release_mp: Releases a GUI slot on the multiplayer menu's manager (see gui_slot_release_mp): hands the
 * page the manager is on to `gui_page_release_slot_mp` with the slot number a. Returns 1 if there was a
 * page, else 0.
 */
extern MpGuiManagerRef mp_gui_manager;
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_release_slot_mp(void *, s32);

s32 gui_slot_release_mp(s32 slot) {
    s32 released;
    void *manager;
    s32 page;

    released = 0;
    if (mp_gui_manager.f4 != 0) {
        manager = &mp_gui_manager;
    } else {
        manager = gui_manager_init(&mp_gui_manager);
    }
    page = gui_manager_current_page(manager);
    if (page != 0) {
        gui_page_release_slot_mp(page, slot);
        released = 1;
    }
    return released;
}
/* localdecomp:end func_L39_006121B0 */
