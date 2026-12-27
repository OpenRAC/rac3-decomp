#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/phoenix_actor_item_1e_update.h"
#include "pvars/levels.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B2570 */

extern s32 game_mode_current;
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern u8 item_owned_22[];
__asm__(".extern D_00142CC2, 16");
extern s32 game_mode_in_cutscene();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern void crew_member2_attach(void *);

/* Update of an animated character present only once item 0x1E is owned: plays the sequence for
   each state with an occasional idle fidget and hides during cutscenes. */
void phoenix_actor_item_1e_update(struct Moby *moby) {
    struct ClassL03_003b0a90Vars *vars = moby->pvar;

    switch (moby->state) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 3, -1);
        } else {
            moby_remove(moby);
            return;
        }
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            vars->fidget_timer = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(&vars->fidget_timer) != 0) {
            vars->fidget_timer = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 0x11);
            }
        } else if ((moby->anim_flags & 2) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0x11);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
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
    case 6:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        }
        break;
    }
    if (game_mode_current == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0 && item_owned_22[0] == 0) {
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
    }
    crew_member2_attach(moby);
}
/* localdecomp:end func_L03_003B2570 */
