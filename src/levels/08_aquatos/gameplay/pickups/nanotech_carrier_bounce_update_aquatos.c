#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0034B508 */
#include "vu0.h"
typedef int Q_0034B508 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x20]; vu0_v4 x20; vu0_v4 x30; vu0_v4 x40; } BounceCollResult;
extern BounceCollResult coll_result;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void moby_remove(void *);

/* Updates a falling, bouncing moby that carries another moby along. It moves by the velocity at
   the start of its pvars, bounces off the world at 0.75 of the speed, then applies gravity and
   tumbles. It removes itself once it nearly stops after a bounce, when the carried moby (class
   0x326) is gone, or when it leaves the level bounds. */
void nanotech_carrier_bounce_update_aquatos(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 next_pos;
    s32 hit;
    u8 *carried_moby;

    vec_add_ab(&next_pos, moby + 0x10, pvars);
    hit = coll_line(moby + 0x10, &next_pos, 0, *(void **)(pvars + 0x18), 0);
    if (hit == 0) {
        next_pos.z += 0.3f;
        hit = coll_sphere_push(&next_pos, 0, *(u8 **)(pvars + 0x18), 0.3f);
        next_pos.z -= 0.3f;
    } else {
        *(Q_0034B508 *)&coll_result.x30 = *(Q_0034B508 *)&coll_result.x20;
        coll_result.x30.z += 0.3f;
    }
    if (hit != 0) {
        *(Q_0034B508 *)(moby + 0x10) = *(Q_0034B508 *)&coll_result.x30;
        *(f32 *)(moby + 0x18) -= 0.3f;
        vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)&coll_result.x40);
        vec_scale(pvars, pvars, 0.75f);
        if (vec_length(pvars) < 0.01f) {
            moby_remove(moby);
            return;
        }
    } else {
        *(vu0_v4 *)(moby + 0x10) = next_pos;
    }
    *(f32 *)(pvars + 0x8) -= *(f32 *)(pvars + 0x10);
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x14));
    carried_moby = *(u8 **)(pvars + 0x1C);
    if (carried_moby == 0 || *(s16 *)(carried_moby + 0xAA) != 0x326 || carried_moby[0x20] == 0xFE || carried_moby[0x20] == 0xFD
        || *(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
        || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
        || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        moby_remove(moby);
    } else {
        *(Q_0034B508 *)(carried_moby + 0x10) = *(Q_0034B508 *)(moby + 0x10);
        *(Q_0034B508 *)(*(u8 **)(pvars + 0x1C) + 0xF0) = *(Q_0034B508 *)(moby + 0xF0);
    }
}
/* localdecomp:end func_L08_0034B508 */
