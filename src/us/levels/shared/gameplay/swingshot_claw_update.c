#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `swingshot_claw_update` in src/levels/shared/gameplay/swingshot_claw_spawn.c:
 * the last argument of every `moby_anim_blend_us` call is 10 (PAL 8).
 */
extern void moby_anim_blend_us(u8 *, s32, s32, s32);

/* localdecomp:start func_L39_0052AF78 */
extern void moby_remove_us(void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);

/* Steps a follower moby tied to a parent of class 0x18DF: removes itself when the parent is gone,
 * otherwise changes state and animation (moby_anim_blend) to follow the parent's state, then
 * refreshes bounds. */
void swingshot_claw_update_us(struct Moby *p) {
    SwingshotClawUpdateSwingshotClawVars *s;

    if (p != 0) {
        s = p->pvar;
        if (s != 0) {
            if (s->unk_00 == 0 || s->unk_00->oclass != 0x18DF || s->unk_00->state == 0xFE || s->unk_00->state == 0xFD ||
                ((SwingshotClawOwnerVars *)s->unk_00->pvar)->unk_14 != p) {
                moby_remove_us(p);
            } else if (((SwingshotClawOwnerVars *)s->unk_00->pvar)->unk_24 != 0) {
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
/* localdecomp:end func_L39_0052AF78 */
