#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00515DE0 */
/* Returns the GUI manager's current context index, or -1 when the manager has no data. */
s32 gui_manager_context_index(u8 *manager) {
    u8 *data = *(u8 **)(manager + 4);
    if (data != 0) {
        return *(s32 *)(data + 20);
    }
    return -1;
}
/* localdecomp:end func_L01_00515DE0 */
