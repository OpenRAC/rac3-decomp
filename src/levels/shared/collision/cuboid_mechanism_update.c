#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/collision_types.h"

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

extern void cuboid_mechanism_init(struct Moby *m);
extern void moby_attachments_place(void *, void *);
extern f32 approach_eased(void *, void *, f32, f32, f32, f32);
extern void moby_set_state(struct Moby *o, s32 a, s32 b);
extern s32 cuboid_mechanism_hero_inside();
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);


/* Updates a moving structure that follows the hero's presence in its cuboid: it lowers, turns
   its two attachments, then slides them out, and reverses each step when the hero leaves. */
void cuboid_mechanism_update(struct Moby *moby) {
    struct CuboidMechanismVars *pvars;
    f32 extension;
    f32 retraction;

    pvars = moby->pvar;
    cuboid_mechanism_init(moby);
    moby_attachments_place(moby, pvars);
    switch (moby->state) {
    case 1:
        break;
    case 2:
        approach_eased(&moby->position.z, &pvars->unk_500, cuboid_mechanism_lowered_z, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_speed * 0.020000001f);
        if (moby->position.z <= cuboid_mechanism_lowered_z) {
            moby_set_state(moby, 3, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            return;
        }
        moby_set_state(moby, 8, -1);
        return;
    case 3:
        angle_approach(&pvars->extra_4B0, pvars->unk_504, 0, cuboid_mechanism_turn_angle * 0.017453292f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_speed * 0.017453292f * 0.020000001f);
        pvars->extra_4D0 = pvars->extra_4B0;
        if (pvars->extra_4B0 == cuboid_mechanism_turn_angle * 0.017453292f) {
            moby_set_state(moby, 4, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) != 0) {
            return;
        }
        moby_set_state(moby, 7, -1);
        return;
    case 4:
        pvars->unk_508 = pvars->unk_508 + cuboid_mechanism_slide_rate * 1.2f;
        if (1.0f <= pvars->unk_508) {
            pvars->unk_508 = 1.0f;
            moby_set_state(moby, 5, -1);
        }
        extension = (1.0f - fast_cos(pvars->unk_508 * 3.1415927f)) * 0.5f;
        pvars->unk_4E4 = -cuboid_mechanism_slide_distance * fast_sin(pvars->extra_4D0) * extension;
        pvars->unk_4E8 = cuboid_mechanism_slide_distance * fast_cos(pvars->extra_4D0) * extension;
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
        pvars->unk_508 = pvars->unk_508 - cuboid_mechanism_slide_rate * 1.2f;
        if (pvars->unk_508 <= 0.0f) {
            pvars->unk_508 = 0.0f;
            moby_set_state(moby, 7, -1);
        }
        retraction = (1.0f - fast_cos(pvars->unk_508 * 3.1415927f)) * 0.5f;
        pvars->unk_4E4 = -cuboid_mechanism_slide_distance * fast_sin(pvars->extra_4D0) * retraction;
        pvars->unk_4E8 = cuboid_mechanism_slide_distance * fast_cos(pvars->extra_4D0) * retraction;
        if (cuboid_mechanism_hero_inside(moby) == 0) {
            return;
        }
        moby_set_state(moby, 4, -1);
        return;
    case 7:
        angle_approach(&pvars->extra_4B0, pvars->unk_504, 0, 0.0f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_accel * 0.017453292f * 0.00040000002f, cuboid_mechanism_turn_speed * 0.017453292f * 0.020000001f);
        pvars->extra_4D0 = pvars->extra_4B0;
        if (pvars->extra_4B0 == 0.0f) {
            moby_set_state(moby, 8, -1);
        }
        if (cuboid_mechanism_hero_inside(moby) == 0) {
            return;
        }
        moby_set_state(moby, 3, -1);
        return;
    case 8:
        approach_eased(&moby->position.z, &pvars->unk_500, pvars->unk_4FC, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_accel * 0.00040000002f, cuboid_mechanism_lower_speed * 0.020000001f);
        if (pvars->unk_4FC <= moby->position.z) {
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

/* First-frame set-up of the structure: saves its height, places its attachments, links those of
   classes 0x191F and 0x1920 to their transform slots and goes to state 1. */
void cuboid_mechanism_init(struct Moby *moby) {
    struct CuboidMechanismVars *pvars;
    s32 i;
    if (moby->state != 0) {
        return;
    }
    pvars = moby->pvar;
    pvars->unk_4FC = moby->position.z;
    pvars->unk_500 = 0;
    moby_build_attachment_transforms(moby, pvars, 0xF, pvars->moby_group, pvars->tie_group, -1, 7, 0);
    for (i = 0; i < 15; i++) {
        struct CuboidMechanismLink *link = ((s32)pvars + i * 0x50);
        if (link->unk_4C == 0) {
            struct Moby *other = (u8 *)moby_array + (link->moby_index << 8);
            if (other->oclass == 0x191F) {
                attachment_set_extra(pvars, 0, link->moby_index, &pvars->extra_4B0, 0);
            }
            if (other->oclass == 0x1920) {
                attachment_set_extra(pvars, 0, link->moby_index, &pvars->extra_4D0, 0);
            }
        }
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L03_0039AE90 */

/* localdecomp:start func_L03_0039AFB0 */

extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x4F8];
    /* 0x4F8 */ s32 unk_4F8;
} CuboidMechanismHeroInsideVars;


/* Returns whether the hero is inside the cuboid numbered at pvars +0x4F8; 0 when there is none. */
s32 cuboid_mechanism_hero_inside(struct Moby *moby) {
    s32 inside;
    s32 cuboid = ((CuboidMechanismHeroInsideVars *)moby->pvar)->unk_4F8;
    if (cuboid == -1) {
        inside = 0;
    } else {
        inside = point_in_cuboid(hero_position, cuboid, 0) != 0;
    }
    return inside;
}
/* localdecomp:end func_L03_0039AFB0 */
