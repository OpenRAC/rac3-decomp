#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_002F8AE0 */
#include "vu0.h"
typedef struct {
    u8 pad[0xAA];
    u16 unk_AA;
} S_002F94F8_8AA8;
extern const struct BoltCoinKinds bolt_coin_kinds_us[];
extern vu0_v4 bolt_coin_spin_quats_us[][2];
extern u8 *moby_array_base_veldin_us;
extern s32 D_L01_001DFBC0_002F8AE0;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} BoltCoinUpdatePoseData;

__asm__(".extern D_L01_001DFBC0_002F8AE0, 16");
/* Works out where a bolt coin sits this frame: advances its spin and places it from its resting
   point, or from the moby it is pinned to. A resting coin whose platform is gone, or that no
   longer touches anything (checked every 8 frames), comes loose and goes to state 1. Writes the
   unoffset position and the rotation to the optional outputs. */
void bolt_coin_update_pose_us(struct Moby *obj, vu0_q *out_pos, vu0_q *out_rot) {
    extern s32 func_L01_002F9520_002F8AE0(S_002F94F8_8AA8 *);
    extern void quat_multiply_us(void *, void *, void *);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void matrix_from_angles_xyz_us(void *, void *);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern u8 *moby_moving_collision_us(void *);
    extern void front_mat3_from_quat_us(void *, void *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    vu0_v4 offset, position, rotation, direction, angles, parent_matrix;
    struct BoltCoinVars *vars = obj->pvar;
    s32 kind = func_L01_002F9520_002F8AE0((S_002F94F8_8AA8 *)obj);
    const struct BoltCoinKinds *settings;
    quat_multiply_us(vars->unk_50, &bolt_coin_spin_quats_us[kind][vars->unk_6D & 1], vars->unk_50);
    quat_multiply_us(vars->unk_10, vars->unk_10, &vars->unk_30);
    quat_multiply_us(&rotation, vars->unk_50, vars->unk_10);
    if (vars->parent) {
        s32 detach;
        u8 *parent;
        qzero(&angles);
        moby_pin_apply(obj, vars->parent, vars, &angles, &position, &angles);
        matrix_from_angles_xyz_us(&parent_matrix, &angles);
        quat_multiply_us(&rotation, &rotation, &parent_matrix);
        quat_rotate_vec_us(&direction, &vars->direction, &parent_matrix);
        if (obj->state == 3) {
            detach = 0;
            parent = vars->parent;
            if (parent == 0 || parent[0x20] == 0xFE || parent[0x20] == 0xFD) {
                detach = 1;
            } else if (((D_L01_001DFBC0_002F8AE0 + (((u8 *)obj - moby_array_base_veldin_us) >> 8)) % 10) == 0) {
                detach = !coll_sphere_push(&obj->position, 0x22, obj, 0.25f);
            }
            if (detach) {
                BoltCoinUpdatePoseData *p;
                moby_set_state(obj, 1, -1);
                qzero(&vars->unk_20);
                vars->unk_20.w = 1.0f;
                p = moby_moving_collision_us(vars->parent);
                if (p) *(vu0_q *)&vars->unk_30 = p->unk_10;
                else qzero(&vars->unk_30);
                vars->parent = 0;
            }
        }
    } else {
        position = vars->pin_position;
        direction = vars->direction;
    }
    front_mat3_from_quat_us(&rotation, obj->matrix);
    kind = func_L01_002F9520_002F8AE0((S_002F94F8_8AA8 *)obj);
    settings = &bolt_coin_kinds_us[kind];
    vec_scale_us(&obj->position.x, (f32 *)&direction, settings->up_offset);
    vec_scale_us((f32 *)&offset, &obj->matrix[0].x, settings->axis_offset);
    vec_add_ba(&obj->position, &obj->position, &offset);
    vec_add_ab(&obj->position, &obj->position, &position);
    if (out_pos) *out_pos = *(vu0_q *)&position;
    if (out_rot) *out_rot = *(vu0_q *)&rotation;
}
/* localdecomp:end func_L01_002F8AE0 */
