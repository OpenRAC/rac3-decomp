#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003AF800 */

extern s32 D_L03_001D6694_003AF800;
__asm__(".extern D_L03_001D6694_003AF800, 16");
extern s32 D_00142C40[];
__asm__(".extern D_00142C40, 16");
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern s32 game_mode_in_cutscene();
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern void crew_member_look_at_us(void *);
extern void crew_member3_attach(void *);

/* Steps an idle moby: hides it while a flag is set, then cycles states with timer_tick and random
 * timers, blends animations with moby_anim_blend, and removes itself with moby_remove when its flag
 * is clear. */
void crew_member3_update_us(struct Moby *a) {
    struct CrewVars *s = a->pvar;
    s32 v;
    unsigned long t;

    if (D_L03_001D6694_003AF800 == 2) {
        a->in_view = 0;
        a->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        t = D_00142C40[0];
        if (((t >> 1) & 1) == 0) {
            a->in_view = 1;
            a->mode_flags &= 0xFFFE;
        }
    }
    switch (a->state) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            a->scale = a->pclass->scale * 1.25f;
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        } else {
            moby_remove_us(a);
            return;
        }
    case 1:
        if (timer_tick_us(&s->timer_11C) != 0) {
            s->timer_11C = rand_range_us(1200.0f, 2400.0f);
            v = rand_below_us(3) == 0;
            if (a->cur_seq != v) {
                moby_anim_blend_us(a, v, 0, 10);
            }
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            s->timer_128 = rand_int_us(600, 800);
        }
        if (timer_tick_us(&s->timer_128) != 0) {
            s->timer_128 = rand_int_us(600, 800);
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 0x14);
            }
        }
        if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 0x14);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 2) {
                moby_anim_blend_us(a, 2, 0, 10);
            }
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 3) {
                moby_anim_blend_us(a, 3, 0, 10);
            }
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 4) {
                moby_anim_blend_us(a, 4, 0, 10);
            }
        }
        break;
    }
    crew_member_look_at_us(a);
    crew_member3_attach(a);
}
/* localdecomp:end func_L03_003AF800 */
