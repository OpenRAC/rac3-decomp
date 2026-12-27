#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
/*
 * NTSC-U version of `arena_blade_enemy_orient` in
 * src/levels/07_annihilation_nation/vehicles/arena_hover_enemy_bob.c: 60 Hz motion constants.
 */
#include "common.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
/* localdecomp:start func_L07_003BC670 */
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x2A8];
    /* 0x2A8 */ s32 unk_2A8;
} ArenaBladeEnemyOrientVarsView;

/* Tilts the bladed enemy from how far it moved since old_position, turns it toward its travel or
   target direction and drives the joint layer that looks at the target. */
void arena_blade_enemy_orient_us(u8 *self, f32 *target) {
    extern f32 vec3_dot_us(void *, void *);
    extern f32 angle_wrap_us(f32);
    extern void quat_from_axis_rotation_us(float *, s32, float);
    extern void quat_multiply_us(void *, void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_between_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void angle_approach(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[4] __attribute__((aligned(16)));
    u8 *vars = ((struct Moby *)self)->pvar;
    f32 angle;
    u8 *position = self + 0x10;
    vec_sub_ba(delta, self + 0x10, target);
    angle = angle_wrap_us(vec3_dot_us(delta, self + 0xC0) / 0.3f);
    quat_from_axis_rotation_us(rotation, 1, angle);
    quat_multiply_us(vars + 0x2D0, vars + 0x2D0, rotation);
    if (((struct ArenaBladeEnemyOrientVars *)vars)->unk_188 & 0x10) {
        if (self[0x42] == 7) {
            if (dist2_xy(target, position) > 0.0001f) {
                angle = fast_atan2_us(((struct Moby *)self)->position.x - target[0], ((struct Moby *)self)->position.y - target[1]);
                if (angle_between_us(((struct Moby *)self)->rotation.z, angle) > 1.5707963705062866f) angle = angle_add_us(angle, 3.1415927410125732f);
                angle_approach((f32 *)(self + 0xF8), (f32 *)(vars + 0x204), 0, angle, ((struct ArenaBladeEnemyOrientVars *)vars)->accel, ((struct ArenaBladeEnemyOrientVars *)vars)->top, ((struct ArenaBladeEnemyOrientVars *)vars)->mode);
            }
        } else {
            if (dist2_xy(target, position) > 0.0001f) {
                angle = fast_atan2_us(((struct Moby *)self)->position.x - target[0], ((struct Moby *)self)->position.y - target[1]);
                if (angle_between_us(fast_atan2_us(((struct ArenaBladeEnemyOrientVars *)vars)->unk_130 - ((struct Moby *)self)->position.x, ((struct ArenaBladeEnemyOrientVars *)vars)->unk_134 - ((struct Moby *)self)->position.y), angle) > 1.5707963705062866f) angle = angle_add_us(angle, 3.1415927410125732f);
                angle_approach((f32 *)(self + 0xF8), (f32 *)(vars + 0x204), 0, angle, ((struct ArenaBladeEnemyOrientVars *)vars)->accel, ((struct ArenaBladeEnemyOrientVars *)vars)->top, ((struct ArenaBladeEnemyOrientVars *)vars)->mode);
            }
            ((struct ArenaBladeEnemyOrientVars *)vars)->angle = angle_sub_us(fast_atan2_us(((struct ArenaBladeEnemyOrientVars *)vars)->unk_130 - ((struct Moby *)self)->position.x, ((struct ArenaBladeEnemyOrientVars *)vars)->unk_134 - ((struct Moby *)self)->position.y), ((struct Moby *)self)->rotation.z);
            if (((struct ArenaBladeEnemyOrientVars *)vars)->angle > 1.5707963705062866f) ((struct ArenaBladeEnemyOrientVars *)vars)->angle = 1.5707963705062866f;
            else if (((struct ArenaBladeEnemyOrientVars *)vars)->angle < -1.5707963705062866f) ((struct ArenaBladeEnemyOrientVars *)vars)->angle = -1.5707963705062866f;
        }
    } else ((ArenaBladeEnemyOrientVarsView *)vars)->unk_2A8 = 0;
    joint_layer_drive(self, vars + 0x240, 2, 0.01f, 0.3f);
}
/* localdecomp:end func_L07_003BC670 */
