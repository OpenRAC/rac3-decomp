#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L22_0041FCC8 */
typedef struct {
    u8 pad0[0x40];
    s32 x40;
    s32 x44;
} D_002E79B0_t;
extern D_002E79B0_t help_state;

/* Stores a at +0x40 and b + 1 at +0x44 of `help_state` (probably a vertical offset for the
   help message box and how long it applies). */
void help_box_set_y_offset(s32 a, s32 b) {
    help_state.x44 = b + 1;
    help_state.x40 = a;
}
/* localdecomp:end func_L22_0041FCC8 */
