#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_003A5B00 */
/* Returns the side-view heading from the moby towards pos: 0 if pos has the larger x, pi
   otherwise. */
f32 side_heading_to(struct Moby *moby, f32 *pos) {
    if (pos[0] > moby->position.x) {
        return 0.0f;
    }
    return 3.1415927f;
}
/* localdecomp:end func_L31_003A5B00 */

/* localdecomp:start func_L31_003A5B30 */
#include "vu0.h"
extern f32 vidcomic_enemy_ledge_probe_distance;
__asm__(".extern D_L31_001DE980, 4");
extern f32 vidcomic_enemy_ledge_probe_height;
__asm__(".extern D_L31_001DE9A0, 4");
extern f32 vidcomic_enemy_body_radius;
__asm__(".extern D_L31_001DE9B0, 4");
extern vu0_v4 coll_hit_point_vidcomic_l31;
extern u8 *coll_sphere_mobys_vidcomic[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 moby_is_vidcomic_platform(u8 *);
extern s32 platform_box_edge_point(u8 *, void *, void *, f32);

/* Returns 1 if there is something to stand on just ahead of the enemy: ground near its own
   height, or a suitable moby there. */
s32 vidcomic_enemy_has_ground_ahead(struct Moby *moby) {
    struct VidcomicEnemyHasGroundAheadVars *vars = moby->pvar;
    vu0_v4 top;
    vu0_v4 bottom;
    vu0_v4 probe;
    vu0_v4 hit_point;
    f32 half_height;
    f32 ahead_x;
    f32 step;
    f32 x;
    s32 found_count;
    s32 i;
    u8 *other;

    top = moby->position;
    x = top.x;
#ifdef VERSION_KR
    if (vars->unk_180 <= moby->position.x) {
        ahead_x = x - vidcomic_enemy_ledge_probe_distance;
    } else {
        ahead_x = x + vidcomic_enemy_ledge_probe_distance;
    }
#else
    if (moby->position.x < vars->unk_180) {
        step = vidcomic_enemy_ledge_probe_distance;
        ahead_x = x + step;
    } else {
        step = -vidcomic_enemy_ledge_probe_distance;
        ahead_x = x + step;
    }
#endif
    top.x = ahead_x;
    bottom = top;
    probe = top;
    half_height = vidcomic_enemy_ledge_probe_height * 0.5f;
    top.z += half_height;
    bottom.z -= half_height;
    if (coll_line(&top, &bottom, 2, moby, 0) != 0
        && fabs_asm(coll_hit_point_vidcomic_l31.z - moby->position.z) < vidcomic_enemy_body_radius) {
        return 1;
    }
    found_count = ball_damage(&probe, 0, moby, 0, vidcomic_enemy_body_radius);
    if (found_count != 0) {
        for (i = 0; i < found_count; i++) {
            other = coll_sphere_mobys_vidcomic[i];
            if (moby_is_vidcomic_platform(other) != 0 && platform_box_edge_point(other, &hit_point, &probe, vidcomic_enemy_body_radius) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L31_003A5B30 */
