#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003AFF78 */
extern u8 story_flag_0b_us[];
extern u8 item_owned_1e_us[];
extern f32 D_L03_001DE980;
__asm__(".extern D_L03_001DE980, 4");
extern vu0_q D_L03_001DE990 __attribute__((section(".sdata")));
/* Ps2EeAs uses a gp-relative address for this vector in retail. */
__asm__(".extern D_L03_001DE990, 8");
extern s32 D_L03_001D6694;
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_us(s32 *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(struct Moby *, s32, s32);
extern void phoenix_attached_moby_update_290(struct Moby *a0);

/* Update of an animated character: picks its starting place and state from two save flags, plays
   the sequence for each state with an occasional idle fidget, and hides it during cutscenes. */
void phoenix_actor_story_update_us(struct Moby *m) {
    struct ClassL03_003aff78Vars *v = m->pvar;

    switch (m->state) {
    case 0:
        if (story_flag_0b_us[0] != 0 && item_owned_1e_us[0] == 0) {
            m->scale = m->pclass->scale * D_L03_001DE980;
            *(vu0_q *)&m->position = D_L03_001DE990;
            m->rotation.z = 2.5132742f;
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 10);
            }
            moby_set_state(m, 6, -1);
        } else {
            m->scale = m->pclass->scale * D_L03_001DE980;
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
            v->timer = rand_int_us(0x226, 0x352);
        }
        if (timer_tick_us(&v->timer) != 0) {
            v->timer = rand_int_us(0x226, 0x352);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 0x14);
            }
        } else if ((m->anim_flags & 2) != 0) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 0x14);
            }
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, 0, 10);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 10);
            }
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            v->timer = rand_int_us(0xC8, 0x190);
        }
        if (timer_tick_us(&v->timer) != 0) {
            if (m->cur_seq != 7) {
                moby_anim_blend_us(m, 7, 0, 10);
            }
            moby_set_state(m, 7, -1);
        }
        break;
    case 7:
        if ((m->anim_flags & 2) != 0) {
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 10);
            }
            moby_set_state(m, 6, -1);
        }
        break;
    }
    if (D_L03_001D6694 == 2) {
        m->in_view = 0;
        m->mode_flags |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            m->in_view = 1;
            m->mode_flags &= ~1;
        }
        if ((u8)(m->state - 6) >= 2) {
            phoenix_attached_moby_update_290(m);
        }
    }
}
/* localdecomp:end func_L03_003AFF78 */
