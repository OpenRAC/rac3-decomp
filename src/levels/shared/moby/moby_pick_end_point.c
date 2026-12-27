#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_0030D9A8 */
extern void moby_get_end_points(struct Moby *, void *, void *);
extern s32 route_check_points_by_index(u32, void *, void *);
extern s32 FindRouteNodeIndex(u32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern char hero_position[];

/* Picks which of the moby's two end points to use: one that the route check joins to the hero,
   else one that lies on a route node, else the one nearer the hero. The result is raised and
   snapped to the ground. */
void moby_pick_end_point(struct Moby *moby, void *unused, f32 *point_out) {
    vu0_q front;
    vu0_q back;
    struct MobyPickEndPointVars *pvars = moby->pvar;
    s32 node;
    f32 distance;
    moby_get_end_points(moby, &front, &back);
    if (route_check_points_by_index(pvars->moby_index, &front, hero_position) != 0) {
        *(vu0_q *)point_out = front;
    } else if (route_check_points_by_index(pvars->moby_index, &back, hero_position) != 0) {
        *(vu0_q *)point_out = back;
    } else {
        node = FindRouteNodeIndex(pvars->moby_index, &front);
        if (node != -1) {
            *(vu0_q *)point_out = front;
        } else if (FindRouteNodeIndex(pvars->moby_index, &back) != node) {
            *(vu0_q *)point_out = back;
        } else {
            distance = vec_distance_xy(hero_position, &front);
            if (distance < vec_distance_xy(hero_position, &back))
                *(vu0_q *)point_out = front;
            else
                *(vu0_q *)point_out = back;
        }
    }
    point_out[2] += 0.5f;
    point_out[2] = raycast_down_height_front(point_out, 0, 0, 0.5f);
}
/* localdecomp:end func_L19_0030D9A8 */
