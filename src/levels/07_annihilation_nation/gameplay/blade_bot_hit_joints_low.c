#include "common.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/blade_bot_hit_joints_low.h"

/* localdecomp:start func_L07_003CDE48 */
extern s32 ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern int hit_list_has_hero(int n);

/* Applies the damage spheres at joints 4 and 5 and counts a hit if either reaches the hero. */
void blade_bot_hit_joints_low(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 flags = vars[0x5F] ? 0x10001 : 1;

    if (hit_list_has_hero(ball_damage_pushed_at_joint(moby, 4, 0.3f, flags, (f32)vars[0x44], 2.0f, 0, 1, 0)) != 0) {
        vars[0x406]++;
    } else if (hit_list_has_hero(ball_damage_pushed_at_joint(moby, 5, 0.5f, flags, (f32)vars[0x44], 2.0f, 0, 1, 0)) != 0) {
        vars[0x406]++;
    }
}
/* localdecomp:end func_L07_003CDE48 */

/* localdecomp:start func_L07_003CDF40 */
extern s32 ball_damage_pushed_at_joint_003CDF40(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern int hit_list_has_hero(int n);

/* Applies the damage spheres at joints 8, 7 and 6 and counts a hit if one reaches the hero. */
void blade_bot_hit_joints_high(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 flags = vars[0x5F] ? 0x10001 : 1;

    if (hit_list_has_hero(ball_damage_pushed_at_joint_003CDF40(moby, 8, 0.75f, flags, (f32)vars[0x44], 2.5f, 0, 1, 0)) != 0 ||
        hit_list_has_hero(ball_damage_pushed_at_joint_003CDF40(moby, 7, 0.45f, flags, (f32)vars[0x44], 2.5f, 0, 1, 0)) != 0 ||
        hit_list_has_hero(ball_damage_pushed_at_joint_003CDF40(moby, 6, 0.25f, flags, (f32)vars[0x44], 2.5f, 0, 1, 0)) != 0) {
        vars[0x406]++;
    }
}
/* localdecomp:end func_L07_003CDF40 */
