#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `bolt_coin_update` in
 * src/levels/shared/gameplay/pickups/bolt_coin_spin_init.c: rates at 60 Hz (0.00432 -> 0.003, 0.16
 * -> 0.133333, 0.02 -> 0.0138889), frame counts not scaled by 5/6.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_enemies.h"

extern const BoltCoinKind D_L01_002BE708_002F7930[];
extern void quat_from_axis_rotation_us(float *, s32, float);

/* localdecomp:start func_L01_002F7930 */
typedef struct {
    vu0_v4 home;                /* 0x00 */
    vu0_v4 rot;                 /* 0x10 */
    vu0_v4 spin;                /* 0x20 */
    vu0_v4 vel;                 /* 0x30 */
    vu0_v4 up;                  /* 0x40 */
    vu0_v4 tilt;                /* 0x50 */
    f32 radius;                 /* 0x60 */
    u8 *hit;                    /* 0x64 */
    u8 *target;                 /* 0x68 */
    u8 landed;                  /* 0x6C */
    u8 flags;                   /* 0x6D */
    u8 hop_len;                 /* 0x6E */
    u8 hop;                     /* 0x6F */
    f32 curve_pitch;                    /* 0x70 */
    f32 curve_yaw;                    /* 0x74 */
    f32 floor;                  /* 0x78 */
} BoltCoinVars;
typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ s32 bolts;
} P_2F78B0;
extern struct Hero D_001A4BE0_002F78B0;
extern vu0_v4 hero_pickup_point_us;
extern struct CollResult coll_result_us[];
extern Kind D_L01_002BE708_002F78B0[];
extern P_2F78B0 D_00142660_002F78B0;
extern u8 *moby_array_end_veldin_us;
__asm__(".extern D_L01_001E00A0, 4");
extern struct Moby *D_L01_001E0020_002F78B0;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags_us[];
extern u8 D_L01_001DFF00_002F7930[] __attribute__((section(".sdata")));
extern struct CheckpointLiveRecord checkpoint_live_record_us;
extern struct CheckpointSavedRecord checkpoint_saved_record_us;

/* The bolt's update: spawn, hop, rest, hop in place, pulled to the hero. The f31 check that ends
 * cases 1-3 is written out where each branch returns; gcc cross-jumps the copies into one. */
