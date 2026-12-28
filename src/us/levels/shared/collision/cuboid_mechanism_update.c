#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/collision_types.h"

/* localdecomp:start func_L03_00399368 */
extern f32 cuboid_mechanism_lower_speed_us;
__asm__(".extern D_L03_001DE394, 4");
extern f32 cuboid_mechanism_lower_accel_us;
__asm__(".extern D_L03_001DE398, 4");
extern f32 cuboid_mechanism_lowered_z_us;
__asm__(".extern D_L03_001DE39C, 4");
extern f32 cuboid_mechanism_turn_speed_us;
__asm__(".extern D_L03_001DE3A0, 4");
extern f32 cuboid_mechanism_turn_accel_us;
__asm__(".extern D_L03_001DE3A4, 4");
extern f32 cuboid_mechanism_turn_angle_us;
__asm__(".extern D_L03_001DE3A8, 4");
extern f32 cuboid_mechanism_slide_distance_us;
__asm__(".extern D_L03_001DE3AC, 4");
extern f32 cuboid_mechanism_slide_rate_us;
__asm__(".extern D_L03_001DE3B0, 4");

extern void cuboid_mechanism_init(struct Moby *m);
extern void moby_attachments_place(void *, void *);
extern f32 approach_eased_us(void *, void *, f32, f32, f32, f32);
extern void moby_set_state(struct Moby *o, s32 a, s32 b);
extern s32 cuboid_mechanism_hero_inside();
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);


/* Updates a moving structure that follows the hero's presence in its cuboid: it lowers, turns its
   two attachments, then slides them out, and reverses each step when the hero leaves. */
void cuboid_mechanism_update_us(struct Moby *o) {
    struct CuboidMechanismVars *t;
    f32 s;
    f32 w;

    t = o->pvar;
    cuboid_mechanism_init(o);
    moby_attachments_place(o, t);
    switch (o->state) {
    case 1:
        break;
    case 2:
        approach_eased_us(&o->position.z, &t->unk_500, cuboid_mechanism_lowered_z_us, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_speed_us * NTSC_FRAME_TIME);
        if (o->position.z <= cuboid_mechanism_lowered_z_us) {
            moby_set_state(o, 3, -1);
        }
        if (cuboid_mechanism_hero_inside(o) != 0) {
            return;
        }
        moby_set_state(o, 8, -1);
        return;
    case 3:
        angle_approach(&t->extra_4B0, t->unk_504, 0, cuboid_mechanism_turn_angle_us * DEG_TO_RAD(1.0f), cuboid_mechanism_turn_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f, cuboid_mechanism_turn_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f, cuboid_mechanism_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        t->extra_4D0 = t->extra_4B0;
        if (t->extra_4B0 == cuboid_mechanism_turn_angle_us * DEG_TO_RAD(1.0f)) {
            moby_set_state(o, 4, -1);
        }
        if (cuboid_mechanism_hero_inside(o) != 0) {
            return;
        }
        moby_set_state(o, 7, -1);
        return;
    case 4:
        t->unk_508 = t->unk_508 + cuboid_mechanism_slide_rate_us;
        if (1.0f <= t->unk_508) {
            t->unk_508 = 1.0f;
            moby_set_state(o, 5, -1);
        }
        s = (1.0f - fast_cos_us(t->unk_508 * 3.1415927f)) * 0.5f;
        t->unk_4E4 = -cuboid_mechanism_slide_distance_us * fast_sin_us(t->extra_4D0) * s;
        t->unk_4E8 = cuboid_mechanism_slide_distance_us * fast_cos_us(t->extra_4D0) * s;
        if (cuboid_mechanism_hero_inside(o) != 0) {
            return;
        }
        moby_set_state(o, 6, -1);
        return;
    case 5:
        if (cuboid_mechanism_hero_inside(o) != 0) {
            return;
        }
        moby_set_state(o, 6, -1);
        return;
    case 6:
        t->unk_508 = t->unk_508 - cuboid_mechanism_slide_rate_us;
        if (t->unk_508 <= 0.0f) {
            t->unk_508 = 0.0f;
            moby_set_state(o, 7, -1);
        }
        w = (1.0f - fast_cos_us(t->unk_508 * 3.1415927f)) * 0.5f;
        t->unk_4E4 = -cuboid_mechanism_slide_distance_us * fast_sin_us(t->extra_4D0) * w;
        t->unk_4E8 = cuboid_mechanism_slide_distance_us * fast_cos_us(t->extra_4D0) * w;
        if (cuboid_mechanism_hero_inside(o) == 0) {
            return;
        }
        moby_set_state(o, 4, -1);
        return;
    case 7:
        angle_approach(&t->extra_4B0, t->unk_504, 0, 0.0f, cuboid_mechanism_turn_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f, cuboid_mechanism_turn_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f, cuboid_mechanism_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        t->extra_4D0 = t->extra_4B0;
        if (t->extra_4B0 == 0.0f) {
            moby_set_state(o, 8, -1);
        }
        if (cuboid_mechanism_hero_inside(o) == 0) {
            return;
        }
        moby_set_state(o, 3, -1);
        return;
    case 8:
        approach_eased_us(&o->position.z, &t->unk_500, t->unk_4FC, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_speed_us * NTSC_FRAME_TIME);
        if (t->unk_4FC <= o->position.z) {
            moby_set_state(o, 1, -1);
        }
        if (cuboid_mechanism_hero_inside(o) != 0) {
            moby_set_state(o, 2, -1);
        }
        return;
    }
}
/* localdecomp:end func_L03_00399368 */
