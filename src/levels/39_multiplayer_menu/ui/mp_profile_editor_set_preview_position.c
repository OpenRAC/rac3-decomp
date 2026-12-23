#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B7E68 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) ProfileEditorVec4;

extern ProfileEditorVec4 D_001DDBC0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DDBC0_sda, 8");

/* mp_profile_editor_set_preview_position: (position) Copy the model position for the next skin
 * preview. */
void mp_profile_editor_set_preview_position(ProfileEditorVec4 *position) {
    ProfileEditorVec4 point;
    point = *position;
    D_001DDBC0_sda = point;
}
/* localdecomp:end func_L39_006B7E68 */
