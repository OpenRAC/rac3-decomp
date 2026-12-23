#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00515C78 */
typedef struct {
    u8 pad[80];
    s32 callbacks[4];
    s32 count;
} GuiManagerCallbacks;

/* Appends a callback to the GUI manager's list of at most four. Returns 0 when the list is full. */
s32 gui_manager_add_callback(GuiManagerCallbacks **manager, s32 callback) {
    GuiManagerCallbacks *data = manager[1];
    if (data->count >= 4) {
        return 0;
    }
    data->callbacks[data->count] = callback;
    manager[1]->count++;
    return 1;
}
/* localdecomp:end func_L01_00515C78 */

LINKER_REMNANT("asm/levels", func_L01_00515CB8);
