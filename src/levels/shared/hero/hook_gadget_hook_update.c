#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_002FFCA8 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
typedef struct {
    u8 pad0[0x14];
    struct Moby *child;
    u8 pad18[0xC];
    s32 unk_24;
} HookGadgetOwnerVars;
typedef struct {
    struct Moby *owner;
} HookMobyVars;
extern void moby_remove(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern u8 hero_no_hold_level[];

/* Update of the class 0xD1 moby that a class 0xD0 owner holds: it removes itself once the owner
   is gone or no longer points back at it, and otherwise picks its animation sequence from the
   owner's state. */
void hook_gadget_hook_update(struct Moby *moby) {
    HookMobyVars *pvars;

    if (moby != 0) {
        pvars = moby->pvar;
        if (pvars != 0) {
            if (pvars->owner == 0 || pvars->owner->oclass != 0xD0 || pvars->owner->state == 0xFE || pvars->owner->state == 0xFD ||
                ((HookGadgetOwnerVars *)pvars->owner->pvar)->child != moby) {
                moby_remove(moby);
            } else {
                if ((pvars->owner->mode_flags & 1) != 0 || hero_no_hold_level[0] != 0) {
                    moby->mode_flags |= 0x41;
                } else {
                    moby->mode_flags &= 0xFFBE;
                }
                moby->mode_flags |= 0x41;
                switch (moby->state) {
                case 0:
                    if (moby->anim_flags & 2) {
                        if (moby->cur_seq != 1) {
                            moby_anim_blend((u8 *)moby, 1, 0, 8);
                        }
                        moby->state = 1;
                        moby->anim_speed = 1.0f;
                    }
                    break;
                case 1:
                    if (pvars->owner->state == 2) {
                        if (moby->cur_seq != 3) {
                            moby_anim_blend((u8 *)moby, 3, 0, 8);
                        }
                        moby->state = 3;
                        moby->anim_speed = 1.0f;
                    } else if (pvars->owner->state == 8) {
                        if (moby->cur_seq != 2) {
                            moby_anim_blend((u8 *)moby, 2, 0, 8);
                        }
                        moby->state = 2;
                        moby->anim_speed = 1.0f;
                    }
                    break;
                case 2:
                    if (moby->anim_flags & 2) {
                        moby_remove(moby);
                        return;
                    }
                    break;
                case 3:
                    if (moby->anim_flags & 2) {
                        if (moby->cur_seq != 4) {
                            moby_anim_blend((u8 *)moby, 4, 0, 8);
                        }
                        moby->state = 4;
                    }
                    break;
                case 4:
                    if (pvars->owner->state >= 3 && pvars->owner->state <= 5) {
                        if (moby->cur_seq != 5) {
                            moby_anim_blend((u8 *)moby, 5, 0, 8);
                        }
                        moby->state = 5;
                    }
                    break;
                case 5:
                    if (moby->anim_flags & 2) {
                        moby->anim_speed = 0.0f;
                    }
                    if (pvars->owner->state >= 6 && pvars->owner->state <= 7) {
                        moby->anim_speed = 1.0f;
                        if (moby->cur_seq != 7) {
                            moby_anim_blend((u8 *)moby, 7, 0, 8);
                        }
                        moby->state = 7;
                    }
                    break;
                case 6:
                    break;
                case 7:
                    if (!(moby->anim_flags & 2)) {
                        break;
                    }
                default:
                    if (moby->cur_seq != 1) {
                        moby_anim_blend((u8 *)moby, 1, 0, 8);
                    }
                    moby->state = 1;
                    break;
                }
                refresh_moby_spatial_bounds_from_basis(moby);
            }
        }
    }
}
/* localdecomp:end func_L01_002FFCA8 */
