#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/crew_leader_update.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } SpeechStreamState;

typedef struct { u8 pad[0x13C]; s32 f13C; s32 f140; u8 pad144[0x30C-0x144]; s32 f30C; } CrewLeaderPvars;
typedef struct { u8 pad0[0x20]; u8 f20; u8 pad21[0x10]; u8 f31; u8 pad32[2]; u16 f34; u8 pad36[0x43-0x36]; u8 f43; u8 pad44[0x60-0x44]; u8 f60; u8 pad61[7];  CrewLeaderPvars *f68; } CrewLeaderMoby;

/* localdecomp:start func_L03_003AF410 */
/* Returns the animation that goes with the queued state at pvars+0x13C (4 for state 4, 3 for
   state 6), or -1. */
s32 crew_leader_queued_animation(void *moby) {
    s32 queued_state;

    queued_state = *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x13C);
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
void crew_leader_update(CrewLeaderMoby *moby) {
    CrewLeaderPvars *pvars = moby->f68;
    if (game_mode_in_cutscene(moby)) {
        moby->f31 = 0;
        moby->f34 |= 1;
        return;
    }
    if (story_flag_20[0] == 0) {
        moby->f31 = 1;
        moby->f34 &= 0xFFFE;
    }
    switch (moby->f20) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (moby->f43 != 0) moby_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 1, -1);
        } else {
            moby_remove(moby);
            return;
        }
        crew_hide_absent_members(moby);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            pvars->f140 = 0;
            if (moby->f43 != 0) moby_anim_blend(moby, 0, 0, 8);
            pvars->f30C = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(&pvars->f30C)) {
            pvars->f30C = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby->f43 != 1) moby_anim_blend(moby, 1, 0, 0x11);
        }
        if (((u8 *)moby)[0x60] & 2) {
            if (moby->f43 != 0) moby_anim_blend(moby, 0, 0, 0x11);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            pvars->f140 = 0;
            if (moby->f43 != 2) moby_anim_blend(moby, 2, 0, 8);
        } else if (((u8 *)moby)[0x60] & 2) {
            pvars->f140 = 1;
            moby_set_state(moby, pvars->f13C, -1);
            if (moby->f43 != crew_leader_queued_animation(moby)) moby_anim_blend(moby, crew_leader_queued_animation(moby), 0, 8);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            if (moby->f43 != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->f43 != 4) moby_anim_blend(moby, 4, 0, 8);
        }
        if (moby->f60 & 2) {
            if (moby->f43 != 7) moby_anim_blend(moby, 7, 0, 8);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            if (moby->f43 != 5) moby_anim_blend(moby, 5, 0, 8);
        }
        if (moby->f60 & 2) {
            if (moby->f43 != 7) moby_anim_blend(moby, 7, 0, 8);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (moby->f43 != 7) moby_anim_blend(moby, 7, 0, 8);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            if (moby->f43 != 8) moby_anim_blend(moby, 8, 0, 8);
            pvars->f140 = 0;
        } else if (((u8 *)moby)[0x60] & 2) {
            if (moby->f43 != 0) moby_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    crew_chatter_update(moby);
    crew_look_at(moby);
    crew_leader_follow_seat(moby);
}
/* localdecomp:end func_L03_003AF450 */
