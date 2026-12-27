#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* NTSC-U version of `hook_gadget_hook_update`: animation blend of 10 frames for 8. */
/* localdecomp:start func_L01_002FFC50 */
extern void moby_anim_blend_us(u8 *, s32, s32, s32);
typedef struct {
    u8 pad0[0x14];
    struct Moby *unk_14;
    u8 pad18[0xC];
    s32 unk_24;
} HookGadgetOwnerVars;
typedef struct {
    struct Moby *unk_00;
} HookMobyVars;
extern void moby_remove_us(void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern u8 hero_no_hold_level_us[];

/* Update of the class 0xD1 moby that a class 0xD0 owner holds: it removes itself once the owner
   is gone or no longer points back at it, and otherwise picks its animation sequence from the
   owner's state. */
void hook_gadget_hook_update_us(struct Moby *p) {
    HookMobyVars *s;

    if (p != 0) {
        s = p->pvar;
        if (s != 0) {
            if (s->unk_00 == 0 || s->unk_00->oclass != 0xD0 || s->unk_00->state == 0xFE || s->unk_00->state == 0xFD ||
                ((HookGadgetOwnerVars *)s->unk_00->pvar)->unk_14 != p) {
                moby_remove_us(p);
            } else {
                if ((s->unk_00->mode_flags & 1) != 0 || hero_no_hold_level_us[0] != 0) {
                    p->mode_flags |= 0x41;
                } else {
                    p->mode_flags &= 0xFFBE;
                }
                p->mode_flags |= 0x41;
                switch (p->state) {
                case 0:
                    if (p->anim_flags & 2) {
                        if (p->cur_seq != 1) {
                            moby_anim_blend_us((u8 *)p, 1, 0, 10);
                        }
                        p->state = 1;
                        p->anim_speed = 1.0f;
                    }
                    break;
                case 1:
                    if (s->unk_00->state == 2) {
                        if (p->cur_seq != 3) {
                            moby_anim_blend_us((u8 *)p, 3, 0, 10);
                        }
                        p->state = 3;
                        p->anim_speed = 1.0f;
                    } else if (s->unk_00->state == 8) {
                        if (p->cur_seq != 2) {
                            moby_anim_blend_us((u8 *)p, 2, 0, 10);
                        }
                        p->state = 2;
                        p->anim_speed = 1.0f;
                    }
                    break;
                case 2:
                    if (p->anim_flags & 2) {
                        moby_remove_us(p);
                        return;
                    }
                    break;
                case 3:
                    if (p->anim_flags & 2) {
                        if (p->cur_seq != 4) {
                            moby_anim_blend_us((u8 *)p, 4, 0, 10);
                        }
                        p->state = 4;
                    }
                    break;
                case 4:
                    if (s->unk_00->state >= 3 && s->unk_00->state <= 5) {
                        if (p->cur_seq != 5) {
                            moby_anim_blend_us((u8 *)p, 5, 0, 10);
                        }
                        p->state = 5;
                    }
                    break;
                case 5:
                    if (p->anim_flags & 2) {
                        p->anim_speed = 0.0f;
                    }
                    if (s->unk_00->state >= 6 && s->unk_00->state <= 7) {
                        p->anim_speed = 1.0f;
                        if (p->cur_seq != 7) {
                            moby_anim_blend_us((u8 *)p, 7, 0, 10);
                        }
                        p->state = 7;
                    }
                    break;
                case 6:
                    break;
                case 7:
                    if (!(p->anim_flags & 2)) {
                        break;
                    }
                default:
                    if (p->cur_seq != 1) {
                        moby_anim_blend_us((u8 *)p, 1, 0, 10);
                    }
                    p->state = 1;
                    break;
                }
                refresh_moby_spatial_bounds_from_basis_us(p);
            }
        }
    }
}
/* localdecomp:end func_L01_002FFC50 */
