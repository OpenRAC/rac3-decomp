#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B0A90 */

extern s32 D_L03_001D6694;
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern u8 item_owned_22[];
__asm__(".extern D_00142CC2, 16");
extern s32 game_mode_in_cutscene(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove_us(s32);
extern s32 timer_tick_us(s32 *);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern void crew_member2_attach(void *);

/* Update of an animated character present only once item 0x1E is owned: plays the sequence for
   each state with an occasional idle fidget and hides during cutscenes. */
void phoenix_actor_item_1e_update_us(struct Moby *a) {
    struct ClassL03_003b0a90Vars *s = a->pvar;

    switch (a->state) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 3, -1);
        } else {
            moby_remove_us((s32)a);
            return;
        }
    case 3:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            s->fidget_timer = rand_int_us(0x226, 0x352);
        }
        if (timer_tick_us(&s->fidget_timer) != 0) {
            s->fidget_timer = rand_int_us(0x226, 0x352);
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 0x14);
            }
        } else if ((a->anim_flags & 2) != 0) {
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
    if (D_L03_001D6694 == 2) {
        a->in_view = 0;
        a->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0 && item_owned_22[0] == 0) {
        a->in_view = 1;
        a->mode_flags &= 0xFFFE;
    }
    crew_member2_attach(a);
}
/* localdecomp:end func_L03_003B0A90 */
