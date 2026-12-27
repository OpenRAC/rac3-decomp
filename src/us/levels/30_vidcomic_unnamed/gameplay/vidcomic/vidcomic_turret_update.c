#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034A880 */
extern f32 D_001DD490_sda;
__asm__(".extern D_001DD490_sda, 4");
extern f32 D_001DD498_sda;
__asm__(".extern D_001DD498_sda, 4");
extern s32 D_L30_001DF2C0_0034A880;
extern void vidcomic_turret_take_hits(void *);
extern void vidcomic_turret_track_hero(void *);
extern s32 vidcomic_turret_aim_joint_us(struct Moby *a0);
extern void vidcomic_turret_fire(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Per-frame state machine of a moby (states 0-4): state 0 loads its tuning and starts a state from
 * its data, other states wait for the animation, blend to animation 2 or 4 and run follow-up
 * checks. */
void vidcomic_turret_update_us(struct Moby *a0) {
    s32 two = 2;
    struct VidcomicTurretVars *p;
    s32 st;
    s32 v;

    p = a0->pvar;
    vidcomic_turret_take_hits(a0);
    st = a0->state;
    if (st == two) {
        goto state2;
    }
    if (st < 3) {
        if (st == 0) {
            goto state0;
        }
        if (st == 1) {
            goto state13;
        }
        return;
    }
    if (st == 4) {
        goto state4;
    }
    if (st < 4) {
        goto state13;
    }
    return;
state0:
    p->last_shot = 0;
    p->aim_angle = p->aim_angle2;
    if (p->ccw <= 0.0f) {
        p->ccw = D_001DD498_sda;
    }
    if ((u32)(p->state - 1) < 0x41) {
        moby_set_state(a0, p->state, -1);
    }
    return;
state2:
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 0);
        }
    }
    vidcomic_turret_track_hero(a0);
    if (vidcomic_turret_aim_joint_us(a0) != 0) {
        vidcomic_turret_fire(a0);
    }
    return;
state13:
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != two) {
            moby_anim_blend_us(a0, 2, 0, 0);
        }
    }
    if (vidcomic_turret_aim_joint_us(a0) != 0) {
        vidcomic_turret_fire(a0);
    }
    return;
state4:
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != 4) {
            moby_anim_blend_us(a0, 4, 0, 0);
        }
    }
    if (a0->anim_flags & 2) {
        v = a0->cur_seq;
        if (v == 4) {
            moby_anim_blend_us(a0, 0, 0, 0);
        } else if (v == 0) {
            if ((f32)p->last_shot + D_001DD490_sda < (f32)D_L30_001DF2C0_0034A880) {
                moby_anim_blend_us(a0, 1, 0, 0);
            }
        } else if (v == 1) {
            p->damage_record.health = (f32)p->damage_record.max_health;
            moby_set_state(a0, p->state, -1);
        }
    }
}
/* localdecomp:end func_L30_0034A880 */
