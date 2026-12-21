#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_update_geometry_projection(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 func_0029ECD0(void *, s32, void *, s32, f32);
extern void func_0029E078(u8 *, s32, s32 *, u8 *);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_0029D3C8);
ASM_FUNC("asm/mp_core/handwritten", func_0029E078);
ASM_FUNC("asm/mp_core/handwritten", func_0029E1E0);
ASM_FUNC("asm/mp_core/handwritten", func_0029EC28);
ASM_FUNC("asm/mp_core/handwritten", func_0029ECD0);
LINKER_REMNANT("asm/mp_core/remnants", func_0029F600);
/* localdecomp:start mp_update_geometry_projection */
extern f32 mp_geometry_distances[];
extern s32 mp_geometry_fixed_distances[];
extern f32 mp_geometry_projection_scale[];
extern f32 mp_geometry_projection_coefficients[];
extern void func_00280158(void *, s32);

/* Port of frontbin's func_003CEDF8 (the projection setup). */
/* mp_update_geometry_projection: Convert three geometry distance thresholds to fixed point and
   build projection coefficients for the two intervals. Both geometry setup and changes to the
   view call this. */
void mp_update_geometry_projection(void)
{
    f32 *distances = mp_geometry_distances;
    f32 projectionScale = mp_geometry_projection_scale[0];
    f32 farDistance, farRatio, middleDistance, nearDistance, inverseFarSpan, inverseNearSpan;
    middleDistance = distances[1] * projectionScale;
    farDistance = distances[0] * projectionScale;
    inverseFarSpan = 1.0f / (farDistance - middleDistance);
    farRatio = farDistance * inverseFarSpan;
    mp_geometry_fixed_distances[0] = (s32)(distances[0] * 1024.0f);
    mp_geometry_fixed_distances[1] = (s32)(distances[1] * 1024.0f);
    nearDistance = distances[2] * projectionScale;
    mp_geometry_fixed_distances[2] = (s32)(distances[2] * 1024.0f);
    inverseNearSpan = 1.0f / (middleDistance - nearDistance);
    func_00280158(mp_geometry_projection_coefficients, 0x40);
    mp_geometry_projection_coefficients[13] = middleDistance * inverseNearSpan;
    mp_geometry_projection_coefficients[3] = farDistance;
    mp_geometry_projection_coefficients[9] = farRatio;
    mp_geometry_projection_coefficients[0] = inverseFarSpan * 0.5f;
    mp_geometry_projection_coefficients[1] = -inverseFarSpan;
    mp_geometry_projection_coefficients[8] = middleDistance * inverseFarSpan * -0.5f;
    mp_geometry_projection_coefficients[4] = inverseNearSpan * 0.5f;
    mp_geometry_projection_coefficients[7] = middleDistance;
    mp_geometry_projection_coefficients[5] = -inverseNearSpan;
    mp_geometry_projection_coefficients[12] = nearDistance * inverseNearSpan * -0.5f;
}
/* localdecomp:end mp_update_geometry_projection */
LINKER_REMNANT("asm/mp_core/remnants", func_0029F8C8);
