#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_offset_along_gravity.h"

/* localdecomp:start func_L01_00451388 */
extern void offset_down_gravity_00451388(void *);

/* Calls `offset_down_gravity` at the moby's position, passing on the other arguments: probably out = in
   moved by a distance along gravity, a negative distance moving up. */
void moby_offset_along_gravity(void *moby) {
    offset_down_gravity_00451388((u8 *)moby + 0x10);
}
/* localdecomp:end func_L01_00451388 */

/* localdecomp:start func_L01_004513A8 */
typedef int Q_004513A8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004513A8;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern u8 level_gravity_point;
extern V_004513A8 coll_hit_point_l01;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void offset_down_gravity(void *, void *, void *, f32);
extern f32 vec_distance(void *, void *);

/* Casts a line from just above the point towards the ground and returns the point's height above
   what it hits. out, when given, receives the hit point, or the point itself on a miss; a miss
   returns z on ordinary levels and the distance to the far end of the line otherwise. */
f32 height_above_ground(V_004513A8 *point, void *ignore_moby, V_004513A8 *ground_point) {
    V_004513A8 cast_end;
    V_004513A8 cast_start;
    f32 end_distance;
    f32 height;
    if (level_custom_gravity == 0) {
        *(Q_004513A8 *)&cast_start = *(Q_004513A8 *)point;
        *(Q_004513A8 *)&cast_end = *(Q_004513A8 *)point;
        cast_start.z += 0.5f;
        cast_end.z = 0.01f;
        if (coll_line(&cast_start, &cast_end, 2, ignore_moby, 0) != 0) {
            if (ground_point != 0) {
                *(Q_004513A8 *)ground_point = *(Q_004513A8 *)&coll_hit_point_l01;
            }
            return point->z - ((f32 *)&coll_hit_point_l01)[2];
        }
        if (ground_point != 0) {
            *(Q_004513A8 *)ground_point = *(Q_004513A8 *)point;
        }
        return point->z;
    }
    *(Q_004513A8 *)&cast_end = *(Q_004513A8 *)&level_gravity_point;
    if (gravity_cylinder_mode != 0) {
        *(Q_004513A8 *)&cast_end = *(Q_004513A8 *)point;
        offset_down_gravity(&cast_end, &cast_end, &cast_end, -10.0f);
    }
    offset_down_gravity(point, &cast_start, point, -0.5f);
    end_distance = vec_distance(point, &cast_end);
    if (coll_line(&cast_start, &cast_end, 2, ignore_moby, 0) != 0) {
        if (ground_point != 0) {
            *(Q_004513A8 *)ground_point = *(Q_004513A8 *)&coll_hit_point_l01;
        }
        height = vec_distance(point, &coll_hit_point_l01);
        if (end_distance < vec_distance(&coll_hit_point_l01, &cast_end)) {
            height = -height;
        }
        return height;
    }
    if (ground_point != 0) {
        *(Q_004513A8 *)ground_point = *(Q_004513A8 *)point;
    }
    return end_distance;
}
/* localdecomp:end func_L01_004513A8 */

LINKER_REMNANT("asm/levels", func_L01_00451578);
