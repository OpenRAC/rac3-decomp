#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern u8 story_flag_20[];
__asm__(".extern D_00142700, 16");
extern s32 game_mode_in_cutscene();
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 timer_tick_us(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern void crew_hide_absent_members(void *);
extern void func_L03_003AE8E0_003ADB18(void *);
extern void crew_look_at_us(void *);
extern void crew_leader_follow_seat(void *);
extern s32 crew_leader_queued_animation(void *);

/* localdecomp:start func_L03_003ADB18 */
/* Per-frame update of an animated moby: hides it while `game_mode_in_cutscene` is true, otherwise runs a
 * state switch on byte +0x20 that picks animations with moby_anim_blend and random timers, then
 * calls three helpers. */
void crew_leader_update_us(struct Moby *a) {
    struct CrewLeaderQueueVars *s = a->pvar;
    s32 t;

    if (game_mode_in_cutscene() != 0) {
        a->in_view = 0;
        a->mode_flags |= 1;
        return;
    }
    if (story_flag_20[0] == 0) {
        a->in_view = 1;
        a->mode_flags &= 0xFFFE;
    }
    switch (a->state) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        } else {
            moby_remove_us(a);
            return;
        }
        crew_hide_absent_members(a);
        break;
    case 1:
        if (moby_state_entered(a) != 0) {
            s->unk_140 = 0;
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            s->unk_30C = rand_int_us(0x226, 0x352);
        }
        if (timer_tick_us(&s->unk_30C) != 0) {
            s->unk_30C = rand_int_us(0x226, 0x352);
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 20);
            }
        }
        if ((a->anim_flags & 2) != 0 && a->cur_seq != 0) {
            moby_anim_blend_us(a, 0, 0, 20);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            s->unk_140 = 0;
            if (a->cur_seq != 2) {
                moby_anim_blend_us(a, 2, 0, 10);
            }
        } else if ((a->anim_flags & 2) != 0) {
            s->unk_140 = 1;
            moby_set_state(a, s->queued_state, -1);
            t = a->cur_seq;
            if (t != crew_leader_queued_animation(a)) {
                moby_anim_blend_us(a, crew_leader_queued_animation(a), 0, 10);
            }
        }
        break;
    case 6:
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
        if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 7) {
                moby_anim_blend_us(a, 7, 0, 10);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 5) {
                moby_anim_blend_us(a, 5, 0, 10);
            }
        }
        if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 7) {
                moby_anim_blend_us(a, 7, 0, 10);
            }
        }
        break;
    case 7:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 7) {
                moby_anim_blend_us(a, 7, 0, 10);
            }
        }
        break;
    case 8:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 8) {
                moby_anim_blend_us(a, 8, 0, 10);
            }
            s->unk_140 = 0;
        } else if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        break;
    case 2:
    default:
        break;
    }
    func_L03_003AE8E0_003ADB18(a);
    crew_look_at_us(a);
    crew_leader_follow_seat(a);
}
/* localdecomp:end func_L03_003ADB18 */
