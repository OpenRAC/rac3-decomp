#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `moby_counter_spin_update`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
/* localdecomp:start func_L01_0033CBC8 */
extern f32 counter_spin_rate_degrees_us;
extern f32 rand_angle_us(void);
extern f32 angle_add_us(f32, f32);
extern void quat_from_axis_rotation_us(u8 *, s32, f32);
extern void joint_layer_hook(struct Moby *, s32, struct MobyCounterSpinVars *);

/* Spins a moby about its vertical axis at a rate set in degrees per second, while turning one of
   its joints the opposite way at twice that rate. */
void moby_counter_spin_update_us(struct Moby *a) {
    struct MobyCounterSpinVars *s = a->pvar;
    f32 f;

    switch (a->state) {
    case 0:
        a->state = 1;
        a->metal_dist = 0x20;
        s->layer.rotation.x = rand_angle_us();
        joint_layer_hook(a, 1, s);
        break;
    case 1:
        f = counter_spin_rate_degrees_us * 0.01745329238474369f * 0.0166666675f;
        a->rotation.z = angle_add_us(a->rotation.z, f);
        s->layer.rotation.x = angle_add_us(s->layer.rotation.x, f * -2.0f);
        quat_from_axis_rotation_us(&s->layer.layer.transform, 2, s->layer.rotation.x);
        break;
    }
}
/* localdecomp:end func_L01_0033CBC8 */
