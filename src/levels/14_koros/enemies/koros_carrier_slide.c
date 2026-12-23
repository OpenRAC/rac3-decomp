#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/variants/levels/14_koros/enemies/koros_carrier_slide.h"
#include "vu0.h"

/* declared by functions of L14_0035C810.c, which this file was cut from */
extern s32 koros_carrier_slide(u8 *, u8 *);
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
extern f32 koros_carrier_slide_distance;
extern f32 koros_carrier_rise_height;
extern f32 koros_carrier_tilt_angle;
extern f32 koros_carrier_arrive_tolerance;
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void vec_scale(f32 *, void *, f32);
typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    f32 z;
    f32 x1C;
    u8 pad20[0xF0 - 0x20];
    f32 rot_x;
} KorosCarrierMoby;

/* Eases the carrier's travel towards its target distance and places it that far along its
   forward axis from home, adding rise and tilt in proportion. Returns 1 once it has arrived. */
s32 koros_carrier_slide(u8 *moby, u8 *pvars) {
    KorosCarrierMoby *carrier = (KorosCarrierMoby *)moby;
    f32 fraction;
    approach_eased((f32 *)(pvars + 0x14), pvars + 0xC, *(f32 *)(pvars + 0x10), koros_carrier_slide_acceleration, koros_carrier_slide_acceleration, koros_carrier_slide_max_speed);
    vec_scale((f32 *)(moby + 0x10), moby + 0xD0, *(f32 *)(pvars + 0x14));
    vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x30);
    fraction = fabs_asm(*(f32 *)(pvars + 0x14)) / koros_carrier_slide_distance;
    carrier->z += fraction * koros_carrier_rise_height;
    carrier->rot_x = fraction * koros_carrier_tilt_angle;
    if (fabs_asm(*(f32 *)(pvars + 0x10) - *(f32 *)(pvars + 0x14)) < koros_carrier_arrive_tolerance) {
        *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x10);
        vec_scale((f32 *)(moby + 0x10), moby + 0xD0, *(f32 *)(pvars + 0x14));
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x30);
        fraction = fabs_asm(*(f32 *)(pvars + 0x14)) / koros_carrier_slide_distance;
        carrier->z += fraction * koros_carrier_rise_height;
        carrier->rot_x = fraction * koros_carrier_tilt_angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_0035CA60 */
