#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_moby_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/cuboid.h"


extern s32 game_mode_in_cutscene();
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 timer_tick_us(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern void moby_look_at_hero_us(void *);
extern void phoenix_attached_moby_update_124(void *);

/* localdecomp:start func_L03_003B03A8 */
extern s32 D_L03_001D6694_003B03A8;
__asm__(".extern D_L03_001D6694_003B03A8, 16");
extern char *D_L03_001DFB00_003B03A8;
__asm__(".extern D_L03_001DFB00_003B03A8, 16");
extern struct StoryFlags story_flags_us;
extern struct ItemOwned item_owned_us;

/* Steps a moby's state machine: hides it when a level flag is 2, and in state 0 either places it
 * from a table entry or removes it. Later states switch between animations 1, 2 and 3 on random
 * timers. */
void phoenix_actor_flag_update_us(struct Moby *a) {
    struct ClassL03_003b03a8Vars *s = a->pvar;

    if (D_L03_001D6694_003B03A8 == 2) {
        a->in_view = 0;
        a->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        a->in_view = 1;
        a->mode_flags &= 0xFFFE;
    }
    switch (a->state) {
    case 0:
        if (story_flags_us.unk_3D != 0 && story_flags_us.unk_85 == 0) {
            Cuboid *e = D_L03_001DFB00_003B03A8 + (s->unk_120 << 7);
            a->position = e->position;
            a->rotation = e->angles;
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        } else if (item_owned_us.unk_1E != 0) {
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 10);
            }
            moby_set_state(a, 2, -1);
        } else {
            moby_remove_us(a);
            return;
        }
        break;
    case 2:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 10);
            }
            s->unk_12C = rand_int_us(600, 800);
        }
        if (s->unk_114 == 0) {
            if (timer_tick_us(&s->unk_12C) != 0) {
                s->unk_12C = rand_int_us(600, 800);
                if (a->cur_seq != 2) {
                    moby_anim_blend_us(a, 2, 0, 0x14);
                }
            }
        }
        if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 0x14);
            }
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 3) {
                moby_anim_blend_us(a, 3, 0, 10);
            }
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 4) {
                moby_anim_blend_us(a, 4, 0, 10);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 5) {
                moby_anim_blend_us(a, 5, 0, 10);
            }
        }
        break;
    }
    moby_look_at_hero_us(a);
    if (item_owned_us.unk_1E != 0 && a->state != 1) {
        phoenix_attached_moby_update_124(a);
    }
}
/* localdecomp:end func_L03_003B03A8 */
