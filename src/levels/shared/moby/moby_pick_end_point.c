#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0030D9A8 */
extern void moby_get_end_points(u8 *, void *, void *);
extern s32 route_check_points_by_index(u32, void *, void *);
extern s32 FindRouteNodeIndex(u32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern char hero_position[];

/* Picks which of the moby's two end points to use: one that the route check joins to the hero,
   else one that lies on a route node, else the one nearer the hero. The result is raised and
   snapped to the ground. */
void moby_pick_end_point(u8 *moby, void *unused, f32 *point_out) {
    u128_t front;
    u128_t back;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 node;
    f32 distance;
    moby_get_end_points(moby, &front, &back);
    if (route_check_points_by_index(*(u32 *)(pvars + 0x74), &front, hero_position) != 0) {
        *(u128_t *)point_out = front;
    } else if (route_check_points_by_index(*(u32 *)(pvars + 0x74), &back, hero_position) != 0) {
        *(u128_t *)point_out = back;
    } else {
        node = FindRouteNodeIndex(*(u32 *)(pvars + 0x74), &front);
        if (node != -1) {
            *(u128_t *)point_out = front;
        } else if (FindRouteNodeIndex(*(u32 *)(pvars + 0x74), &back) != node) {
            *(u128_t *)point_out = back;
        } else {
            distance = vec_distance_xy(hero_position, &front);
            if (distance < vec_distance_xy(hero_position, &back))
                *(u128_t *)point_out = front;
            else
                *(u128_t *)point_out = back;
        }
    }
    point_out[2] += 0.5f;
    point_out[2] = raycast_down_height_front(point_out, 0, 0, 0.5f);
}
/* localdecomp:end func_L19_0030D9A8 */
