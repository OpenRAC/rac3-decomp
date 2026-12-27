#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B19E0 */
extern u8 story_flag_0b[];
extern u8 item_owned_1e_us[];
extern f32 D_L03_001DE940;
__asm__(".extern D_L03_001DE940, 4");
extern u8 D_L03_001DE950[8];
__asm__(".extern D_L03_001DE950, 8");
extern s32 game_mode_current_splitters;
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick(void *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(void *, s32, s32);
extern void phoenix_attached_moby_update_290(struct Moby *a0);

/* Update of an animated character: picks its starting place and state from two save flags, plays
   the sequence for each state with an occasional idle fidget, and hides it during cutscenes. */
void phoenix_actor_story_update(struct Moby *moby) {
    struct ClassL03_003aff78Vars *vars = moby->pvar;

    switch (moby->state) {
    case 0:
        if (story_flag_0b[0] != 0 && item_owned_1e_us[0] == 0) {
            moby->scale = moby->pclass->scale * D_L03_001DE940;
            *(vu0_q *)&moby->position = *(vu0_q *)D_L03_001DE950;
            moby->rotation.z = 2.5132742f;
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        } else {
            moby->scale = moby->pclass->scale * D_L03_001DE940;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            vars->timer = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(&vars->timer) != 0) {
            vars->timer = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0x11);
            }
        } else if ((moby->anim_flags & 2) != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 0x11);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            vars->timer = rand_int(0xA7, 0x14D);
        }
        if (timer_tick(&vars->timer) != 0) {
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 8);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        if ((moby->anim_flags & 2) != 0) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    if (game_mode_current_splitters == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            moby->in_view = 1;
            moby->mode_flags &= ~1;
        }
        if ((u8)(moby->state - 6) >= 2) {
            phoenix_attached_moby_update_290(moby);
        }
    }
}
/* localdecomp:end func_L03_003B19E0 */