void bolt_coin_update_us(struct Moby *self) {
    extern void bolt_pickup_collect_us(u8 *);
    extern void bolt_coin_update_pose_us(u8 *, vu0_q *, vu0_q *);
    extern s32 bolt_coin_start_collect_us(u8 *, u8 *, s32, f32, f32);
    extern void bolt_coin_spawn_glints_us(void *, s32);
    extern s32 bolt_coin_kind();
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 collision_hit_material_us(void);
    extern void fe_func_0038CDF8(f32 *, f32 *, f32 *, f32);
    extern f32 vec_length_us(void *);
    extern f32 vec_length_xy_us(void *);
    extern f32 lensq_cc2e8(u8 *);
    extern f32 vec_distance_squared(void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void vec4_transform_us(void *, void *, void *);
    extern f32 fe_func_0038D160(f32, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void quat_multiply_us(void *, void *, void *);
    extern void quat_nlerp_shortest_us(void *, void *, void *, f32);
    extern void front_mat3_from_quat_us(void *, void *);
    extern void mat3_rotate_by_quat(void *, void *, void *, void *, void *, void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern void moby_remove_us(void *);
    extern void moby_pack_render_fields_us(void *, s32, s32, s32, s32);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern void get_moby_color_us(void *, s32 *, s32 *, s32 *);
    extern s32 fe_func_00382468(s32);
    extern f32 rand_range_us(f32, f32);
    extern void moby_set_state(u8 *, s32, s32);
    extern void matrix_from_angles_xyz_us(void *, void *);
    extern f32 approach_float_us(f32 *, f32, f32);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void matrix_to_angles_us(void *, void *);
    extern void vec_clamp_length_us(float *, float);
    extern u8 *moby_moving_collision_us(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    extern void moby_set_colour_packed(u8 *, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    BoltCoinVars *st = *(BoltCoinVars **)&self->pvar;
    vu0_v4 a;           /* 0x00 */
    vu0_v4 b;           /* 0x10 */
    vu0_v4 c;           /* 0x20 */
    vu0_v4 q1;          /* 0x30 */
    vu0_v4 q2;          /* 0x40 */
    s32 rx, ry, rz;      /* 0x50 */

    f32 d, t, ang;
    s32 n, hit;
    u8 f;

    switch (self->state) {
    case 0:
        bolt_coin_spin_init();
        moby_set_state((u8 *)self, 3, -1);
        self->metal_dist = 10;
        self->mode_flags |= 0x100;
        self->update_dist = 0x20;
        *(u16 *)&self->draw_dist = 0x20;
        st->flags = 0;
        if (fe_func_00382468(2) == 0) {
            st->flags |= 1;
        }
        vec_set_length_us(&a, &self->matrix[2], 0.200000003f);
        vec_add_ab(&a, &a, &self->position);
        vec_set_length_us(&b, &self->matrix[2], -3.0f);
        vec_add_ab(&b, &b, &self->position);
        hit = coll_line_us(&a, &b, 0x22, 0, 0);
        if (st->landed == 0 && hit != 0) {
            qzero(&c);
            c.y = fe_func_0038D160(coll_result_us->normal.z, vec_length_xy_us(&coll_result_us->normal));
            c.y = angle_add_us(c.y, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].pitch);
            c.z = fe_func_0038D160(coll_result_us->normal.x, coll_result_us->normal.y);
            quat_from_axis_rotation_us((f32 *)&q1, 1, c.y);
            quat_from_axis_rotation_us((f32 *)&q2, 2, c.z);
            quat_multiply_us(&st->rot, &q1, &q2);
            quat_from_axis_rotation_us((f32 *)&st->tilt, 0, 0.0f);
            vec_set_length_us(&st->up, &coll_result_us->normal, 1.0f);
            if (st->flags & 1) {
                quaternion_from_axis_angle_us(&st->vel, &st->up, -D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            } else {
                quaternion_from_axis_angle_us(&st->vel, &st->up, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            }
            *(vu0_q *)&st->home = *(vu0_q *)&coll_result_us->pos;
            if (coll_result_us->moby != 0 && moby_moving_collision_us(coll_result_us->moby) != 0) {
                st->hit = coll_result_us->moby;
                moby_pin_set(self, st->hit, st, &c, st, &c);
            }
        } else {
            st->home = self->position;
            quat_from_axis_rotation_us((f32 *)&st->rot, 2, 0.0f);
            quat_from_axis_rotation_us((f32 *)&st->tilt, 0, 0.0f);
            if (st->flags & 1) {
                quat_from_axis_rotation_us((f32 *)&st->vel, 2, -D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            } else {
                quat_from_axis_rotation_us((f32 *)&st->vel, 2, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            }
        }
        st->floor = self->position.z;
        moby_set_colour_packed((u8 *)self, 0x80181010);
        get_moby_color_us(self, &rx, &ry, &rz);
        moby_pack_render_fields_us(self, 0, 13, 0, 0);
        moby_set_colour((u8 *)self, rx, ry, rz);
        self->scale = ((struct MobyClass *)*(u8 **)&self->pclass)->scale * D_L01_002BE708_002F78B0[bolt_coin_kind(self)].scale;
        return;
    case 1:
        {
        f32 dd = dist2_xy(&self->position, &D_001A4BE0_002F78B0.pos);
        f = st->flags;
        if (!(f & 4) && dd < D_001A4BE0_002F78B0.pickup_reach * D_001A4BE0_002F78B0.pickup_reach && fabs_asm(self->position.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.pickup_reach_up) {
            st->flags = f | 4;
        }
        }
        st->vel.z -= 0.003f;
        vec_add_ab(&self->position, &self->position, &st->vel);
        mat3_rotate_by_quat(&self->matrix[0], &self->matrix[1], &self->matrix[2], &self->matrix[0], &self->matrix[1], &self->matrix[2], &st->spin);
        if (self->position.z < st->floor - 2.0f && self->position.z < D_001A4BE0_002F78B0.pos.z - 2.0f) {
            bolt_coin_start_collect_us((u8 *)self, (u8 *)D_001A4BE0_002F78B0.body_moby, 0, rand_range_us(-(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME), 0.0f);
        } else if (coll_sphere_push(&self->position, 0x22, self, 0.25f) != 0) {
            vec_sub_ab(&a, &self->position, &coll_result_us->pos);
            vec_reflect(&st->vel, &st->vel, &a);
            vec_set_length_us(&st->up, &coll_result_us->normal, 1.0f);
            if (D_001A4BE0_002F78B0.health != 0 && ((st->flags & 4)
                    || (dist2_xy(&self->position, &D_001A4BE0_002F78B0.pos) < D_001A4BE0_002F78B0.pickup_reach * D_001A4BE0_002F78B0.pickup_reach && fabs_asm(self->position.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.pickup_reach_up)
                    || collision_hit_material_us() != -1)) {
                vec_set_length_us(&st->vel, &st->vel, 0.13333334f);
                bolt_coin_start_collect_us((u8 *)self, (u8 *)D_001A4BE0_002F78B0.body_moby, 0, 0.0f, 0.0f);
            } else if (fe_func_0038D160(a.z, vec_length_xy_us(&a)) < DEG_TO_RAD(45.0f)
                       && fe_func_0038D160(coll_result_us->normal.z, vec_length_xy_us(&coll_result_us->normal)) < DEG_TO_RAD(45.0f)) {
                qzero(&b);
                b.y = fe_func_0038D160(coll_result_us->normal.z, vec_length_xy_us(&coll_result_us->normal));
                b.y = angle_add_us(b.y, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].pitch);
                b.z = fe_func_0038D160(coll_result_us->normal.x, coll_result_us->normal.y);
                quat_from_axis_rotation_us((f32 *)&c, 1, b.y);
                quat_from_axis_rotation_us((f32 *)&q1, 2, b.z);
                quat_multiply_us(&st->rot, &c, &q1);
                quat_from_axis_rotation_us((f32 *)&st->tilt, 0, 0.0f);
                if (st->flags & 1) {
                    quaternion_from_axis_angle_us(&st->vel, &st->up, -D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
                } else {
                    quaternion_from_axis_angle_us(&st->vel, &st->up, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
                }
                *(vu0_q *)&st->home = *(vu0_q *)&coll_result_us->pos;
                moby_set_state((u8 *)self, 2, -1);
                st->hop = st->hop_len = rand_range_us(30.0f, 40.0f);
                if (coll_result_us->moby != 0 && moby_moving_collision_us(coll_result_us->moby) != 0) {
                    st->hit = coll_result_us->moby;
                    moby_pin_set(self, st->hit, st, &b, st, &b);
                }
                matrix_to_angles_us(&self->matrix[0], &q2);
                matrix_from_angles_xyz_us(&st->spin, &q2);
                if (self->in_view != 0) {
                    bolt_coin_spawn_glints_us(self, 1);
                }
                return;
            }
        }
        if (self->in_view != 0) {
            bolt_coin_spawn_glints_us(self, 1);
        }
        return;
    case 2:
        {
        f32 dd = dist2_xy(&self->position, &D_001A4BE0_002F78B0.pos);
        f = st->flags;
        if (!(f & 4) && dd < D_001A4BE0_002F78B0.pickup_reach * D_001A4BE0_002F78B0.pickup_reach && fabs_asm(self->position.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.pickup_reach_up) {
            st->flags = f | 4;
        }
        }
        bolt_coin_update_pose_us((u8 *)self, (vu0_q *)&a, (vu0_q *)&b);
        a.z += 0.25f;
        {
            f32 k = st->hop;
            f32 inv = 1.0f / k;
            k = k / st->hop_len;
            quat_nlerp_shortest_us(&st->spin, &st->spin, &b, inv);
            fe_func_0038CDF8((f32 *)&self->position, (f32 *)&self->position, (f32 *)&a, k);
            k -= 0.5f;
            self->position.z += -(k * k - 0.25f) * (st->hop_len * 0.0250000004f);
        }
        front_mat3_from_quat_us(&st->spin, &self->matrix[0]);
        if (--st->hop == 0) {
            moby_set_state((u8 *)self, 3, -1);
            st->hop = st->hop_len = rand_range_us(10.0f, 20.0f);
        }
        if (self->in_view != 0) {
            bolt_coin_spawn_glints_us(self, 1);
        }
        return;
    case 3:
        d = dist2_xy(&self->position, &D_001A4BE0_002F78B0.pos);
        if ((st->flags & 4) || (d < D_001A4BE0_002F78B0.pickup_reach * D_001A4BE0_002F78B0.pickup_reach && fabs_asm(self->position.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.pickup_reach_up)) {
            bolt_coin_start_collect_us((u8 *)self, (u8 *)D_001A4BE0_002F78B0.body_moby, 0, 0.0f, 0.0f);
        } else if (self > (struct Moby *)moby_array_end_veldin_us && d > 1024.0f && self->in_view == 0) {
            D_00142660_002F78B0.bolts += D_L01_002BE708_002F78B0[bolt_coin_kind(self)].bolts;
            moby_remove_us(self);
            return;
        } else if (self->in_view != 0 || st->hit != 0) {
            bolt_coin_update_pose_us((u8 *)self, 0, 0);
            if (st->hop != 0) {
                f32 k = (f32)st->hop / st->hop_len - 0.5f;
                self->position.z += -(k * k - 0.25f) * (st->hop_len * 0.0125000002f);
                st->hop--;
            }
            if (self->in_view != 0) {
                bolt_coin_spawn_glints_us(self, 1);
            }
            return;
        } else if (st->hop != 0) {
            st->hop--;
        }
        if (self->in_view != 0) {
            bolt_coin_spawn_glints_us(self, 1);
        }
        return;
    case 4:
        n = 0;
        if (((struct Moby *)st->target)->oclass == 0) {
            vec_sub_ab(&a, &self->position, &D_001A4BE0_002F78B0.ground_point);
            vec4_transform_us(&a, &a, &D_001A4BE0_002F78B0.unk_10[48]);
            if (a.z < 0.0f) {
                n = 1;
            }
        }
        if (n != 0) {
            vec_set_length_us(&a, &D_001A4BE0_002F78B0.unk_10[16], 0.13333334f);
            vec_sub_ba(&b, &a, &st->vel);
            vec_clamp_length_us((f32 *)&b, 0.013888889f);
            vec_add_ab(&st->vel, &st->vel, &b);
        } else {
            t = 0.0066666668f;
            if (st->flags & 8) {
                approach_float_us(&st->radius, 1.3333334f, 0.017777778f);
            } else {
                if (vec_length_us(&st->vel) > t) {
                    vec_set_length_us(&a, &st->vel, t);
                    vec_sub_ab(&st->vel, &st->vel, &a);
                }
                approach_float_us(&st->radius, 0.53333336f, t);
            }
        }
        {
            f32 len = vec_length_us(&D_001A4BE0_002F78B0.carried);
            if (len > 0.06666667f) {
                vec_set_length_us(&a, &D_001A4BE0_002F78B0.carried, len - 0.06666667f);
            vec_add_ab(&self->position, &self->position, &a);
            }
        }
        mat3_rotate_by_quat(&self->matrix[0], &self->matrix[1], &self->matrix[2], &self->matrix[0], &self->matrix[1], &self->matrix[2], &st->spin);
        vec_add_ab(&self->position, &self->position, &st->vel);
        if (st->flags & 8 && vec_distance_squared(st->target + 0x10, &self->position) < 0.25f) {
        } else {
            if (((struct Moby *)st->target)->oclass == 0) {
                vec_sub_ab(&a, &hero_pickup_point_us, &self->position);
            } else {
                vec_sub_ab(&a, st->target + 0x10, &self->position);
            }
            if (lensq_cc2e8((u8 *)&a) > st->radius * st->radius) {
                if (st->curve_yaw != 0.0f || st->curve_pitch != 0.0f) {
                    vec_rotate_by_matrix_us(&a, &a, &D_001A4BE0_002F78B0.unk_10[48]);
                    ang = fe_func_0038D160(a.x, a.y);
                    qzero(&q2);
                    {
                        f32 y = st->curve_pitch;
                        q2.y = y;
                        if (ang < 1.5707964f && ang > -1.5707964f) {
                            q2.y = -y;
                        }
                    }
                    q2.z = st->curve_yaw;
                    mat3_from_euler_vu0_us(&b, &q2);
                    vec_rotate_by_matrix_us(&a, &a, &b);
                    vec_rotate_by_matrix_us(&a, &a, &D_001A4BE0_002F78B0);
                }
                vec_set_length_us(&a, &a, st->radius);
                vec_add_ab(&self->position, &self->position, &a);
                break;
            }
        }
        bolt_pickup_collect_us((u8 *)self);
        moby_play_sound_us(0, 0x20, (u8 *)self);
        if (self < D_L01_001E0020_002F78B0) {
            (&checkpoint_live_record_us)->arr[*(s16 *)&self->uid] = self->mission + 2;
            if (self->mission == 0xFF
                || (!(D_L01_001DFF00_002F7930[self->mission] & 0x80) && (progress_flags_us[self->mission + (level_current_us << 4)] & 0x80))) {
                checkpoint_saved_record_us.arr[*(s16 *)&self->uid] = self->mission + 2;
            }
        }
        moby_remove_us(self);
        return;
    default:
        return;
    }
    if (self->in_view != 0) {
        bolt_coin_spawn_glints_us(self, 0);
    }
}

const BoltCoinKind D_L01_002BE708_002F7930[10] = {
    { 0.5f, 0.04875f, 0.325f, -0.25f, 0.04f, -0.0125f, 1 },
    { 0.5f, 0.0245f, 0.35f, -0.5f, 0.03f, -0.0125f, 5 },
    { 0.5f, 0.05625f, 0.375f, -0.4f, 0.025f, -0.0125f, 20 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 50 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 100 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 500 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 1000 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 3000 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 10000 },
    { 0.5f, 0.15f, 0.3f, 0.0f, 0.02f, -0.0125f, 30000 }
};
const BoltCoinUpdateView D_L01_002BE820_002F7930 = { {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xFF, 0x00, 0x80, 0x09, 0x00, 0xFF, 0x00, 0x80, 0x0C, 0x00, 0x64, 0x00, 0x80, 0x0D,
        0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x0A, 0xD7, 0x23, 0x3C,
        0x0A, 0xD7, 0x23, 0x3C, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0xFF, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
} };
/* localdecomp:end func_L01_002F7930 */
