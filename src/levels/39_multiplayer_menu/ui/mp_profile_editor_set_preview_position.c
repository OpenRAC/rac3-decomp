#include "common.h"
#include "names/levels/level_39.h"
#include "vu0.h"

/* localdecomp:start func_L39_006B7E68 */

extern vu0_v4 D_001DDBC0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DDBC0_sda, 8");

/* Copy the model position for the next skin preview. */
void mp_profile_editor_set_preview_position(vu0_v4 *position) {
    vu0_v4 point;
    point = *position;
    D_001DDBC0_sda = point;
}
/* localdecomp:end func_L39_006B7E68 */
