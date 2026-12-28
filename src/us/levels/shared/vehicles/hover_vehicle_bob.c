#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L39_00544C08 */
#include "vu0.h"

extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_wobble_rows(void *, void *, void *, f32, f32, f32);

/* Makes a vehicle hover: bobs it on a sine wave and adds a slight wobble to its angles. */
void hover_vehicle_bob_us(struct Moby *a0) {
    struct HoverVehicle3Vars *s = a0->pvar;
    f32 t;

    s->unk_358 = angle_add_us(s->unk_358, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME);
    t = fast_sin_us(s->unk_358) * 0.02f;
    s->bob = t;
    if (s->unk_3BC != 0) {
        vu0_v4 old;
        a0->position.z = s->position_z + t;
        old = a0->rotation;
        moby_wobble(a0, s->unk_360, s->unk_364, DEG_TO_RAD(1.5f), 0.008144870400428772f, DEG_TO_RAD(128.0f) * NTSC_FRAME_TIME);
        if (((struct HoverVehicleBobVehicle *)s->vehicle)->unk_2D8 != 0) {
            a0->rotation.x = angle_add_us(a0->rotation.x, old.x);
            a0->rotation.y = angle_add_us(a0->rotation.y, old.y);
        }
    } else {
        vu0_v4 tmp;
        vu0_q qa, qb;
        vec_scale_us(&tmp, &s->unk_3C0, t);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(s->unk_420));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(a0->position) : "j"(qa));
        moby_wobble_rows(a0, s->unk_360, s->unk_364, DEG_TO_RAD(1.5f), 0.008144870400428772f, DEG_TO_RAD(128.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L39_00544C08 */
