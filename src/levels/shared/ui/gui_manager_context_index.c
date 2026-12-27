#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} GuiManagerContextIndexData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 *unk_04;
} GuiManagerContextIndexManager;



/* localdecomp:start func_L01_00515DE0 */
/* Returns the GUI manager's current context index, or -1 when the manager has no data. */
s32 gui_manager_context_index(GuiManagerContextIndexManager *manager) {
    GuiManagerContextIndexData *data = manager->unk_04;
    if (data != 0) {
        return data->unk_14;
    }
    return -1;
}
/* localdecomp:end func_L01_00515DE0 */
