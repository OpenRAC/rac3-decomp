#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"

typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} ArenaObstacleGroupVars;

typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332298;

/* localdecomp:start func_L07_00332CF0 */
#include "vu0.h"
typedef struct { u8 pad[0x18]; u8 *moby; } ArenaSteerCollResult;
extern ArenaSteerCollResult coll_line_result;
extern vu0_v4 world_up_vector __attribute__((section(".sdata")));
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec3_cross(void *, void *, void *);
extern f32 arena_moby_collision_radius(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 arena_is_obstacle(u8 *);
extern f32 arena_obstacle_turn(u8 *, u8 *, f32, f32);
extern f32 arena_wall_turn(u8 *, u8 *, u8 *, f32);

/* Returns the turn an enemy should apply to its heading towards a target, starting from the
   wanted turn angle. A test point 10 units that way is checked: with obstacles active, two lines
   either side of the path steer round a blocking obstacle; otherwise only the arena wall is
   considered. */
f32 arena_steer_turn(u8 *controller, u8 *moby, vu0_v4 *target, f32 turn) {
    vu0_v4 to_target, step, end, side_offset, start, finish;
    s32 has_obstacles;
    f32 target_heading, wanted_heading, radius, result;

    has_obstacles = arena_obstacles_collision_on(controller);
    vec_sub_ba(&to_target, target, moby + 0x10);
    vec_set_length(&to_target, &to_target, 10.0f);
    target_heading = fast_atan2(to_target.x, to_target.y);
    wanted_heading = angle_add(target_heading, turn);
    *(vu0_q *)&end = 0;
    end.x = fast_cos(wanted_heading) * 10.0f;
    end.y = fast_sin(wanted_heading) * 10.0f;
    *(vu0_q *)&step = *(vu0_q *)&end;
    vec_add_ab(&end, moby + 0x10, &step);
    if (!has_obstacles)
        return arena_wall_turn(controller, moby, (u8 *)&end, turn);
    vec3_cross(&side_offset, &step, &world_up_vector);
    radius = arena_moby_collision_radius(moby);
    vec_set_length(&side_offset, &side_offset, radius);
    vec_add_ba(&start, moby + 0x10, &side_offset);
    vec_set_length(&side_offset, moby + 0xC0, radius);
    vec_add_ba(&start, &start, &side_offset);
    vec_add_ab(&finish, &end, &side_offset);
    if (coll_line(&start, &finish, 9, moby, 0) && coll_line_result.moby && arena_is_obstacle(coll_line_result.moby)) {
        result = ((f32 (*)(u8 *, u8 *, void *, f32, f32))arena_obstacle_turn)(moby, coll_line_result.moby, target, target_heading, wanted_heading);
    } else {
        vec_sub_ba(&start, moby + 0x10, &side_offset);
        vec_sub_ab(&finish, &end, &side_offset);
        if (coll_line(&start, &finish, 9, moby, 0) && coll_line_result.moby && arena_is_obstacle(coll_line_result.moby))
            result = ((f32 (*)(u8 *, u8 *, void *, f32, f32))arena_obstacle_turn)(moby, coll_line_result.moby, target, target_heading, wanted_heading);
        else
            result = arena_wall_turn(controller, moby, (u8 *)&end, turn);
    }
    arena_obstacles_collision_off(controller);
    return result;
}
/* localdecomp:end func_L07_00332CF0 */
