#include "common.h"

typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} Grp_003326D8;

typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332298;

/* localdecomp:start func_L07_00332CF0 */
#include "vu0.h"
typedef struct { u8 pad[0x18]; u8 *moby; } Hit_00332CF0;
extern Hit_00332CF0 D_L07_001E8C00;
extern vu0_v4 D_L07_001D9AE0 __attribute__((section(".sdata")));
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_L07_00333858(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L07_00333878(u8 *);
extern f32 func_L07_003330E8(u8 *, u8 *, f32, f32);
extern f32 func_L07_00332F90(u8 *, u8 *, u8 *, f32);

/* Returns the turn an enemy should apply to its heading towards a target, starting from the
   wanted turn angle. A test point 10 units that way is checked: with obstacles active, two lines
   either side of the path steer round a blocking obstacle; otherwise only the arena wall is
   considered. */
f32 func_L07_00332CF0(u8 *controller, u8 *moby, vu0_v4 *target, f32 turn) {
    vu0_v4 to_target, step, end, side_offset, start, finish;
    s32 has_obstacles;
    f32 target_heading, wanted_heading, radius, result;

    has_obstacles = func_L07_00332A90(controller);
    vec_sub_ba(&to_target, target, moby + 0x10);
    func_0038CF68(&to_target, &to_target, 10.0f);
    target_heading = func_0038D160(to_target.x, to_target.y);
    wanted_heading = func_0038DAB8(target_heading, turn);
    *(vu0_q *)&end = 0;
    end.x = func_0038D098(wanted_heading) * 10.0f;
    end.y = func_0038D0B0(wanted_heading) * 10.0f;
    *(vu0_q *)&step = *(vu0_q *)&end;
    vec_add_ab(&end, moby + 0x10, &step);
    if (!has_obstacles)
        return func_L07_00332F90(controller, moby, (u8 *)&end, turn);
    func_0038CE90(&side_offset, &step, &D_L07_001D9AE0);
    radius = func_L07_00333858(moby);
    func_0038CF68(&side_offset, &side_offset, radius);
    vec_add_ba(&start, moby + 0x10, &side_offset);
    func_0038CF68(&side_offset, moby + 0xC0, radius);
    vec_add_ba(&start, &start, &side_offset);
    vec_add_ab(&finish, &end, &side_offset);
    if (func_003D3CB0(&start, &finish, 9, moby, 0) && D_L07_001E8C00.moby && func_L07_00333878(D_L07_001E8C00.moby)) {
        result = ((f32 (*)(u8 *, u8 *, void *, f32, f32))func_L07_003330E8)(moby, D_L07_001E8C00.moby, target, target_heading, wanted_heading);
    } else {
        vec_sub_ba(&start, moby + 0x10, &side_offset);
        vec_sub_ab(&finish, &end, &side_offset);
        if (func_003D3CB0(&start, &finish, 9, moby, 0) && D_L07_001E8C00.moby && func_L07_00333878(D_L07_001E8C00.moby))
            result = ((f32 (*)(u8 *, u8 *, void *, f32, f32))func_L07_003330E8)(moby, D_L07_001E8C00.moby, target, target_heading, wanted_heading);
        else
            result = func_L07_00332F90(controller, moby, (u8 *)&end, turn);
    }
    func_L07_00332BE0(controller);
    return result;
}
/* localdecomp:end func_L07_00332CF0 */
