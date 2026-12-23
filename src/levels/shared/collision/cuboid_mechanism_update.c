#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

/* localdecomp:start func_L03_0039AA48 */
extern f32 cuboid_mechanism_lower_speed;
__asm__(".extern D_L03_001DE354, 4");
extern f32 cuboid_mechanism_lower_accel;
__asm__(".extern D_L03_001DE358, 4");
extern f32 cuboid_mechanism_lowered_z;
__asm__(".extern D_L03_001DE35C, 4");
extern f32 cuboid_mechanism_turn_speed;
__asm__(".extern D_L03_001DE360, 4");
extern f32 cuboid_mechanism_turn_accel;
__asm__(".extern D_L03_001DE364, 4");
extern f32 cuboid_mechanism_turn_angle;
__asm__(".extern D_L03_001DE368, 4");
extern f32 cuboid_mechanism_slide_distance;
__asm__(".extern D_L03_001DE36C, 4");
extern f32 cuboid_mechanism_slide_rate;
__asm__(".extern D_L03_001DE370, 4");

extern void cuboid_mechanism_init(u8 *m);
extern void moby_attachments_place(void *, void *);
extern f32 approach_eased(void *, void *, f32, f32, f32, f32);
extern void moby_set_state(u8 *o, s32 a, s32 b);
extern s32 cuboid_mechanism_hero_inside();
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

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

/* Updates a moving structure that follows the hero's presence in its cuboid: it lowers, turns
   its two attachments, then slides them out, and reverses each step when the hero leaves. */
void cuboid_mechanism_update(u8 *moby) {
    CuboidMechanismVars *pvars;
    f32 extension;
    f32 retraction;

    pvars = *(CuboidMechanismVars **)(moby + 0x68);
    cuboid_mechanism_init(moby);
    moby_attachments_place(moby, pvars);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        approach_eased(moby + 0x18, (u8 *)pvars + 0x500, cuboid_mechanism_lowered_z, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_speed * 0.020000001f);
        if (*(f32 *)(moby + 0x18) <= cuboid_mechanism_lowered_z) {
            moby_set_state(moby, 3, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            return;
        }
        moby_set_state(moby, 8, -1);
        return;
    case 3:
        angle_approach(&pvars->f4B0, (u8 *)pvars + 0x504, 0, cuboid_mechanism_turn_angle * 0.017453292f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_speed * 0.017453292f * 0.020000001f);
        pvars->f4D0 = pvars->f4B0;
        if (pvars->f4B0 == cuboid_mechanism_turn_angle * 0.017453292f) {
            moby_set_state(moby, 4, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            return;
        }
        moby_set_state(moby, 7, -1);
        return;
    case 4:
        pvars->f508 = pvars->f508 + cuboid_mechanism_slide_rate * 1.2f;
        if (1.0f <= pvars->f508) {
            pvars->f508 = 1.0f;
            moby_set_state(moby, 5, -1);
        }
        extension = (1.0f - fast_cos(pvars->f508 * 3.1415927f)) * 0.5f;
        pvars->f4E4 = -cuboid_mechanism_slide_distance * fast_sin(pvars->f4D0) * extension;
        pvars->f4E8 = cuboid_mechanism_slide_distance * fast_cos(pvars->f4D0) * extension;
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            return;
        }
        moby_set_state(moby, 6, -1);
        return;
    case 5:
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            return;
        }
        moby_set_state(moby, 6, -1);
        return;
    case 6:
        pvars->f508 = pvars->f508 - cuboid_mechanism_slide_rate * 1.2f;
        if (pvars->f508 <= 0.0f) {
            pvars->f508 = 0.0f;
            moby_set_state(moby, 7, -1);
        }
        retraction = (1.0f - fast_cos(pvars->f508 * 3.1415927f)) * 0.5f;
        pvars->f4E4 = -cuboid_mechanism_slide_distance * fast_sin(pvars->f4D0) * retraction;
        pvars->f4E8 = cuboid_mechanism_slide_distance * fast_cos(pvars->f4D0) * retraction;
        if (cuboid_mechanism_hero_inside(moby) == 0) {
            return;
        }
        moby_set_state(moby, 4, -1);
        return;
    case 7:
        angle_approach(&pvars->f4B0, (u8 *)pvars + 0x504, 0, 0.0f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_speed * 0.017453292f * 0.020000001f);
        pvars->f4D0 = pvars->f4B0;
        if (pvars->f4B0 == 0.0f) {
            moby_set_state(moby, 8, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) == 0) {
            return;
        }
        moby_set_state(moby, 3, -1);
        return;
    case 8:
        approach_eased(moby + 0x18, (u8 *)pvars + 0x500, pvars->f4FC, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_speed * 0.020000001f);
        if (pvars->f4FC <= *(f32 *)(moby + 0x18)) {
            moby_set_state(moby, 1, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        return;
    }
}
/* localdecomp:end func_L03_0039AA48 */

/* localdecomp:start func_L03_0039AE90 */
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void attachment_set_extra(void *, s32, s32, void *, s32);
extern void moby_set_state(u8 *o, s32 a, s32 b);

/* First-frame set-up of the structure: saves its height, places its attachments, links those of
   classes 0x191F and 0x1920 to their transform slots and goes to state 1. */
void cuboid_mechanism_init(u8 *moby) {
    u8 *pvars;
    s32 i;
    if (moby[0x20] != 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x4FC) = *(f32 *)(moby + 0x18);
    *(s32 *)(pvars + 0x500) = 0;
    moby_build_attachment_transforms(moby, pvars, 0xF, *(s32 *)(pvars + 0x4F0), *(s32 *)(pvars + 0x4F4), -1, 7, 0);
    for (i = 0; i < 15; i++) {
        u8 *link = (u8 *)((s32)pvars + i * 0x50);
        if (link[0x4C] == 0) {
            u8 *other = (u8 *)moby_array + (*(s16 *)(link + 0x48) << 8);
            if (*(s16 *)(other + 0xAA) == 0x191F) {
                attachment_set_extra(pvars, 0, *(s16 *)(link + 0x48), pvars + 0x4B0, 0);
            }
            if (*(s16 *)(other + 0xAA) == 0x1920) {
                attachment_set_extra(pvars, 0, *(s16 *)(link + 0x48), pvars + 0x4D0, 0);
            }
        }
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L03_0039AE90 */

/* localdecomp:start func_L03_0039AFB0 */
typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_003998B0;

extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);

/* Returns whether the hero is inside the cuboid numbered at pvars +0x4F8; 0 when there is none. */
s32 cuboid_mechanism_hero_inside(Moby_003998B0 *moby) {
    s32 inside;
    s32 cuboid = *(s32 *)(moby->w68 + 1272);
    if (cuboid == -1) {
        inside = 0;
    } else {
        inside = point_in_cuboid(hero_position, cuboid, 0) != 0;
    }
    return inside;
}
/* localdecomp:end func_L03_0039AFB0 */
