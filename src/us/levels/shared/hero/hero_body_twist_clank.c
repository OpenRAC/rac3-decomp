#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004EFDD8 */
#include "vu0.h"
extern Springs hero_joint_springs_us;
/* Clank's version of the body twist: sets joint spring targets from the yaw rate and speed in
   state 0x40 and from the remaining turn in state 0x4B and state types 2 and 4. */
void hero_body_twist_clank_us(void) {
    if (hero_us.state == 0x40) {
        f32 c = hero_us.yaw_rate * 9.0f;
        f32 speed;
        f32 neg;
        if (c > 0.7f) c = 0.7f;
        else if (c < -0.7f) c = -0.7f;
        c = c * fabs_asm(c) * 1.25f;
        neg = -c;
        hero_joint_springs_us.unk_1240 = neg * 0.2f;
        speed = hero_us.speed_own_b / 0.0500000045f;
        if (speed > 1.0f) speed = 1.0f;
        if (speed < 0.0f) speed = 0.0f;
        hero_joint_springs_us.unk_1240 *= speed;
        hero_joint_springs_us.unk_10E8 = c;
        hero_joint_springs_us.unk_10E0 = neg * 0.35f;
        hero_joint_springs_us.unk_1198 = c * 1.35f;
        hero_joint_springs_us.unk_1194 = fabs_asm(c) * 0.25f;
    } else if (hero_us.state == 0x4B) {
        f32 c = hero_us.turn_left * 1.6f;
        if (c > 1.25f) c = 1.25f;
        else if (c < -1.25f) c = -1.25f;
        hero_joint_springs_us.unk_1240 = -c * 0.52f;
        if (hero_joint_springs_us.unk_1240 > 0.28f) hero_joint_springs_us.unk_1240 = 0.28f;
        else if (hero_joint_springs_us.unk_1240 < -0.28f) hero_joint_springs_us.unk_1240 = -0.28f;
        hero_joint_springs_us.unk_1198 = c * 1.7f;
        hero_joint_springs_us.unk_10E8 = c * 0.58f;
        if (hero_joint_springs_us.unk_1198 > 0.7f) hero_joint_springs_us.unk_1198 = 0.7f;
        else if (hero_joint_springs_us.unk_1198 < -0.7f) hero_joint_springs_us.unk_1198 = -0.7f;
        hero_joint_springs_us.unk_1194 = fabs_asm(c) * 0.2f;
        if (hero_joint_springs_us.unk_1194 > 0.2f) hero_joint_springs_us.unk_1194 = 0.2f;
        else if (hero_joint_springs_us.unk_1194 < -0.2f) hero_joint_springs_us.unk_1194 = -0.2f;
        hero_joint_springs_us.unk_1190 = fabs_asm(c) * 0.16f;
    } else if (hero_us.state_type == 2 || hero_us.state_type == 4) {
        f32 c = hero_us.turn_left;
        if (c > 1.4f) c = 1.4f;
        else if (c < -1.4f) c = -1.4f;
        hero_joint_springs_us.unk_10E8 = c * 0.29f;
        hero_joint_springs_us.unk_1198 = c * 0.87f;
    }
}
/* localdecomp:end func_L01_004EFDD8 */
