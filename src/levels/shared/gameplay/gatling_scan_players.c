#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_00426B60 */
typedef struct {
    u8 pad0[596];
    f32 range;
    u8 pad258[636 - 600];
    s32 team;
} GatlingChooserVars;
extern struct MpPlayerTable *mp_player_table[];
extern s32 mp_hero_is_connected(struct MpPlayerTable *p);
extern f32 vec_distance_squared(void *a, void *b);
extern s32 sight_line_blocked_hit(void *a, void *b, f32 *c);
/*
 * Finds the nearest player of another team within the turret's range (pVar range) that is visible
 * from the muzzle position (`sight_line_blocked_hit` line test, with the turret's own collision
 * hidden).
 * @return the player's position pointer, or 0.
 */
f32 *gatling_scan_players(struct Moby *turret, GatlingChooserVars *vars, vu0_v4 *muzzle) {
    vu0_v4 player_pos;
    vu0_v4 muzzle_copy;
    f32 *best;
    f32 *pos;
    f32 best_dist_sq;
    f32 dist_sq;
    s32 i;
    s32 blocked;

    best = 0;
    best_dist_sq = vars->range * vars->range;
    for (i = 0; i < 8; i++) {
        if (mp_player_table[i] == 0) {
            continue;
        }
        if (mp_player_table[i]->team == vars->team) {
            continue;
        }
        if (mp_hero_is_connected(mp_player_table[i]) == 0) {
            continue;
        }
        pos = mp_player_table[i]->pos;
        if (mp_player_table[i]->unk_2528 != 0) {
            pos = mp_player_table[i]->unk_2528->pos;
        }
        player_pos.x = pos[0] * 0.0009765625f;
        player_pos.y = pos[1] * 0.0009765625f;
        player_pos.z = pos[2] * 0.0009765625f;
        player_pos.w = 0.0f;
        dist_sq = vec_distance_squared(muzzle, &player_pos);
        if (dist_sq < best_dist_sq) {
            turret->collision = 0;
            muzzle_copy = *muzzle;
            blocked = sight_line_blocked_hit(&muzzle_copy, &player_pos, pos);
            turret->collision = ((GatlingMobyClass *)turret->pclass)->collision;
            if (blocked == 0) {
                best_dist_sq = dist_sq;
                best = pos;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L40_00426B60 */
