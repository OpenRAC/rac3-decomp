#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

extern struct Hero hero_us;
extern void hero_anim_set(s32, s32, f32);

/* localdecomp:start func_L30_004E1510 */
#include "vu0.h"


extern struct Pad *hero_pad_us;
extern f32 fast_atan2_us(f32, f32);
extern f32 round_to_places(s32, f32);

/* Chooses the hero's animation from the stick direction (atan2 of the two stick values in 45-degree
 * steps) and starts it with hero_anim_set, or the idle animation 0x10 when there is little input. */
void vidcomic_update_aim_pose_us(void) {
    f32 v[2];
    s32 anim;
    s32 cur;
    s32 blend = -4;

    if ((hero_us.stick_mag < 0.2f && !(hero_pad_us->held & 0x20))
        || hero_us.vidcomic_weapon_moby == 0) {
        if (((VidcomicAimBody *)hero_us.body_moby)->current_sequence != 0x10) {
            hero_anim_set(0x10, 0, 7.0f);
        }
        return;
    }
    anim = 0x17;
    v[0] = fabs_asm(hero_us.stick_x);
    v[1] = hero_us.stick_y;
    switch ((s32)round_to_places(0, fast_atan2_us(v[0], v[1]) / 0.7853982f)) {
    case -1:
        anim = 0x1A;
        break;
    case 1:
        anim = 0x14;
        break;
    case 2:
        anim = 0x11;
        break;
    case -2:
        anim = 0x1D;
        break;
    }
    cur = ((VidcomicAimBody *)hero_us.body_moby)->current_sequence;
    if (cur == anim) {
        return;
    }
    if (!(hero_us.anim_flags & 2) && (u32)(cur - 0x11) < 0xF) {
        return;
    }
    hero_anim_set(anim, 0, blend);
}
/* localdecomp:end func_L30_004E1510 */
