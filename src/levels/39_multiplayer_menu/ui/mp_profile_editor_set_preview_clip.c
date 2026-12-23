#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B7E90 */
__asm__(".extern D_L39_0024D25C, 16");
extern s32 mp_preview_clip_pending;
extern s32 D_001DDBDC_sda;
extern s32 D_001DDBE0_sda;
extern s32 D_001DDBE4_sda;
extern s32 D_001DDBE8_sda;

/* mp_profile_editor_set_preview_clip: (enabled, left, right, top, bottom) Save the clipping
 * bounds to apply once before drawing the preview. */
void mp_profile_editor_set_preview_clip(s32 enabled, s32 left, s32 right, s32 top, s32 bottom) {
    mp_preview_clip_pending = enabled;
    D_001DDBDC_sda = left;
    D_001DDBE0_sda = right;
    D_001DDBE4_sda = top;
    D_001DDBE8_sda = bottom;
}
/* localdecomp:end func_L39_006B7E90 */
