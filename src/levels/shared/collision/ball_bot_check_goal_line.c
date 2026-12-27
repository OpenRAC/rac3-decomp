#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "vu0.h"


/* localdecomp:start func_L40_003ED820 */
extern u8 *coll_hit_moby[];
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/*
 * If the Ball Bot has a clear line to its goal (pVar +0x270; under 30 away), or is chasing the
 * visible target, makes the goal its next and following waypoints.
 * @param moby the Ball Bot.
 */
void ball_bot_check_goal_line(struct Moby *moby) {
    struct BallBotVars *vars = moby->pvar;
    vu0_v4 a;
    vu0_v4 b;

    a = *(vu0_v4 *)&moby->position;
    b = *(vu0_v4 *)&vars->goal;
    a.z += vars->unk_78;
    b.z += vars->unk_78;
    if (vec_distance(&a, &b) < 30.0f && coll_line(&a, &b, 0x10, moby, 0) == 0) {
        vars->waypoint = vars->goal;
        vars->goal2 = vars->goal;
        return;
    }
    if (coll_hit_moby[0] != 0 && coll_hit_moby[0] == (u8 *)&vars->target_moby->bsphere) {
        vars->waypoint = vars->goal;
        vars->goal2 = vars->goal;
    }
}
/* localdecomp:end func_L40_003ED820 */

/* localdecomp:start func_L40_003ED8F8 */
extern s32 mp_local_player_index_l40;
extern s32 mp_last_local_player_index;
extern void message_show(s32, s32, s32);

/*
 * Shows the on-screen message text 2250 (2244 when alternate is set) when the player at moby +0x90
 * (its local index is) is the one at `mp_local_player_index_l40`; skips it otherwise. The 4-frame
 * message line is the local index when `mp_last_local_player_index` is set.
 * @return 0.
 */
s32 local_player_message_show(struct Moby *moby, s32 alternate) {
    s32 text_id;
    struct GuberRecord *player;
    s32 local_index;

    player = moby->guber;
    text_id = 2250;
    if (alternate != 0) {
        text_id = 2244;
    }
    if (player != 0) {
        local_index = player->local_index;
        if (local_index != mp_local_player_index_l40) {
            return 0;
        }
        if (mp_last_local_player_index == 0) {
            message_show(text_id, 4, 0);
        } else {
            message_show(text_id, 4, local_index);
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003ED8F8 */
