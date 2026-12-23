#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
typedef struct {
    Vec4 m[4];
} Mtx4;

extern s32 cutscene_scene_frame[];
extern u8 cutscene_joint_trail_points_holostar[];
extern void moby_joint_matrix(void *, s32, Mtx4 *);
extern void math_lerp_vec4(void *, void *, void *, f32);

/* localdecomp:start func_L23_00406AC0 */
/* Keeps a six-point position history for each of the moby's first nine joints. At cutscene time
   1 it fills every slot with the current position; until time 0xFA it eases each point toward
   the one before it and stores the new joint position first. */
void cutscene_joint_trails_update(void *moby) {
    Mtx4 matrix;
    Vec4 previous;
    Vec4 current;
    s32 joint;
    s32 slot;
    s32 init_joint;
    s32 init_slot;
    s32 stride;
    Vec4 *point;
    Vec4 *fill;
    Vec4 *history_row;
    Vec4 (*history)[6];

    if (cutscene_scene_frame[0] == 1) {
        for (init_joint = 0; init_joint < 9; init_joint++) {
            moby_joint_matrix(moby, init_joint, &matrix);
            fill = (Vec4 *)(cutscene_joint_trail_points_holostar + init_joint * 0x60);
            for (init_slot = 0; init_slot < 6; init_slot++) {
                *fill++ = matrix.m[3];
            }
        }
    } else if (cutscene_scene_frame[0] < 0xFA) {
        history = (Vec4 (*)[6])cutscene_joint_trail_points_holostar;
        stride = 0x60;
        for (joint = 0; joint < 9; joint++) {
            history_row = (Vec4 *)((u8 *)history + joint * stride);
            for (slot = 5; slot > 0; slot--) {
                point = (Vec4 *)((u8 *)history + joint * stride) + slot;
                previous = history_row[slot - 1];
                current = history_row[slot];
                math_lerp_vec4(point, &previous, &current, 0.85f);
            }
            moby_joint_matrix(moby, joint, &matrix);
            history[joint][0] = matrix.m[3];
        }
    }
}
/* localdecomp:end func_L23_00406AC0 */

/* localdecomp:start func_L23_00406C48 */
extern s32 cutscene_scene_frame[];
extern u8 cutscene_joint_trail_points_holostar[];
extern void moby_joint_matrix(void *, s32, Mtx4 *);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* Draws a glowing arc along each of the nine joint position histories while the cutscene time is
   in [0x8E, 0xFA). */
void cutscene_joint_trails_draw(void *moby) {
    Mtx4 matrix;
    Vec4 joint_pos;
    s32 i;

    if ((u32)(cutscene_scene_frame[0] - 0x8E) < 0x6C) {
        for (i = 0; i < 9; i++) {
            moby_joint_matrix(moby, i, &matrix);
            joint_pos = matrix.m[3];
            fx_arc_glow((u8 *)&joint_pos, cutscene_joint_trail_points_holostar + i * 0x60, 0x10050525, 6, 0.0f, 0.05f);
        }
    }
}
/* localdecomp:end func_L23_00406C48 */
