#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00517688 */
extern void gui_context_index(void);
extern void *gui_manager_init();

extern s32 gui_manager_context_index(void *);
extern u8 gui_manager_l01[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiContextIndexManager;


/* Returns the index of the GUI manager's current context (-1 without one), setting the manager
   up first if needed. Declared void: the value is what the last call leaves in the return
   register. */
void gui_context_index(void) {
    GuiContextIndexManager *manager = gui_manager_l01;
    if (manager->unk_04 == 0) {
        manager = gui_manager_init();
    }
    gui_manager_context_index(manager);
}
/* localdecomp:end func_L01_00517688 */

LINKER_REMNANT("asm/levels", func_L01_005176C0);
