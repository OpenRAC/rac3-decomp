#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_hover_bob`. Constants changed from PAL to NTSC-U: 0.0244346 ->
 * 0.0203622; 0.00977384 -> 0.00814487; 0.0446804 -> 0.0372337.
 */
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L18_00352530 */


extern struct Hero D_001A4BE0_00352530;
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_wobble_rows(void *, void *, void *, f32, f32, f32);

/*
 * Idle hover motion of the rideable vehicle: advances a bob phase and offsets the vehicle by up to
 * 0.02. With pvar +0x3BC set it bobs along z and wobbles its angles (restoring them toward their
 * old values while the hero is riding it); otherwise it bobs along the vector at pvar +0x3C0 from
 * the anchor and wobbles its rotation rows.
 */
void vehicle_hover_bob_us(void *moby) {
    struct Moby *a0 = moby;
    struct VehicleHoverBobVars *s = a0->pvar;
    f32 v[4];
    f32 t;
    f32 w;

    t = angle_add_us(s->phase, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME);
    s->phase = t;
    w = fast_sin_us(t) * 0.02f;
    s->bob = w;
    if (s->unk_3BC != 0) {
        a0->position.z = s->unk_368 + w;
        *(vu0_q *)v = *(vu0_q *)&a0->rotation;
        moby_wobble(a0, s->unk_360, s->unk_364, DEG_TO_RAD(1.5f), 0.0081448704f, DEG_TO_RAD(128.0f) * NTSC_FRAME_TIME);
        if (D_001A4BE0_00352530.state == 0x31 && D_001A4BE0_00352530.vehicle_moby == a0) {
            a0->rotation.x = angle_add_us(a0->rotation.x, v[0]);
            a0->rotation.y = angle_add_us(a0->rotation.y, v[1]);
        }
    } else {
        vec_scale_us(v, &s->unk_3C0, w);
        vec_add_ab(&a0->position, &s->unk_420, v);
        moby_wobble_rows(a0, s->unk_360, s->unk_364, DEG_TO_RAD(1.5f), 0.0081448704f, DEG_TO_RAD(128.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L18_00352530 */
