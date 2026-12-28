#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(struct Moby *, struct TyhrranoidThreeEyedVars *);
extern u8 *shape_group_table_marcadia_us;
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern void matrix_to_angles_us(void *, void *);


/* localdecomp:start func_L04_00363210 */

extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern f32 tyhrranoid_three_eyed_leap_forward_speed_us;
extern f32 tyhrranoid_three_eyed_leap_rise_speed_us;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame_us;
extern s32 tyhrranoid_three_eyed_leap_sequence_us;
__asm__(".extern D_L04_001DD788, 4");
__asm__(".extern D_L04_001DD78C, 4");
__asm__(".extern D_L04_001DD77C, 4");
__asm__(".extern D_L04_001DD778, 4");
extern u8 *cuboid_table_us;
__asm__(".extern D_L04_001DFF00, 16");
__asm__(".extern D_L04_001DFACC, 16");
extern u8 coll_result_normal_us[];

extern void nav_goal_set_point(void *, void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 vec_length_xy_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_anim_cut_us(void *, s32, s32);
extern s32 walker_turn_towards(void *, f32);
extern void nav_goal_update_us(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern void walker_frame_move_to(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} TyhrranoidThreeEyedMoveToPointEnt1;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} TyhrranoidThreeEyedMoveToPointEnt2;

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedMoveToPointData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedMoveToPointRp2;


typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} TyhrranoidThreeEyedMoveToPointShapeGroupTableMarcadia;


/* Moves to a goal point, choosing from the area's points ones that lie farther from the target.
   Leaps off a ledge if the ground ahead drops away (state 0x1B); on arrival switches to state
   0x12 or 0xD and returns 1. */
