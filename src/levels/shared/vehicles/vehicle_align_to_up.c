#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L18_003514B8 */
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
/* Rebuilds the vehicle's orientation from its new up direction (pvars 0x3C0), keeping the other
   two axes at right angles to it. */
void vehicle_align_to_up(struct Moby *moby) {
    struct VehicleAlignToUpVars *pvars = moby->pvar;
    pvars->unk_2F0 = pvars->unk_3C0;
    vec3_cross(&pvars->unk_2E0, &pvars->unk_2F0, pvars->unk_2D0);
    vec_set_length(&pvars->unk_2E0, &pvars->unk_2E0, 1.0f);
    vec3_cross(pvars->unk_2D0, &pvars->unk_2E0, &pvars->unk_2F0);
    pvars->unk_2DC = 0;
    *(s32 *)&pvars->unk_2E0.w = 0;
    *(s32 *)&pvars->unk_2F0.w = 0;
}
/* localdecomp:end func_L18_003514B8 */
