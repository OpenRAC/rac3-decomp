#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/variants/levels/14_koros/enemies/koros_carrier_slide.h"
#include "pvars/koros.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L14_0035C810.c, which this file was cut from */
extern s32 koros_carrier_slide(struct Moby *, struct KorosCarrierSlideVars *);
extern f32 koros_carrier_slide_distance;

/* localdecomp:start func_L14_0035CA60 */
#include "vu0.h"
__asm__(".extern D_L14_001DD6BC, 4");
__asm__(".extern D_L14_001DD6B8, 4");
__asm__(".extern D_L14_001DD6C0, 4");
__asm__(".extern D_L14_001DD6C8, 4");
__asm__(".extern D_L14_001DD6C4, 4");
__asm__(".extern D_L14_001DD6CC_0035CA60, 4");
extern f32 koros_carrier_slide_acceleration;
extern f32 koros_carrier_slide_max_speed;
extern f32 koros_carrier_rise_height;
extern f32 koros_carrier_tilt_angle;
extern f32 koros_carrier_arrive_tolerance;
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void vec_scale(f32 *, void *, f32);

/* Eases the carrier's travel towards its target distance and places it that far along its
   forward axis from home, adding rise and tilt in proportion. Returns 1 once it has arrived. */
s32 koros_carrier_slide(struct Moby *moby, struct KorosCarrierSlideVars *pvars) {
    struct Moby *carrier = moby;
    f32 fraction;
    approach_eased(&pvars->scale, pvars->vel, pvars->target, koros_carrier_slide_acceleration, koros_carrier_slide_acceleration, koros_carrier_slide_max_speed);
    vec_scale(&moby->position.x, &moby->matrix[1], pvars->scale);
    vec_add_ab(&moby->position, &moby->position, &pvars->unk_30);
    fraction = fabs_asm(pvars->scale) / koros_carrier_slide_distance;
    carrier->position.z += fraction * koros_carrier_rise_height;
    carrier->rotation.x = fraction * koros_carrier_tilt_angle;
    if (fabs_asm(pvars->target - pvars->scale) < koros_carrier_arrive_tolerance) {
        pvars->scale = pvars->target;
        vec_scale(&moby->position.x, &moby->matrix[1], pvars->scale);
        vec_add_ab(&moby->position, &moby->position, &pvars->unk_30);
        fraction = fabs_asm(pvars->scale) / koros_carrier_slide_distance;
        carrier->position.z += fraction * koros_carrier_rise_height;
        carrier->rotation.x = fraction * koros_carrier_tilt_angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_0035CA60 */
