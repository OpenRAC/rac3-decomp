#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_0039AA48 (src/levels/shared/L03_0039AA48.c). */
#include "common.h"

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

extern void cuboid_mechanism_init(u8 *m);
extern void moby_attachments_place(void *, void *);
extern f32 func_003BEC60(void *, void *, f32, f32, f32, f32);
extern void moby_set_state(u8 *o, s32 a, s32 b);
extern s32 cuboid_mechanism_hero_inside();
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);

typedef struct CuboidMechanismVars {
    u8 p0[0x4B0];
    f32 f4B0;
    u8 p4B4[0x1C];
    f32 f4D0;
    u8 p4D4[0x10];
    f32 f4E4;
    f32 f4E8;
    u8 p4EC[0x10];
    f32 f4FC;
    u8 p500[8];
    f32 f508;
} CuboidMechanismVars;

void cuboid_mechanism_update_us(u8 *o) {
    CuboidMechanismVars *t;
    f32 s;
    f32 w;

    t = *(CuboidMechanismVars **)(o + 0x68);
    cuboid_mechanism_init(o);
    moby_attachments_place(o, t);
    switch (o[0x20]) {
    case 1:
        break;
    case 2:
        func_003BEC60(o + 0x18, (u8 *)t + 0x500, cuboid_mechanism_lowered_z_us, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_speed_us * 0.0166666675f);
        if (*(f32 *)(o + 0x18) <= cuboid_mechanism_lowered_z_us) {
            moby_set_state(o, 3, -1);
        }
        if (cuboid_mechanism_hero_inside(o) != 0) {
            return;
        }
        moby_set_state(o, 8, -1);
        return;
    case 3:
        angle_approach(&t->f4B0, (u8 *)t + 0x504, 0, cuboid_mechanism_turn_angle_us * 0.017453292f, cuboid_mechanism_turn_accel_us * 0.017453292f * 0.000277777785f, cuboid_mechanism_turn_accel_us * 0.017453292f * 0.000277777785f, cuboid_mechanism_turn_speed_us * 0.017453292f * 0.0166666675f);
        t->f4D0 = t->f4B0;
        if (t->f4B0 == cuboid_mechanism_turn_angle_us * 0.017453292f) {
            moby_set_state(o, 4, -1);
        }
        if (cuboid_mechanism_hero_inside(o) != 0) {
            return;
        }
        moby_set_state(o, 7, -1);
        return;
    case 4:
        t->f508 = t->f508 + cuboid_mechanism_slide_rate_us;
        if (1.0f <= t->f508) {
            t->f508 = 1.0f;
            moby_set_state(o, 5, -1);
        }
        s = (1.0f - func_00388960(t->f508 * 3.1415927f)) * 0.5f;
        t->f4E4 = -cuboid_mechanism_slide_distance_us * func_00388978(t->f4D0) * s;
        t->f4E8 = cuboid_mechanism_slide_distance_us * func_00388960(t->f4D0) * s;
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
        t->f508 = t->f508 - cuboid_mechanism_slide_rate_us;
        if (t->f508 <= 0.0f) {
            t->f508 = 0.0f;
            moby_set_state(o, 7, -1);
        }
        w = (1.0f - func_00388960(t->f508 * 3.1415927f)) * 0.5f;
        t->f4E4 = -cuboid_mechanism_slide_distance_us * func_00388978(t->f4D0) * w;
        t->f4E8 = cuboid_mechanism_slide_distance_us * func_00388960(t->f4D0) * w;
        if (cuboid_mechanism_hero_inside(o) == 0) {
            return;
        }
        moby_set_state(o, 4, -1);
        return;
    case 7:
        angle_approach(&t->f4B0, (u8 *)t + 0x504, 0, 0.0f, cuboid_mechanism_turn_accel_us * 0.017453292f * 0.000277777785f, cuboid_mechanism_turn_accel_us * 0.017453292f * 0.000277777785f, cuboid_mechanism_turn_speed_us * 0.017453292f * 0.0166666675f);
        t->f4D0 = t->f4B0;
        if (t->f4B0 == 0.0f) {
            moby_set_state(o, 8, -1);
        }
        if (cuboid_mechanism_hero_inside(o) == 0) {
            return;
        }
        moby_set_state(o, 3, -1);
        return;
    case 8:
        func_003BEC60(o + 0x18, (u8 *)t + 0x500, t->f4FC, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_accel_us * 0.000277777785f, cuboid_mechanism_lower_speed_us * 0.0166666675f);
        if (t->f4FC <= *(f32 *)(o + 0x18)) {
            moby_set_state(o, 1, -1);
        }
        if (cuboid_mechanism_hero_inside(o) != 0) {
            moby_set_state(o, 2, -1);
        }
        return;
    }
}
/* localdecomp:end func_L03_00399368 */
