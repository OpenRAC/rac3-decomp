#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0055FAE8 */
/* log: modelled on `gatling_scan_players` */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_0055FAE8;
typedef struct {
    u8 pad0[720];
    f32 *pos;
} NodeTurretScanVehicle;
typedef struct {
    u8 pad0[9508];
    f32 *pos;
    NodeTurretScanVehicle *q;
    u8 pad252C[9544 - 9516];
    s32 team;
} NodeTurretScanHero;
typedef struct {
    u8 pad0[556];
    s32 team;
    u8 pad230[592 - 560];
    f32 r0;
    u8 pad254[604 - 596];
    f32 r1;
} NodeTurretScanVars;
extern NodeTurretScanHero *mp_player_objects[];
extern s32 mp_hero_is_connected(NodeTurretScanHero *p);
extern s32 func_L39_0055D7F8(void *p);
extern f32 vec_distance_squared(void *a, void *b);
extern s32 coll_line(void *a, void *b, s32 c, void *d, s32 e);
/* Finds the nearest player of another team within the turret's range and line of sight, using
   the second range for players in a class 0x107E vehicle, and returns his moby (or vehicle
   moby); 0 if none or the turret has no team. */
void *node_turret_scan_players(void *unused, void *vars_arg, void *from_arg) {
    NodeTurretScanVars *vars = vars_arg;
    Vec4_0055FAE8 *from = from_arg;
    f32 *nearest;
    f32 range_sq;
    f32 vehicle_range_sq;
    f32 nearest_dist;
    f32 dist;
    f32 limit;
    f32 *target;
    s32 i;
    s32 in_vehicle;
    Vec4_0055FAE8 tmp;

    if (vars->team == -2) {
        return 0;
    }
    nearest = 0;
    range_sq = vars->r0 * vars->r0;
    vehicle_range_sq = vars->r1 * vars->r1;
    nearest_dist = vehicle_range_sq < range_sq ? range_sq : vehicle_range_sq;
    for (i = 0; i < 8; i++) {
        if (mp_player_objects[i] == 0) {
            continue;
        }
        if (mp_player_objects[i]->team == vars->team) {
            continue;
        }
        if (mp_hero_is_connected(mp_player_objects[i]) == 0) {
            continue;
        }
        in_vehicle = 0;
        target = mp_player_objects[i]->pos;
        if (mp_player_objects[i]->q != 0) {
            target = mp_player_objects[i]->q->pos;
            in_vehicle = func_L39_0055D7F8(target);
        }
        tmp.x = target[0] * 0.0009765625f;
        tmp.y = target[1] * 0.0009765625f;
        tmp.z = target[2] * 0.0009765625f;
        tmp.w = 0.0f;
        dist = vec_distance_squared(from, &tmp);
        limit = in_vehicle ? vehicle_range_sq : range_sq;
        if (dist < nearest_dist && dist < limit) {
            if (coll_line(from, &tmp, 18, target, 0) == 0) {
                nearest_dist = dist;
                nearest = target;
            }
        }
    }
    return nearest;
}
/* localdecomp:end func_L39_0055FAE8 */