s32 tyhrranoid_three_eyed_move_to_point_us(struct Moby *m) {
    struct TyhrranoidThreeEyedVars *pv = m->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *row;
    u8 *rp;
    u8 *rp2;
    u8 *ent1;
    u8 *ent2;
    struct HeroPosition *s0;
    s32 i1;
    s32 i2;
    s32 idx;
    s32 flag;
    f32 d0;
    f32 ang;
    f32 r;
    f32 g;
    f32 f1v;
    f32 f0v;
    TyhrranoidLedgeProbe s;
    vu0_v4 q;

    if (moby_state_entered(m) != 0) {
        if (pv->unk_4E4 != 0) {
            if ((m->mode_flags & 0x100) != 0 && level_current_us != 0x16) {
                matrix_to_angles_us(m->matrix, &m->rotation);
                m->mode_flags &= 0xFEFF;
            }
        }
        if (m->behavior == 4 || (level_current_us == 0x1D && pv->unk_4D8 != 0)) {
            idx = pv->area_index_4D4;
            if (idx != -1) {
                row = shape_group_table_marcadia_us + idx * 0x30;
                if (row->unk_32 != 0) {
                    *(vu0_q *)&pv->start_position = *(vu0_q *)&((Cuboid *)(cuboid_table_us + (*row->unk_40 << 7)))->position;
                    {
                        for (i1 = 0; i1 < ((TyhrranoidThreeEyedMoveToPointData *)(rp = shape_group_table_marcadia_us + pv->area_index_4D4 * 0x30))->unk_32; i1++) {
                            ent1 = cuboid_table_us + (((s32 *)(((TyhrranoidThreeEyedMoveToPointShapeGroupTableMarcadia *)(shape_group_table_marcadia_us + pv->area_index_4D4 * 0x30))->unk_40))[i1] << 7);
                            d0 = vec_distance_xy_us(ent1 + 0x30, &pv->target_info.position);
                            if (vec_distance_xy_us(&pv->start_position, &pv->target_info.position) < d0 || vec_distance_xy_us(&m->position, &pv->start_position) < 2.0f) {
                                if (2.0f < vec_distance_xy_us(&m->position, ent1 + 0x30)) {
                                    *(vu0_q *)&pv->start_position = ((TyhrranoidThreeEyedMoveToPointEnt1 *)ent1)->unk_30;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            idx = pv->area_index_38C;
            if (idx != -1) {
                row = shape_group_table_marcadia_us + idx * 0x30;
                if (row->unk_32 != 0) {
                    *(vu0_q *)&pv->start_position = *(vu0_q *)&((Cuboid *)(cuboid_table_us + (*row->unk_40 << 7)))->position;
                    {
                        for (i2 = 0; i2 < ((TyhrranoidThreeEyedMoveToPointRp2 *)(rp2 = shape_group_table_marcadia_us + pv->area_index_38C * 0x30))->unk_32; i2++) {
                            ent2 = cuboid_table_us + (((s32 *)(((TyhrranoidThreeEyedMoveToPointShapeGroupTableMarcadia *)(shape_group_table_marcadia_us + pv->area_index_38C * 0x30))->unk_40))[i2] << 7);
                            d0 = vec_distance_xy_us(ent2 + 0x30, &pv->target_info.position);
                            if (vec_distance_xy_us(&pv->start_position, &pv->target_info.position) < d0 || vec_distance_xy_us(&m->position, &pv->start_position) < 2.0f) {
                                if (2.0f < vec_distance_xy_us(&m->position, ent2 + 0x30)) {
                                    *(vu0_q *)&pv->start_position = ((TyhrranoidThreeEyedMoveToPointEnt2 *)ent2)->unk_30;
                                }
                            }
                        }
                    }
                }
            }
        }
        s.position = pv->start_position;
        nav_goal_set_point(m, &s, &pv->nav_goal.waypoint.x);
        walker_set_params(m, 0.00444444455f, 0.100000009f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (m->cur_seq != 3) {
            moby_anim_blend_us(m, 3, 0, (rand_int_us(4, 6)));
        }
    }
    s.position = m->position;
    s.d.x = fast_cos_us(m->rotation.z);
    s.d.y = fast_sin_us(m->rotation.z);
    s.d.z = 0.0f;
    vec_add_ab(&s.position, &s.position, &s.d);
    s.a = s.position;
    s.b = s.position;
    s.a.z = 0.01f;
    s.b.z += 3.0f;
    r = raycast_down_height_us(&s, 0x22, 0, 0.5f);
    flag = 0;
    if (r < m->position.z && pv->walker.step_down < fabs_asm(r - m->position.z)) {
        s.d.x = fast_cos_us(m->rotation.z) * 3.0f;
        s.d.y = fast_sin_us(m->rotation.z) * 3.0f;
        s.d.z = 0.0f;
        vec_add_ab(&s.position, &m->position, &s.d);
        r = raycast_down_height_us(&s, 0x22, 0, 6.0f);
        g = m->position.z - 14.0f;
        *(vu0_q *)&q = *(vu0_q *)coll_result_normal_us;
        ang = fast_atan2_us(q.z, vec_length_xy_us(&q));
        flag = 2;
        if (g < r && ang < DEG_TO_RAD(70.0f)) {
            flag = 1;
        }
    }
    if (flag != 0) {
        if (level_current_us != 0x16 && pv->unk_4E4 == 0) {
            vec_scale_us(&pv->walker.velocity, m->matrix, tyhrranoid_three_eyed_leap_forward_speed_us * NTSC_FRAME_TIME);
            f1v = tyhrranoid_three_eyed_leap_forward_speed_us * NTSC_FRAME_TIME;
            f0v = tyhrranoid_three_eyed_leap_rise_speed_us * NTSC_FRAME_TIME;
            pv->launcher = 0;
            *(s32 *)&pv->walker.ground_z = 0;
            pv->walker.ground_moby = 0;
            pv->walker.ground_surface = 0;
            qzero(&pv->walker.ground_normal);
            pv->walker.ground_material = -1;
            pv->walker.speed = f1v;
            pv->appear_scale = 1.0f;
            pv->walker.velocity.z = f0v;
            moby_set_state(m, 0x1B, 8);
            moby_anim_cut_us(m, tyhrranoid_three_eyed_leap_sequence_us, (s32)tyhrranoid_three_eyed_leap_takeoff_frame_us);
            return 1;
        }
    }
    s0 = &pv->start_position;
    if (vec_distance_xy_us(&m->position, s0) <= 0.5f) {
        if (pv->unk_308 != 0) {
            walker_turn_towards(m, pv->yaw);
        }
        if (tyhrranoid_three_eyed_target_behind_post(m, pv) != 0) {
            moby_set_state(m, 0x12, -1);
        } else {
            moby_set_state(m, 0xD, -1);
        }
        return 1;
    }
    if (pv->unk_4E4 == 0) {
        s0 = &pv->nav_goal.waypoint.x;
        nav_goal_update_us(m, s0, 0, 0);
        walker_step_facing_point(m, s0);
        if (pv->walker.speed < pv->walker.max_speed * 0.8f) {
            pv->nav_goal.stuck_frames = pv->nav_goal.stuck_frames + 1;
        }
    } else {
        walker_frame_move_to(m, s0);
    }
    return 0;
}
/* localdecomp:end func_L04_00363210 */
