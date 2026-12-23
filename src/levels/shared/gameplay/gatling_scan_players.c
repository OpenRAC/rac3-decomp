#include "common.h"

/* localdecomp:start func_L40_00426B60 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_426250;
typedef struct {
    u8 pad0[720];
    f32 *pos;
} Q426250;
typedef struct {
    u8 pad0[9508];
    f32 *pos;
    Q426250 *q;
    u8 pad252C[9544 - 9516];
    s32 team;
} P426250;
typedef struct {
    u8 pad0[16];
    s32 f10;
} V426250;
typedef struct {
    u8 pad0[36];
    V426250 *v;
    u8 pad28[152 - 40];
    s32 f98;
} A426250;
typedef struct {
    u8 pad0[596];
    f32 range;
    u8 pad258[636 - 600];
    s32 team;
} B426250;
extern P426250 *D_L40_00249330[];
extern s32 func_L39_006481F8(P426250 *p);
extern f32 func_L01_0040E548(void *a, void *b);
extern s32 func_L40_00424BA0(void *a, void *b, f32 *c);
/* gatling_scan_players: finds the nearest player of another team within the turret's range (pVar range) that is visible from the muzzle position (func_L40_00424BA0 line test, with the turret's own collision hidden).
 * @return the player's position pointer, or 0 */
f32 *func_L40_00426B60(A426250 *turret, B426250 *vars, Vec4_426250 *muzzle) {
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
        if (D_L40_00249330[i] == 0) {
            continue;
        }
        if (D_L40_00249330[i]->team == vars->team) {
            continue;
        }
        if (func_L39_006481F8(D_L40_00249330[i]) == 0) {
            continue;
        }
        pos = D_L40_00249330[i]->pos;
        if (D_L40_00249330[i]->q != 0) {
            pos = D_L40_00249330[i]->q->pos;
        }
        player_pos.x = pos[0] * 0.0009765625f;
        player_pos.y = pos[1] * 0.0009765625f;
        player_pos.z = pos[2] * 0.0009765625f;
        player_pos.w = 0.0f;
        dist_sq = func_L01_0040E548(muzzle, &player_pos);
        if (dist_sq < best_dist_sq) {
            turret->f98 = 0;
            muzzle_copy = *muzzle;
            blocked = func_L40_00424BA0(&muzzle_copy, &player_pos, pos);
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
