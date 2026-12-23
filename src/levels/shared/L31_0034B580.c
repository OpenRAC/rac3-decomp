#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 D_L31_001DD018;
extern float D_L31_001DD09C;
extern float D_L31_001DD0A0;
extern u8 D_L31_001D66B0[8];
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034B580 */
typedef struct {
    u8 pad[0xC0];
    s32 first_group_count;
    s32 second_group_count;
    s32 spline_slot;
    s32 previous_spline_slot;
    s32 cycle_step;
} Vars_0034B580;

typedef struct {
    u8 pad[0x68];
    Vars_0034B580 *vars;
} Moby_0034B580;

extern s32 D_L31_001DD21C;
__asm__(".extern D_L31_001DD21C, 4");
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L31_0034CD18(Moby_0034B580 *);

/* Picks the boss's next path from one of two groups of splines, alternating between the groups:
   a random one, or the group's last one on the final pass of the cycle. Sets the matching state
   (2, or 3 for the last one) and restarts the path. */
void func_L31_0034B580(Moby_0034B580 *moby) {
    Vars_0034B580 *vars = moby->vars;

    vars->previous_spline_slot = vars->spline_slot;
    if (vars->spline_slot >= vars->first_group_count) {
        if (vars->cycle_step == D_L31_001DD21C - 1) {
            vars->spline_slot = vars->first_group_count - 1;
            func_L01_004450F0(moby, 3, -1);
        } else {
            vars->spline_slot = func_00382498(0, vars->first_group_count - 2);
            func_L01_004450F0(moby, 2, -1);
        }
    } else {
        if (vars->cycle_step == D_L31_001DD21C - 1) {
            vars->spline_slot = vars->first_group_count + vars->second_group_count - 1;
            func_L01_004450F0(moby, 3, -1);
        } else {
            vars->spline_slot = func_00382498(vars->first_group_count, vars->first_group_count + vars->second_group_count - 2);
            func_L01_004450F0(moby, 2, -1);
        }
    }
    vars->cycle_step = (vars->cycle_step + 1) % D_L31_001DD21C;
    func_L31_0034CD18(moby);
}
/* localdecomp:end func_L31_0034B580 */
