#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/crew_leader_update.h"
#include "structs/moby.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x13C];
    /* 0x13C */ s32 queued_state;
} CrewLeaderQueuedAnimationVars;



typedef struct {
    /* 0x000 */ u8 pad[0x13C];
    /* 0x13C */ s32 state;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad144[0x30C-0x144];
    /* 0x30C */ s32 unk_30C;
} CrewLeaderPvars;

/* localdecomp:start func_L03_003AF410 */
/* Returns the animation that goes with the queued state at pvars+0x13C (4 for state 4, 3 for
   state 6), or -1. */
s32 crew_leader_queued_animation(struct Moby *moby) {
    s32 queued_state;

    queued_state = ((CrewLeaderQueuedAnimationVars *)moby->pvar)->queued_state;
    switch (queued_state) {                              /* irregular */
    case 4:
        return 4;
    case 6:
        return 3;
    default:
        return -1;
    }
}
/* localdecomp:end func_L03_003AF410 */

/* localdecomp:start func_L03_003AF450 */
extern u8 story_flag_20[]; extern u8 item_owned_1e_us[];
__asm__(".extern D_00142700_003AF450, 16");
__asm__(".extern D_00142CBE_003AF450, 16");
s32 game_mode_in_cutscene();
void moby_anim_blend();
void moby_set_state();
void moby_remove();
void crew_hide_absent_members();
s32 moby_state_entered();
s32 rand_int();
s32 timer_tick();
void crew_chatter_update();
void crew_look_at();
void crew_leader_follow_seat();
s32 crew_leader_queued_animation();
/* Update for a crew member on the ship: hidden during cutscenes, removed on state 0 unless a
   progress flag is set. Runs idle fidgets and gestures (state 3 is the transition into the
   queued one), then the chatter director, head look and seating. */
void crew_leader_update(struct Moby *moby) {
    CrewLeaderPvars *pvars = moby->pvar;
    if (game_mode_in_cutscene(moby)) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (story_flag_20[0] == 0) {
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
    }
    switch (moby->state) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 1, -1);
        } else {
            moby_remove(moby);
            return;
        }
        crew_hide_absent_members(moby);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            pvars->unk_140 = 0;
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            pvars->unk_30C = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(&pvars->unk_30C)) {
            pvars->unk_30C = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0x11);
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 0x11);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            pvars->unk_140 = 0;
            if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 8);
        } else if (moby->anim_flags & 2) {
            pvars->unk_140 = 1;
            moby_set_state(moby, pvars->state, -1);
            if (moby->cur_seq != crew_leader_queued_animation(moby)) moby_anim_blend(moby, crew_leader_queued_animation(moby), 0, 8);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 8);
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 8);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 8);
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 8);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 8);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 8);
            pvars->unk_140 = 0;
        } else if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    crew_chatter_update(moby);
    crew_look_at(moby);
    crew_leader_follow_seat(moby);
}
/* localdecomp:end func_L03_003AF450 */
