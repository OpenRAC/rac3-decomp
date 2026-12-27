#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_0052B400 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_point_position(s32, s32, void *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_update_bounds(struct Moby *);
/* Spawns the swingshot's claw moby (class 6369) for the weapon, at its attach point 0 and with
   its orientation, storing the weapon and f in the pvars. Returns the claw, or 0 when none is
   free. */
struct Moby *swingshot_claw_spawn(struct SwingshotClawWeapon *weapon, f32 f) {
    struct Moby *claw;
    struct SwingshotClawVars *pvars;
    claw = moby_spawn(6369, 128);
    if (claw != 0) {
        pvars = claw->pvar;
        pvars->unk_04 = f;
        pvars->weapon = weapon;
        claw->update_dist = 255;
        claw->draw_dist = 255;
        claw->in_view = 1;
        moby_set_colour(claw, 128, 128, 128);
        moby_point_position((s32)weapon, 0, &claw->position);
        claw->matrix[0] = weapon->unk_C0;
        claw->matrix[1] = weapon->unk_D0;
        claw->matrix[2] = weapon->unk_E0;
        if (claw->cur_seq != 0) {
            moby_anim_blend(claw, 0, 0, 8);
        }
        moby_update_bounds(claw);
        claw->state = 0;
        claw->mode_flags |= 5;
    }
    return claw;
}
/* localdecomp:end func_L39_0052B400 */

/* localdecomp:start func_L39_0052B4E0 */
extern void moby_remove(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);

/* Update of the claw: removes it when its weapon (class 0x18DF) is gone or no longer owns it,
   and otherwise switches its animation to follow the weapon's state. */
void swingshot_claw_update(struct Moby *claw) {
    SwingshotClawUpdateSwingshotClawVars *pvars;

    if (claw != 0) {
        pvars = claw->pvar;
        if (pvars != 0) {
            if (pvars->unk_00 == 0 || pvars->unk_00->oclass != 0x18DF || pvars->unk_00->state == 0xFE || pvars->unk_00->state == 0xFD ||
                ((SwingshotClawOwnerVars *)pvars->unk_00->pvar)->unk_14 != claw) {
                moby_remove(claw);
            } else if (((SwingshotClawOwnerVars *)pvars->unk_00->pvar)->unk_24 != 0) {
                switch (claw->state) {
                case 0:
                    if (claw->anim_flags & 2) {
                        if (claw->cur_seq != 1) {
                            moby_anim_blend(claw, 1, 0, 8);
                        }
                        claw->state = 1;
                        claw->anim_speed = 1.0f;
                    }
                    break;
                case 1:
                    if (pvars->unk_00->state == 2) {
                        if (claw->cur_seq != 3) {
                            moby_anim_blend(claw, 3, 0, 8);
                        }
                        claw->state = 3;
                        claw->anim_speed = 1.0f;
                    } else if (pvars->unk_00->state == 8) {
                        if (claw->cur_seq != 2) {
                            moby_anim_blend(claw, 2, 0, 8);
                        }
                        claw->state = 2;
                        claw->anim_speed = 1.0f;
                    }
                    break;
                case 2:
                    if (claw->anim_flags & 2) {
                        moby_remove(claw);
                        return;
                    }
                    break;
                case 3:
                    if (claw->anim_flags & 2) {
                        if (claw->cur_seq != 4) {
                            moby_anim_blend(claw, 4, 0, 8);
                        }
                        claw->state = 4;
                    }
                    break;
                case 4:
                    if (pvars->unk_00->state >= 3 && pvars->unk_00->state <= 5) {
                        if (claw->cur_seq != 5) {
                            moby_anim_blend(claw, 5, 0, 8);
                        }
                        claw->state = 5;
                    }
                    break;
                case 5:
                    if (claw->anim_flags & 2) {
                        claw->anim_speed = 0.0f;
                    }
                    if (pvars->unk_00->state >= 6 && pvars->unk_00->state <= 7) {
                        claw->anim_speed = 1.0f;
                        if (claw->cur_seq != 7) {
                            moby_anim_blend(claw, 7, 0, 8);
                        }
                        claw->state = 7;
                    }
                    break;
                case 6:
                    break;
                case 7:
                    if (!(claw->anim_flags & 2)) {
                        break;
                    }
                default:
                    if (claw->cur_seq != 1) {
                        moby_anim_blend(claw, 1, 0, 8);
                    }
                    claw->state = 1;
                    break;
                }
                refresh_moby_spatial_bounds_from_basis(claw);
            }
        }
    }
}
/* localdecomp:end func_L39_0052B4E0 */
