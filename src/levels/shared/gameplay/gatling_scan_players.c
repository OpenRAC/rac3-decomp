#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00426B60 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_426250;
typedef struct {
    u8 pad0[720];
    f32 *pos;
} GatlingScannedVehicle;
typedef struct {
    u8 pad0[9508];
    f32 *pos;
    GatlingScannedVehicle *q;
    u8 pad252C[9544 - 9516];
    s32 team;
} GatlingScannedHero;
typedef struct {
    u8 pad0[16];
    s32 f10;
} GatlingMobyClass;
typedef struct {
    u8 pad0[36];
    GatlingMobyClass *v;
    u8 pad28[152 - 40];
    s32 f98;
} GatlingChooserMoby;
typedef struct {
    u8 pad0[596];
    f32 range;
    u8 pad258[636 - 600];
    s32 team;
} GatlingChooserVars;
extern GatlingScannedHero *mp_player_table[];
extern s32 mp_hero_is_connected(GatlingScannedHero *p);
extern f32 vec_distance_squared(void *a, void *b);
extern s32 sight_line_blocked_hit(void *a, void *b, f32 *c);
/* gatling_scan_players: finds the nearest player of another team within the turret's range (pVar range) that is visible from the muzzle position (`sight_line_blocked_hit` line test, with the turret's own collision hidden).
 * @return the player's position pointer, or 0 */
f32 *gatling_scan_players(GatlingChooserMoby *turret, GatlingChooserVars *vars, Vec4_426250 *muzzle) {
    Vec4_426250 player_pos;
    Vec4_426250 muzzle_copy;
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
        if (mp_player_table[i]->q != 0) {
            pos = mp_player_table[i]->q->pos;
        }
        player_pos.x = pos[0] * 0.0009765625f;
        player_pos.y = pos[1] * 0.0009765625f;
        player_pos.z = pos[2] * 0.0009765625f;
        player_pos.w = 0.0f;
        dist_sq = vec_distance_squared(muzzle, &player_pos);
        if (dist_sq < best_dist_sq) {
            turret->f98 = 0;
            muzzle_copy = *muzzle;
            blocked = sight_line_blocked_hit(&muzzle_copy, &player_pos, pos);
            turret->f98 = turret->v->f10;
            if (blocked == 0) {
                best_dist_sq = dist_sq;
                best = pos;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L40_00426B60 */
