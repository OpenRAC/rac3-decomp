#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e1090.h"
#include "names/levels/single/d_l01_001e1098.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/gameplay/pickups/bolt_coin_spin_init.h"
#include "vu0.h"

/* localdecomp:start func_L01_002F7800 */
/* Does nothing. */
void func_L01_002F7800(void) {
}
/* localdecomp:end func_L01_002F7800 */

/* localdecomp:start func_L01_002F7808 */
typedef struct {
    float a[4];
    float b[4];
} BoltCoinSpinPair;
typedef struct {
    float scale;
    float up_offset;
    float axis_offset;
    float pitch;
    float spin_step;
    float speed;
    s32 bolts;
} BoltCoinKind;
__asm__(".extern D_L01_001DC2C0, 4");
extern s32 bolt_coin_spin_quats_built;
extern BoltCoinSpinPair bolt_coin_spin_quats_odd[];
extern const BoltCoinKind bolt_coin_kinds[];
extern void quat_from_axis_rotation(float *, s32, float);
/* Builds, once only, the two spin quaternions of each of the 10 bolt-coin kinds: one turning by
   the kind's spin step about axis 0 and one by its negative. Each coin picks one of the pair by
   bit 0 of its flags. */
void bolt_coin_spin_init(void) {
    s32 i;
    if (bolt_coin_spin_quats_built == 0) {
        for (i = 0; i < 10; i++) {
            quat_from_axis_rotation(bolt_coin_spin_quats_odd[i].a, 0, bolt_coin_kinds[i].spin_step);
            quat_from_axis_rotation(bolt_coin_spin_quats_odd[i - 1].b, 0, -bolt_coin_kinds[i].spin_step);
        }
        bolt_coin_spin_quats_built = 1;
    }
}
/* localdecomp:end func_L01_002F7808 */

/* localdecomp:start func_L01_002F78B0 */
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
    f32 curve_pitch;            /* 0x70 */
    f32 curve_yaw;              /* 0x74 */
    f32 floor;                  /* 0x78 */
} BoltCoinVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[3];
    u8 *cls;                    /* 0x24 */
    u8 pad28[4];
    f32 scale;                  /* 0x2C */
    u8 update_dist;             /* 0x30 */
    u8 drawn;                   /* 0x31 */
    u16 draw_dist;              /* 0x32 */
    u16 flags;                  /* 0x34 */
    u8 pad36[0x63 - 0x36];
    u8 f63;                     /* 0x63 */
    u8 pad64[4];
    BoltCoinVars *vars;            /* 0x68 */
    u8 pad6C[0xB0 - 0x6C];
    u8 fB0;                     /* 0xB0 */
    u8 padB1;
    s16 fB2;                    /* 0xB2 */
    u8 padB4[0xC0 - 0xB4];
    vu0_v4 m0;                  /* 0xC0 */
    vu0_v4 m1;                  /* 0xD0 */
    vu0_v4 m2;                  /* 0xE0 */
} BoltCoinMoby;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} BoltCoinCollResult;
typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;                 /* 0x20 */
    vu0_v4 v30;
    vu0_v4 v40;                 /* 0x40 */
    u8 pad50[0x30];
    vu0_v4 pos;                 /* 0x80 */
    u8 pad90[0x50];
    vu0_v4 vE0;                 /* 0xE0 */
    u8 padF0[0x60];
    vu0_v4 v150;                /* 0x150 */
    u8 pad160[0x2F0 - 0x160];
    vu0_v4 v2F0;                /* 0x2F0 */
    u8 pad300[0x25C0 - 0x300];
    u8 *body_moby;                   /* 0x25C0 */
    u8 pad25C4[0x2824 - 0x25C4];
    f32 near_r;                 /* 0x2824 */
    f32 near_h;                 /* 0x2828 */
    u8 pad282C[0x2850 - 0x282C];
    s32 f2850;                  /* 0x2850 */
} BoltCoinHeroView;
typedef struct { f32 scale; u8 pad4[8]; f32 pitch; f32 f10; f32 speed; s32 bolts; } Kind_2F78B0;
typedef struct { u8 pad0[0x3C]; s32 bolts; } P_2F78B0;
typedef struct { u8 pad[0x464]; u8 arr[1]; } Drop_2F78B0;
extern BoltCoinHeroView hero_002F78B0;
extern vu0_v4 hero_pickup_point;
extern u8 coll_result[];
extern Kind_2F78B0 bolt_coin_kinds_002F78B0[];
extern P_2F78B0 player_bolts_002F78B0;
extern u8 *moby_array_end;
__asm__(".extern D_L01_001E0020, 4");
extern BoltCoinMoby *moby_array_end_002F78B0;
extern s32 level_current;
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags[];
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
extern Drop_2F78B0 checkpoint_live_record;
extern Drop_2F78B0 checkpoint_saved_record;

/* The bolt's update: spawn, hop, rest, hop in place, pulled to the hero. The f31 check that ends
 * cases 1-3 is written out where each branch returns; gcc cross-jumps the copies into one. */
void bolt_coin_update(BoltCoinMoby *self) {
    extern void bolt_pickup_collect(u8 *);
    extern void bolt_coin_update_pose(u8 *, vu0_q *, vu0_q *);
    extern s32 bolt_coin_start_collect(u8 *, u8 *, s32, f32, f32);
    extern void bolt_coin_spawn_glints(void *, s32);
    extern s32 bolt_coin_kind();
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 collision_hit_material(void);
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    extern f32 vec_length(void *);
    extern f32 vec_length_xy(void *);
    extern f32 lensq_cc2e8(u8 *);
    extern f32 vec_distance_squared(void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void quat_multiply(void *, void *, void *);
    extern void quat_nlerp_shortest(void *, void *, void *, f32);
    extern void front_mat3_from_quat(void *, void *);
    extern void mat3_rotate_by_quat(void *, void *, void *, void *, void *, void *, void *);
    extern f32 angle_add(f32, f32);
    extern void moby_remove(void *);
    extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern void get_moby_color(void *, s32 *, s32 *, s32 *);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void moby_set_state(u8 *, s32, s32);
    extern void matrix_from_angles_xyz(void *, void *);
    extern f32 approach_float(f32 *, f32, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void matrix_to_angles(void *, void *);
    extern void vec_clamp_length(float *, float);
    extern u8 *moby_moving_collision(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    extern void moby_set_colour_packed(u8 *, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    BoltCoinVars *vars = self->vars;
    vu0_v4 a;           /* 0x00 */
    vu0_v4 b;           /* 0x10 */
    vu0_v4 c;           /* 0x20 */
    vu0_v4 q1;          /* 0x30 */
    vu0_v4 q2;          /* 0x40 */
    s32 rx, ry, rz;      /* 0x50 */

    f32 hero_dist_sq, max_speed, bearing;
    s32 collecting, hit;
    u8 flags;

    switch (self->state) {
    case 0:
        bolt_coin_spin_init();
        moby_set_state((u8 *)self, 3, -1);
        self->f63 = 10;
        self->flags |= 0x100;
        self->update_dist = 0x20;
        self->draw_dist = 0x20;
        vars->flags = 0;
        if (rand_below(2) == 0) {
            vars->flags |= 1;
        }
        vec_set_length(&a, &self->m2, 0.200000003f);
        vec_add_ab(&a, &a, &self->pos);
        vec_set_length(&b, &self->m2, -3.0f);
        vec_add_ab(&b, &b, &self->pos);
        hit = coll_line(&a, &b, 0x22, 0, 0);
        if (vars->landed == 0 && hit != 0) {
            qzero(&c);
            c.y = fast_atan2(((BoltCoinCollResult *)coll_result)->normal.z, vec_length_xy(&((BoltCoinCollResult *)coll_result)->normal));
            c.y = angle_add(c.y, bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].pitch);
            c.z = fast_atan2(((BoltCoinCollResult *)coll_result)->normal.x, ((BoltCoinCollResult *)coll_result)->normal.y);
            quat_from_axis_rotation((f32 *)&q1, 1, c.y);
            quat_from_axis_rotation((f32 *)&q2, 2, c.z);
            quat_multiply(&vars->rot, &q1, &q2);
            quat_from_axis_rotation((f32 *)&vars->tilt, 0, 0.0f);
            vec_set_length(&vars->up, &((BoltCoinCollResult *)coll_result)->normal, 1.0f);
            if (vars->flags & 1) {
                quaternion_from_axis_angle(&vars->vel, &vars->up, -bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].speed);
            } else {
                quaternion_from_axis_angle(&vars->vel, &vars->up, bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].speed);
            }
            *(vu0_q *)&vars->home = *(vu0_q *)&((BoltCoinCollResult *)coll_result)->pos;
            if (((BoltCoinCollResult *)coll_result)->obj != 0 && moby_moving_collision(((BoltCoinCollResult *)coll_result)->obj) != 0) {
                vars->hit = ((BoltCoinCollResult *)coll_result)->obj;
                moby_pin_set(self, vars->hit, vars, &c, vars, &c);
            }
        } else {
            *(vu0_q *)&vars->home = *(vu0_q *)&self->pos;
            quat_from_axis_rotation((f32 *)&vars->rot, 2, 0.0f);
            quat_from_axis_rotation((f32 *)&vars->tilt, 0, 0.0f);
            if (vars->flags & 1) {
                quat_from_axis_rotation((f32 *)&vars->vel, 2, -bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].speed);
            } else {
                quat_from_axis_rotation((f32 *)&vars->vel, 2, bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].speed);
            }
        }
        vars->floor = self->pos.z;
        moby_set_colour_packed((u8 *)self, 0x80181010);
        get_moby_color(self, &rx, &ry, &rz);
        moby_pack_render_fields(self, 0, 13, 0, 0);
        moby_set_colour((u8 *)self, rx, ry, rz);
        self->scale = *(f32 *)(self->cls + 0x24) * bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].scale;
        return;
    case 1:
        {
        f32 near_dist_sq = dist2_xy(&self->pos, &hero_002F78B0.pos);
        flags = vars->flags;
        if (!(flags & 4) && near_dist_sq < hero_002F78B0.near_r * hero_002F78B0.near_r && fabs_asm(self->pos.z - hero_002F78B0.pos.z) < hero_002F78B0.near_h) {
            vars->flags = flags | 4;
        }
        }
        vars->vel.z -= 0.0043200003f;
        vec_add_ab(&self->pos, &self->pos, &vars->vel);
        mat3_rotate_by_quat(&self->m0, &self->m1, &self->m2, &self->m0, &self->m1, &self->m2, &vars->spin);
        if (self->pos.z < vars->floor - 2.0f && self->pos.z < hero_002F78B0.pos.z - 2.0f) {
            bolt_coin_start_collect((u8 *)self, hero_002F78B0.body_moby, 0, rand_range(-0.261799395f, 0.261799395f), 0.0f);
        } else if (coll_sphere_push(&self->pos, 0x22, self, 0.25f) != 0) {
            vec_sub_ab(&a, &self->pos, &((BoltCoinCollResult *)coll_result)->pos);
            vec_reflect(&vars->vel, &vars->vel, &a);
            vec_set_length(&vars->up, &((BoltCoinCollResult *)coll_result)->normal, 1.0f);
            if (hero_002F78B0.f2850 != 0 && ((vars->flags & 4)
                    || (dist2_xy(&self->pos, &hero_002F78B0.pos) < hero_002F78B0.near_r * hero_002F78B0.near_r && fabs_asm(self->pos.z - hero_002F78B0.pos.z) < hero_002F78B0.near_h)
                    || collision_hit_material() != -1)) {
                vec_set_length(&vars->vel, &vars->vel, 0.160000011f);
                bolt_coin_start_collect((u8 *)self, hero_002F78B0.body_moby, 0, 0.0f, 0.0f);
            } else if (fast_atan2(a.z, vec_length_xy(&a)) < 0.785398185f
                       && fast_atan2(((BoltCoinCollResult *)coll_result)->normal.z, vec_length_xy(&((BoltCoinCollResult *)coll_result)->normal)) < 0.785398185f) {
                qzero(&b);
                b.y = fast_atan2(((BoltCoinCollResult *)coll_result)->normal.z, vec_length_xy(&((BoltCoinCollResult *)coll_result)->normal));
                b.y = angle_add(b.y, bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].pitch);
                b.z = fast_atan2(((BoltCoinCollResult *)coll_result)->normal.x, ((BoltCoinCollResult *)coll_result)->normal.y);
                quat_from_axis_rotation((f32 *)&c, 1, b.y);
                quat_from_axis_rotation((f32 *)&q1, 2, b.z);
                quat_multiply(&vars->rot, &c, &q1);
                quat_from_axis_rotation((f32 *)&vars->tilt, 0, 0.0f);
                if (vars->flags & 1) {
                    quaternion_from_axis_angle(&vars->vel, &vars->up, -bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].speed);
                } else {
                    quaternion_from_axis_angle(&vars->vel, &vars->up, bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].speed);
                }
                *(vu0_q *)&vars->home = *(vu0_q *)&((BoltCoinCollResult *)coll_result)->pos;
                moby_set_state((u8 *)self, 2, -1);
                vars->hop = vars->hop_len = (rand_range(30.0f, 40.0f) * 5.0f + 2.0f) / 6.0f;
                if (((BoltCoinCollResult *)coll_result)->obj != 0 && moby_moving_collision(((BoltCoinCollResult *)coll_result)->obj) != 0) {
                    vars->hit = ((BoltCoinCollResult *)coll_result)->obj;
                    moby_pin_set(self, vars->hit, vars, &b, vars, &b);
                }
                matrix_to_angles(&self->m0, &q2);
                matrix_from_angles_xyz(&vars->spin, &q2);
                if (self->drawn != 0) {
                    bolt_coin_spawn_glints(self, 1);
                }
                return;
            }
        }
        if (self->drawn != 0) {
            bolt_coin_spawn_glints(self, 1);
        }
        return;
    case 2:
        {
        f32 near_dist_sq = dist2_xy(&self->pos, &hero_002F78B0.pos);
        flags = vars->flags;
        if (!(flags & 4) && near_dist_sq < hero_002F78B0.near_r * hero_002F78B0.near_r && fabs_asm(self->pos.z - hero_002F78B0.pos.z) < hero_002F78B0.near_h) {
            vars->flags = flags | 4;
        }
        }
        bolt_coin_update_pose((u8 *)self, (vu0_q *)&a, (vu0_q *)&b);
        a.z += 0.25f;
        {
            f32 k = vars->hop;
            f32 inv = 1.0f / k;
            k = k / vars->hop_len;
            quat_nlerp_shortest(&vars->spin, &vars->spin, &b, inv);
            vec3_lerp((f32 *)&self->pos, (f32 *)&self->pos, (f32 *)&a, k);
            k -= 0.5f;
            self->pos.z += -(k * k - 0.25f) * (vars->hop_len * 0.0250000004f);
        }
        front_mat3_from_quat(&vars->spin, &self->m0);
        if (--vars->hop == 0) {
            moby_set_state((u8 *)self, 3, -1);
            vars->hop = vars->hop_len = (rand_range(10.0f, 20.0f) * 5.0f + 2.0f) / 6.0f;
        }
        if (self->drawn != 0) {
            bolt_coin_spawn_glints(self, 1);
        }
        return;
    case 3:
        hero_dist_sq = dist2_xy(&self->pos, &hero_002F78B0.pos);
        if ((vars->flags & 4) || (hero_dist_sq < hero_002F78B0.near_r * hero_002F78B0.near_r && fabs_asm(self->pos.z - hero_002F78B0.pos.z) < hero_002F78B0.near_h)) {
            bolt_coin_start_collect((u8 *)self, hero_002F78B0.body_moby, 0, 0.0f, 0.0f);
        } else if (self > (BoltCoinMoby *)moby_array_end && hero_dist_sq > 1024.0f && self->drawn == 0) {
            player_bolts_002F78B0.bolts += bolt_coin_kinds_002F78B0[bolt_coin_kind(self)].bolts;
            moby_remove(self);
            return;
        } else if (self->drawn != 0 || vars->hit != 0) {
            bolt_coin_update_pose((u8 *)self, 0, 0);
            if (vars->hop != 0) {
                f32 k = (f32)vars->hop / vars->hop_len - 0.5f;
                self->pos.z += -(k * k - 0.25f) * (vars->hop_len * 0.0125000002f);
                vars->hop--;
            }
            if (self->drawn != 0) {
                bolt_coin_spawn_glints(self, 1);
            }
            return;
        } else if (vars->hop != 0) {
            vars->hop--;
        }
        if (self->drawn != 0) {
            bolt_coin_spawn_glints(self, 1);
        }
        return;
    case 4:
        collecting = 0;
        if (*(s16 *)(vars->target + 0xAA) == 0) {
            vec_sub_ab(&a, &self->pos, &hero_002F78B0.v2F0);
            vec4_transform(&a, &a, &hero_002F78B0.v40);
            if (a.z < 0.0f) {
                collecting = 1;
            }
        }
        if (collecting != 0) {
            vec_set_length(&a, &hero_002F78B0.v20, 0.160000011f);
            vec_sub_ba(&b, &a, &vars->vel);
            vec_clamp_length((f32 *)&b, 0.0200000014f);
            vec_add_ab(&vars->vel, &vars->vel, &b);
        } else {
            max_speed = 0.00960000046f;
            if (vars->flags & 8) {
                approach_float(&vars->radius, 1.60000014f, 0.0256000012f);
            } else {
                if (vec_length(&vars->vel) > max_speed) {
                    vec_set_length(&a, &vars->vel, max_speed);
                    vec_sub_ab(&vars->vel, &vars->vel, &a);
                }
                approach_float(&vars->radius, 0.640000045f, max_speed);
            }
        }
        {
            f32 hero_speed = vec_length(&hero_002F78B0.v150);
            if (hero_speed > 0.0800000057f) {
                vec_set_length(&a, &hero_002F78B0.v150, hero_speed - 0.0800000057f);
            vec_add_ab(&self->pos, &self->pos, &a);
            }
        }
        mat3_rotate_by_quat(&self->m0, &self->m1, &self->m2, &self->m0, &self->m1, &self->m2, &vars->spin);
        vec_add_ab(&self->pos, &self->pos, &vars->vel);
        if (!(vars->flags & 8) || !(vec_distance_squared(vars->target + 0x10, &self->pos) < 0.25f)) {
            if (*(s16 *)(vars->target + 0xAA) == 0) {
                vec_sub_ab(&a, &hero_pickup_point, &self->pos);
            } else {
                vec_sub_ab(&a, vars->target + 0x10, &self->pos);
            }
            if (lensq_cc2e8((u8 *)&a) > vars->radius * vars->radius) {
                if (vars->curve_yaw != 0.0f || vars->curve_pitch != 0.0f) {
                    vec_rotate_by_matrix(&a, &a, &hero_002F78B0.v40);
                    bearing = fast_atan2(a.x, a.y);
                    qzero(&q2);
                    {
                        f32 y = vars->curve_pitch;
                        q2.y = y;
                        if (bearing < 1.57079637f && bearing > -1.57079637f) {
                            q2.y = -y;
                        }
                    }
                    q2.z = vars->curve_yaw;
                    mat3_from_euler_vu0(&b, &q2);
                    vec_rotate_by_matrix(&a, &a, &b);
                    vec_rotate_by_matrix(&a, &a, &hero_002F78B0);
                }
                vec_set_length(&a, &a, vars->radius);
                vec_add_ab(&self->pos, &self->pos, &a);
                break;
            }
        }
        bolt_pickup_collect((u8 *)self);
        moby_play_sound(0, 0x20, (u8 *)self);
        if (self < moby_array_end_002F78B0) {
            (&checkpoint_live_record)->arr[self->fB2] = self->fB0 + 2;
            if (self->fB0 == 0xFF
                || (!(level_progress_flags_copy[self->fB0] & 0x80) && (progress_flags[self->fB0 + (level_current << 4)] & 0x80))) {
                checkpoint_saved_record.arr[self->fB2] = self->fB0 + 2;
            }
        }
        moby_remove(self);
        return;
    default:
        return;
    }
    if (self->drawn != 0) {
        bolt_coin_spawn_glints(self, 0);
    }
}

/* The file's read-only data that retail's object holds right after this function's jump table, in this order
 * and with nothing between (docs/build/levels.md, "Read-only data of a level file"): the bolt kinds' table
 * (10 kinds of 28 bytes, read by `bolt_coin_spin_init`, this function, `bolt_pickup_collect`, `bolt_coin_update_pose` and
 * `bolt_coin_spawn`) and the 0x50-byte block `bomb_explode` and `bomb_explode_underwater` copy. */
typedef struct { u8 b[0x50]; } __attribute__((aligned(16))) P_002FAAA0;
const BoltCoinKind bolt_coin_kinds[10] = {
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
const P_002FAAA0 bomb_explosion_light_template = { {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xFF, 0x00, 0x80, 0x09, 0x00, 0xFF, 0x00, 0x80, 0x0C, 0x00, 0x64, 0x00, 0x80, 0x0D,
        0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x0A, 0xD7, 0x23, 0x3C,
        0x0A, 0xD7, 0x23, 0x3C, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0xFF, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
} };
/* localdecomp:end func_L01_002F78B0 */

/* localdecomp:start func_L01_002F88E0 */
extern s32 player_bolts[];
extern s32 bolt_drop_counts_toward_rate;
extern u8 *moby_array_end;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D545C_sda;
extern s32 bolt_rate_bolts[];
typedef struct { u8 pad[24]; s32 val; } Row_88E0;
typedef struct { Row_88E0 arr[10]; } Tbl_88E0;
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} BoltCoinClassView;
/* Credits a collected bolt coin: adds its kind's value to the player's bolts (and to the current
   level's bolt-rate tally when the coin counts towards it), shows the bolt counter for 150
   frames and spawns two sparkles near the coin. */
void bolt_pickup_collect(u8 *moby) {
    extern s32 bolt_coin_kind(BoltCoinClassView *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern void hud_bolts_show(s32);
    extern void vec_random_direction_length(f32 *, f32, f32);
    extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, s32, f32, f32, f32);
    f32 direction[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    Tbl_88E0 *kinds = (Tbl_88E0 *)bolt_coin_kinds;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 spin_sign;
    s32 value;
    f32 size;
    value = kinds->arr[bolt_coin_kind((void *)moby)].val;
    player_bolts[0] += value;
    if ((vars[0x6D] & 2) || (bolt_drop_counts_toward_rate && moby < moby_array_end)) {
        bolt_rate_bolts[D_001D545C_sda] += value;
    }
    hud_bolts_show(150);
    vec_random_direction_length(direction, 0.014f, 0.020000001f);
    vec_scale(position, direction, 10.0f);
    vec_add_ba(position, position, moby + 0x10);
    spin_sign = rand_below(2);
    if (spin_sign == 0) spin_sign--;
    size = rand_range(0.4f, 0.5f);
    particle_spawn_sparkle(position, 21, 0x7F207F7F, 0, spin_sign, direction, 0, size * 0.2f, size, 0.0f);
    particle_spawn_sparkle(position, 21, 0x7F7F7F7F, 1, -spin_sign, direction, 0, size * 0.14f, size * 0.7f, 0.0f);
}
/* localdecomp:end func_L01_002F88E0 */

/* localdecomp:start func_L01_002F8AA8 */
#include "vu0.h"
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8_8AA8;
extern vu0_v4 bolt_coin_spin_quats[][2];
extern u8 *moby_array;
extern s32 frame_counter_002F8AA8;
__asm__(".extern D_L01_001DFB40_002F8AA8, 16");
/* Works out where a bolt coin sits this frame: advances its spin and places it from its resting
   point, or from the moby it is pinned to. A resting coin whose platform is gone, or that no
   longer touches anything (checked every 8 frames), comes loose and goes to state 1. Writes the
   unoffset position and the rotation to the optional outputs. */
void bolt_coin_update_pose(u8 *moby, vu0_q *out_position, vu0_q *out_rotation) {
    extern s32 bolt_coin_kind_002F8AA8(S_002F94F8_8AA8 *);
    extern void quat_multiply(void *, void *, void *);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void matrix_from_angles_xyz(void *, void *);
    extern void quat_rotate_vec(void *, void *, void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern u8 *moby_moving_collision(void *);
    extern void front_mat3_from_quat(void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    vu0_v4 offset, position, rotation, direction, angles, parent_matrix;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 kind = bolt_coin_kind_002F8AA8((S_002F94F8_8AA8 *)moby);
    BoltCoinKind *kind_data;
    quat_multiply(vars + 0x50, &bolt_coin_spin_quats[kind][vars[0x6D] & 1], vars + 0x50);
    quat_multiply(vars + 0x10, vars + 0x10, vars + 0x30);
    quat_multiply(&rotation, vars + 0x50, vars + 0x10);
    if (*(u8 **)(vars + 0x64)) {
        s32 detach;
        u8 *parent;
        qzero(&angles);
        moby_pin_apply(moby, *(u8 **)(vars + 0x64), vars, &angles, &position, &angles);
        matrix_from_angles_xyz(&parent_matrix, &angles);
        quat_multiply(&rotation, &rotation, &parent_matrix);
        quat_rotate_vec(&direction, vars + 0x40, &parent_matrix);
        if (moby[0x20] == 3) {
            detach = 0;
            parent = *(u8 **)(vars + 0x64);
            if (parent == 0 || parent[0x20] == 0xFE || parent[0x20] == 0xFD) {
                detach = 1;
            } else if (((frame_counter_002F8AA8 + ((moby - moby_array) >> 8)) & 7) == 0) {
                detach = !coll_sphere_push(moby + 0x10, 0x22, moby, 0.25f);
            }
            if (detach) {
                u8 *platform_collision;
                moby_set_state(moby, 1, -1);
                qzero(vars + 0x20);
                *(f32 *)(vars + 0x2C) = 1.0f;
                platform_collision = moby_moving_collision(*(u8 **)(vars + 0x64));
                if (platform_collision) *(vu0_q *)(vars + 0x30) = *(vu0_q *)(platform_collision + 0x10);
                else qzero(vars + 0x30);
                *(s32 *)(vars + 0x64) = 0;
            }
        }
    } else {
        *(vu0_q *)&position = *(vu0_q *)vars;
        *(vu0_q *)&direction = *(vu0_q *)(vars + 0x40);
    }
    front_mat3_from_quat(&rotation, moby + 0xC0);
    kind = bolt_coin_kind_002F8AA8((S_002F94F8_8AA8 *)moby);
    kind_data = &bolt_coin_kinds[kind];
    vec_scale((f32 *)(moby + 0x10), (f32 *)&direction, *(f32 *)((u8 *)kind_data + 4));
    vec_scale((f32 *)&offset, (f32 *)(moby + 0xC0), *(f32 *)((u8 *)kind_data + 8));
    vec_add_ba(moby + 0x10, moby + 0x10, &offset);
    vec_add_ab(moby + 0x10, moby + 0x10, &position);
    if (out_position) *out_position = *(vu0_q *)&position;
    if (out_rotation) *out_rotation = *(vu0_q *)&rotation;
}
/* localdecomp:end func_L01_002F8AA8 */

/* localdecomp:start func_L01_002F8D40 */
#include "vu0.h"
/* Sends a bolt coin flying to target (state 4), with a sideways curve given by two angles; a 0
   angle is replaced by a random one. directed sets the coin's flag 8, giving a faster start and
   a collection radius that grows to 1.6 units instead of 0.64. Returns 0 if the coin is already
   on its way, else 1. */
s32 bolt_coin_start_collect(u8 *coin, u8 *target, s32 directed, f32 curve_yaw, f32 curve_pitch) {
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    vu0_v4 delta, toward;
    u8 *vars = *(u8 **)(coin + 0x68);
    if (coin[0x20] == 4) return 0;
    if (curve_yaw == 0.0f) curve_yaw = rand_range(-0.5235987901687622f, 0.5235987901687622f);
    if (curve_pitch == 0.0f) curve_pitch = rand_range(0.0f, 0.5235987901687622f);
    if (directed) vars[0x6D] |= 8;
    if ((u32)(coin[0x20] - 2) < 2) {
        if (directed) {
            vec_sub_ab(&delta, target + 0x10, coin + 0x10);
            vec_set_length(vars + 0x30, &delta, 0.40000003576278687f);
        } else {
            vec_set_length(vars + 0x30, vars + 0x40, 0.1600000113248825f);
        }
    }
    *(f32 *)(vars + 0x74) = curve_yaw;
    *(f32 *)(vars + 0x70) = curve_pitch;
    *(s32 *)(vars + 0x60) = 0;
    *(u8 **)(vars + 0x68) = target;
    vec_sub_ba(&toward, target + 0x10, coin + 0x10);
    vec3_cross(&delta, vars + 0x30, &toward);
    vec_set_length(vars + 0x20, &delta, 1.0f);
    quaternion_from_axis_angle(vars + 0x20, vars + 0x20, 0.25132742524147034f);
    moby_set_state(coin, 4, -1);
    return 1;
}
/* localdecomp:end func_L01_002F8D40 */

/* localdecomp:start func_L01_002F8F10 */
/* Does nothing. */
void func_L01_002F8F10(void) {

}
/* localdecomp:end func_L01_002F8F10 */

LINKER_REMNANT("asm/levels", func_L01_002F8F18);

/* localdecomp:start func_L01_002F8F20 */
#include "vu0.h"
typedef struct {
    u8 pad[0x3C];
    s32 bolts;              /* 0x3C: the bolt count */
} PlayerBoltStats;
extern vu0_v4 camera_position;   /* the camera position */
extern PlayerBoltStats player_bolts_002F8F20;
extern u8 *hero_moby[];
/* the moby at the root of a chain of parents (0xB8) */
static __inline__ u8 *root_002F8F20(u8 *moby) {
    while (*(u8 **)(moby + 0xB8)) moby = *(u8 **)(moby + 0xB8);
    return moby;
}
/* bolt_coin_spawn: spawns a coin moby worth value bolts (its class by value) at position, moving
   with velocity, spun toward its parent; 64 u or more from the camera it banks the bolts instead */
u8 *bolt_coin_spawn(u8 *parent, vu0_q *position, vu0_q *velocity, s32 flags, s32 value, s32 counts_for_rate) {
    extern f32 vec_distance_squared(void *, void *);
    extern u8 *moby_spawn_002F8F20(s32, s32);
    extern void bolt_coin_spin_init(void);
    extern void moby_set_state(void *, s32, s32);
    extern s32 bolt_coin_kind();
    extern void mat3_from_euler_vu0(void *, void *);
    extern void moby_set_colour_packed(u8 *, u32);
    extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
    extern void moby_pack_render_fields(u8 *, s32, s32, s32, s32);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern s32 bolt_coin_start_collect(u8 *, u8 *, s32, f32, f32);
    extern void moby_update_bounds(u8 *);
    vu0_v4 axis, toward;
    s32 red, green, blue;
    s32 coin_class;
    u8 *coin, *vars, *root;
    f32 spin, angle;
    if (vec_distance_squared(position, &camera_position) >= 4096.0f) {
        player_bolts_002F8F20.bolts += value;
        return 0;
    }
    if (value >= 30000) coin_class = 0x1BA5;
    else if (value >= 10000) coin_class = 0x1D5D;
    else if (value >= 3000) coin_class = 0x1D5C;
    else if (value >= 1000) coin_class = 0x13;
    else if (value >= 500) coin_class = 0x12;
    else if (value >= 100) coin_class = 0x11;
    else if (value >= 50) coin_class = 0x10;
    else if (value >= 20) coin_class = 0xF;
    else if (value >= 50) coin_class = 0xE; /* never true: retail tests 50 again here (slti 0x32; movz) */
    else coin_class = 0xD;
    coin = moby_spawn_002F8F20(coin_class, 0x80);
    if (coin == 0) return 0;
    bolt_coin_spin_init();
    vars = *(u8 **)(coin + 0x68);
    vars[0x6D] = 0;
    if (counts_for_rate) vars[0x6D] = 2;
    if (!parent) root = 0;
    else root = root_002F8F20(parent);
    *(u8 **)(coin + 0xB8) = root;
    coin[0x63] = 10;
    coin[0x30] = 64;
    *(s16 *)(coin + 0x32) = 64;
    coin[0x31] = 1;
    moby_set_state(coin, 1, -1);
    *(u16 *)(coin + 0x34) |= 0x100;
    *(f32 *)(coin + 0x2C) = *(f32 *)(*(u8 **)(coin + 0x24) + 0x24) *
        *(f32 *)&bolt_coin_kinds[bolt_coin_kind(coin)];
    mat3_from_euler_vu0(coin + 0xC0, coin + 0xF0);
    moby_set_colour_packed(coin, 0x80181010);
    get_moby_color(coin, &red, &green, &blue);
    moby_pack_render_fields(coin, 0, 13, 0, 0);
    moby_set_colour(coin, red, green, blue);
    *(vu0_q *)(coin + 0x10) = *position;
    *(vu0_q *)(vars + 0x30) = *velocity;
    if (rand_below(2)) vars[0x6D] |= 1;
    *(f32 *)(vars + 0x78) = *(f32 *)(coin + 0x18);
    spin = rand_range(0.0f, 0.25132742524147034f);
    vec_sub_ba(&toward, parent + 0x10, coin + 0x10);
    vec3_cross(&axis, vars + 0x30, &toward);
    vec_set_length(vars + 0x20, &axis, 1.0f);
    quaternion_from_axis_angle(vars + 0x20, vars + 0x20, spin);
    if (flags & 2) {
        angle = 0.0f;
        if (flags & 0x10) angle = rand_range(-0.5235987901687622f, 0.5235987901687622f);
        bolt_coin_start_collect(coin, hero_moby[0], 0, angle, 0.0f);
    }
    moby_update_bounds(coin);
    return coin;
}
/* localdecomp:end func_L01_002F8F20 */

/* localdecomp:start func_L01_002F9310 */
#include "vu0.h"
extern s32 bolt_coin_sparkle_odds, bolt_coin_glint_tuning, bolt_coin_sparkle_spin, bolt_coin_sparkle_life;
extern f32 bolt_coin_glow_size, bolt_coin_speck_fall_speed_min;
extern f32 bolt_coin_sparkle_sizes[] __attribute__((section(".sdata")));
extern f32 bolt_coin_sparkle_sizes_002F9310[] __attribute__((section(".sdata")));
extern f32 bolt_coin_speck_fall_speed_max;
extern f32 bolt_coin_speck_size;
extern s32 bolt_coin_glint_tuning_002F9310[] __attribute__((section(".sdata")));
extern f32 zero_vector;
extern u8 *follow_sparkle_textures __attribute__((section(".data")));
extern s32 frame_counter;
__asm__(".extern D_L01_001DC310, 4");
__asm__(".extern D_L01_001DC2E0, 4");
__asm__(".extern D_L01_001DC308, 4");
__asm__(".extern D_L01_001DC30C, 4");
__asm__(".extern D_L01_001DC300, 4");
__asm__(".extern D_L01_001DC2D0, 4");
__asm__(".extern D_L01_001DC2C8, 4");
/* Spawns a bolt coin's glints: now and then a sparkle, each call a still glow, and unless
   no_drift is set, every other frame a slowly falling speck near the coin. */
void bolt_coin_spawn_glints(u8 *moby, s32 no_drift) {
    extern s32 rand_below(s32);
    extern f32 rand_range(f32,f32);
    extern s32 rand_int(s32,s32);
    extern u32 colour_lerp(u32,u32,f32);
    extern void particle_spawn_sparkle(void *,f32,f32,s32,s32,s32,s32,void *,f32,s32);
    extern u8 *particle_spawn_still(void *,s32,s32,s32,s32,s32,s32,s32,f32);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void particle_spawn_drift(void *,void *,u32,s32,s32,s32,s32,s32,f32);
    vu0_v4 velocity, position;
    s32 life;
    u32 color;
    u8 *glow;
    qzero(&velocity);
    if (!rand_below(bolt_coin_sparkle_odds)) {
        /* The direction test sits in the argument list and the two sizes and the colour are block
         * elements, as in rac2's part_spawn_trail_puff: their addresses are taken before the test's call. */
        particle_spawn_sparkle(moby+0x10,bolt_coin_sparkle_sizes[0],bolt_coin_sparkle_sizes_002F9310[1],bolt_coin_sparkle_life,bolt_coin_glint_tuning_002F9310[1],2,rand_below(1) ? -bolt_coin_sparkle_spin : bolt_coin_sparkle_spin,&zero_vector,0.0f,0);
    }
    glow=particle_spawn_still(moby+0x10,bolt_coin_glint_tuning,0,0,0,2,0,0,bolt_coin_glow_size);
    if(glow) glow[2]=*follow_sparkle_textures;
    if(!no_drift && (frame_counter & 1)) {
        vec_random_direction_length(&position,0.0f,0.05f);
        vec_add_ba(&position,&position,moby+0x10);
        velocity.z=-(rand_range(bolt_coin_speck_fall_speed_min,bolt_coin_speck_fall_speed_max)*0.020000001415610313f);
        life=(rand_int(bolt_coin_glint_tuning_002F9310[5],bolt_coin_glint_tuning_002F9310[6])*5+2)/6;
        { f32 blend=rand_range(0.0f,1.0f); color=colour_lerp(bolt_coin_glint_tuning_002F9310[2],bolt_coin_glint_tuning_002F9310[3],blend); }
        particle_spawn_drift(&position,&velocity,color,life,rand_below(255)&255,0,64,0,bolt_coin_speck_size);
    }
}
/* localdecomp:end func_L01_002F9310 */

/* localdecomp:start func_L01_002F94F8 */
/* Returns a bolt coin's kind, 0 to 9, from its moby class: 13-19 give 0-6, then 7516, 7517 and
   7077 give 7, 8 and 9. Any other class gives 0. */
s32 bolt_coin_kind(BoltCoinClassView *moby) {
    u16 oclass = moby->f_AA;
    if ((u32)(oclass - 13) < 7) {
        return (s16)oclass - 13;
    }
    switch ((s16)oclass) {
    case 7516:
        return 7;
    case 7517:
        return 8;
    case 7077:
        return 9;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_002F94F8 */

/* localdecomp:start func_L01_002F9578 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_2F9578;

typedef struct {
    Vec_2F9578 origin; /* 0x00: the spawner's second point (explosion_spawn: the blast raised) */
    void *owner;       /* 0x10: the moby it is for, or 0 */
    s32 life;          /* 0x14: ticks it lives */
    f32 scale;         /* 0x18: its full scale */
    s16 timer;         /* 0x1C: ticks left */
    s16 opacity;       /* 0x1E: its opacity while it holds */
} ExplosionDomeVars;

typedef struct {
    u8 pad_0[0x10];
    Vec_2F9578 position; /* 0x10 */
    u8 state;            /* 0x20 */
    u8 pad_21[0x23 - 0x21];
    u8 opacity;          /* 0x23 */
    u8 pad_24[0x2C - 0x24];
    f32 scale;           /* 0x2C */
    u8 update_dist;      /* 0x30: names for 0x30-0x32 from Horizon Private Server's libuya */
    u8 drawn;            /* 0x31 */
    s16 draw_dist;       /* 0x32 */
    u8 pad_34[0x68 - 0x34];
    ExplosionDomeVars *vars; /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    Vec_2F9578 rotation; /* 0xF0: angles x, y, z */
} ExplosionDomeMoby;

extern ExplosionDomeMoby *moby_spawn_002F9578(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_update_bounds(u8 *);

/* explosion_dome_spawn: spawns the explosions' dome (class 0x70) at place, at its class's scale
 * times factor, turned at random on all three axes, tinted (r, g, b), for life ticks. */
ExplosionDomeMoby *explosion_dome_spawn(f32 factor, void *owner, Vec_2F9578 *place, Vec_2F9578 *origin,
                                   s32 life, u8 r, u8 g, u8 b, u8 opacity)
{
    ExplosionDomeMoby *moby;
    ExplosionDomeVars *vars;
    Vec_2F9578 rotation;

    moby = moby_spawn_002F9578(0x70, 0x80);
    if (moby != 0) {
        vars = moby->vars;
        {
            Vec_2F9578 turn = { 0 }; /* -pi to pi on each axis */
            turn.x = rand_range(-3.1415927f, 3.1415927f);
            turn.y = rand_range(-3.1415927f, 3.1415927f);
            turn.z = rand_range(-3.1415927f, 3.1415927f);
            rotation = turn;
        }
        moby->state = 0;
        moby->opacity = opacity;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->drawn = 1;
        moby_set_colour((u8 *)moby, r, g, b);
        vars->scale = moby->scale * factor;
        moby->scale = 0.0f;
        vars->owner = owner;
        moby->position = *place;
        vars->origin = *origin;
        moby->rotation = rotation;
        vars->life = life;
        vars->timer = vars->life - 3; /* it starts with 3 ticks gone */
        moby->scale = (f32)(life - vars->timer) * vars->scale / (f32)life;
        vars->opacity = opacity;
        moby_update_bounds((u8 *)moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002F9578 */

/* localdecomp:start func_L01_002F9738 */
typedef struct {
    u8 pad_0[0x14];
    s32 life;    /* 0x14: ticks it lives */
    f32 scale;   /* 0x18: its full scale */
    s16 timer;   /* 0x1C: ticks left */
    s16 opacity; /* 0x1E: its opacity while it holds */
} DomeVars_2F9738;

typedef struct {
    u8 pad_0[0x23];
    u8 opacity;  /* 0x23 */
    u8 pad_24[0x2C - 0x24];
    f32 scale;   /* 0x2C */
    u8 pad_30[0x68 - 0x30];
    DomeVars_2F9738 *vars; /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    f32 rotation[3]; /* 0xF0: angles x, y, z */
} DomeMoby_2F9738;

extern f32 angle_add(f32, f32);
extern s32 timer_tick_short(void *p);
extern void moby_remove(void *);

/* explosion_dome_update: the explosions' dome (class 0x70) grows to its scale over its life,
 * turns on all three axes and fades over the last half of its life. */
void explosion_dome_update(DomeMoby_2F9738 *moby)
{
    DomeVars_2F9738 *vars = moby->vars;
    f32 turn = 0.06283186f; /* 2 pi / 100 rad (3.6 degrees) a frame: NTSC-U turns 3 degrees at 60 Hz */
    s32 half;

    moby->scale = (f32)(vars->life - vars->timer) * vars->scale / (f32)vars->life;
    moby->rotation[0] = angle_add(moby->rotation[0], turn);
    moby->rotation[1] = angle_add(moby->rotation[1], turn);
    moby->rotation[2] = angle_add(moby->rotation[2], turn);
    if (timer_tick_short(&vars->timer)) {
        moby_remove(moby);
        return;
    }
    half = vars->life / 2;
    if (vars->timer < half) {
        moby->opacity = vars->timer * vars->opacity / half;
    }
}
/* localdecomp:end func_L01_002F9738 */

/* localdecomp:start func_L01_002F9830 */
/* Update of a lobbed bomb. In state 0 it flies (through air, or through water once it has
   splashed down), tumbles and tints itself; in state 1 it is the expanding blast. */
void bomb_update(u8 *moby) {
    extern void bomb_update_underwater(u8 *);
    extern void bomb_update_flight(u8 *);
    extern void bomb_update_tint(u8 *);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void carry_vector_if_platform(u8 *, u8 *);
    extern void bomb_blast_update(u8 *);
    extern f32 angle_add(f32, f32);
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (*(s32 *)(vars + 0x14)) bomb_update_underwater(moby);
        else bomb_update_flight(moby);
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.041887905448675156f);
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.15707963705062866f);
        bomb_update_tint(moby);
        break;
    case 1:
        vec_copy_unless_flag(moby + 0x10, moby + 0x10);
        carry_vector_if_platform(vars, vars);
        bomb_blast_update(moby);
        break;
    }
}
/* localdecomp:end func_L01_002F9830 */

/* localdecomp:start func_L01_002F98F8 */
typedef int Q_002F98F8 __attribute__((mode(TI)));
/* Spawns a lobbed bomb (class 0x79) at position with the given velocity, a random orientation, a
   250-frame fuse and a slot that turns its velocity with the level's gravity. Returns the moby,
   or 0. */
u8 *bomb_spawn(Q_002F98F8 *position, Q_002F98F8 *velocity) {
    extern s32 projectile_curve_acquire(u8 *, s32, f32, f32, f32);
    u8 *moby = (u8 *)moby_spawn(0x79, 0x80);
    u8 *vars;
    if (moby) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x1FF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0x68);
        *(Q_002F98F8 *)(moby + 0x10) = *position;
        *(Q_002F98F8 *)vars = *velocity;
        *(s32 *)(vars + 0x14) = 0;
        *(s32 *)(vars + 0x10) = 25;
        *(s32 *)(vars + 0x18) = 250;
        *(f32 *)(moby + 0xF0) = rand_range(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF4) = rand_range(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF8) = rand_range(-3.1415927f, 3.1415927f);
        *(s32 *)(moby + 0xFC) = 0;
        moby_update_bounds(moby);
        *(s32 *)(vars + 0x1C) = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
/* localdecomp:end func_L01_002F98F8 */

/* localdecomp:start func_L01_002F9A18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Color_002F9A18;
/* Counts down the bomb's 25-frame tint timer and colors it, going from neutral gray to red as
   the timer runs out. */
void bomb_update_tint(u8 *moby) {
    extern s32 timer_tick(s32 *);
    Color_002F9A18 color = {0};
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 fraction;
    s32 r, g, b;
    color.z = color.y = color.x = 128.0f;
    color.w = 255.0f;
    timer_tick((s32 *)(vars + 0x10));
    fraction = (f32)*(s32 *)(vars + 0x10) / 25.0f;
    b = (s32)((color.z - 64.0f) * fraction + 64.0f);
    g = (s32)((color.y - 64.0f) * fraction + 64.0f);
    r = (s32)((color.x - 255.0f) * fraction + 255.0f);
    *(u32 *)(moby + 0x78) = (b << 16) | 0xFF000000 | (g << 8) | r;
}
/* localdecomp:end func_L01_002F9A18 */

/* localdecomp:start func_L01_002F9B08 */
#include "vu0.h"
typedef struct { vu0_v4 vector; u8 *object; u32 flags; u8 mode,active; u16 oclass; f32 scale; s32 enabled; } BombDamageRecord;
typedef struct { u8 pad[0x18]; u8 *object; s32 count; vu0_v4 position; u8 pad30[0x10]; vu0_v4 normal; } BombFlightCollResult;
extern s32 water_tiles;
__asm__(".extern D_L01_001E1090, 4");
extern s32 water_tile_count;
extern f32 coll_hit_z[];
extern u8 coll_result[];
extern u8 *hero_moby[];
extern s32 D_L01_001D9E60;
/* One frame of a bomb in the air: applies gravity, moves it, leaves a trail and tests for a hit.
   Falling into liquid makes a splash and switches it to the underwater behavior; hitting
   something, or the fuse running out, explodes it. */
void bomb_update_flight(u8 *moby) {
    extern void projectile_curve_update(s32,void *,s32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void carry_vector_if_platform(void *,void *);
    extern void projectile_gravity(void *,void *,f32);
    extern void bomb_spawn_trail(u8 *);
    extern void set_vector_length_xy(void *,void *,f32);
    extern s32 coll_line(void *,void *,s32,void *,void *);
    extern s32 collision_hit_material(void);
    extern void water_grid_disturb(s32,s32,s32,f32,f32,f32,f32);
    extern u8 *fx_ring_spawn_level(void *,s32,f32,f32);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32,f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32,s32);
    extern s32 rand_below(s32);
    extern void particle_spawn_falling(void *,void *,s32,s32);
    extern void vec_reflect(void *,void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern s32 timer_tick(s32 *);
    extern void projectile_curve_release(s32);
    extern void bomb_explode(u8 *,void *,void *);
    vu0_v4 previous_position,impact_velocity,impact_normal;
    BombDamageRecord damage_record;
    vu0_v4 position,velocity;
    u8 *vars=*(u8 **)(moby+0x68);
    *(vu0_q *)&impact_velocity=0;
    *(vu0_q *)&impact_normal=0;
    impact_velocity.z=0.04000000283122063f;
    *(vu0_q *)&previous_position=*(vu0_q *)(moby+0x10);
    impact_normal.z=1.0f;
    vec_add_ba(moby+0x10,vars,moby+0x10);
    projectile_curve_update(*(s32 *)(vars+0x1C),vars,0);
    vec_copy_unless_flag(moby+0x10,moby+0x10);
    carry_vector_if_platform(vars,vars);
    projectile_gravity(moby+0x10,vars,0.004399999976158142f);
    bomb_spawn_trail(moby);
    damage_record.object=moby;
    damage_record.flags=0x1030000;
    if (*(s32 *)(vars+0x18)<242) damage_record.flags=0x1030001;
    damage_record.scale=1.0f;
    damage_record.enabled=1;
    *(vu0_q *)&damage_record.vector=*(vu0_q *)vars;
    set_vector_length_xy(&damage_record.vector,&damage_record.vector,1.0f);
    damage_record.vector.z=1.0f;
    damage_record.vector.w=5627.9248046875f;
    damage_record.mode=2;
    damage_record.oclass=*(u16 *)(moby+0xAA);
    damage_record.active=1;
    if (coll_line(&previous_position,moby+0x10,0x10,moby,&damage_record)) {
        /* Material 0 is a liquid; only a falling bomb splashes. */
        if (collision_hit_material()==0 && *(f32 *)(vars+8)<0.0f) {
            u8 *ring;
            s32 i;
            water_grid_disturb(water_tiles,water_tile_count,1,*(f32 *)(moby+0x10),*(f32 *)(moby+0x14),0.5f,-0.35f);
            qzero(vars);
            *(s32 *)(vars+0x14)=1;
            *(f32 *)(vars+8)=-0.030000001192092896f;
            position.x=*(f32 *)(moby+0x10);
            position.y=*(f32 *)(moby+0x14);
            position.z=coll_hit_z[0];
            ring=fx_ring_spawn_level(&position,3,2.0f,1.025f);
            if (ring) ring[0x23]=0x70;
            { vu0_v4 *velocity_ptr=&velocity;
            i=15;
            do {
                f32 angle=rand_angle();
                f32 speed=rand_range(0.0f,0.06000000238418579f);
                s32 life;
                velocity.x=fast_cos(angle)*speed;
                velocity.y=fast_sin(angle)*speed;
                velocity.z=rand_range(0.06000000238418579f,0.1300000101327896f);
                life=rand_int(90,120);
                particle_spawn_falling(&position,velocity_ptr,rand_below(2),life);
            } while (--i>=0);
            }
        } else {
            if (((BombFlightCollResult *)coll_result)->object) {
                if (((BombFlightCollResult *)coll_result)->object==hero_moby[0] || *(s16 *)(((BombFlightCollResult *)coll_result)->object+0xAA)==0xC0) {
                    if (*(s32 *)(vars+0x18)>=242) goto done;
                }
                if (*(u8 **)(((BombFlightCollResult *)coll_result)->object+0x64)==(u8 *)D_L01_001D9E60 && *(s16 *)(((BombFlightCollResult *)coll_result)->object+0xAA)!=0x336) goto done;
                moby[0xBC]=1;
                *(vu0_q *)(moby+0x10)=*(vu0_q *)&((BombFlightCollResult *)coll_result)->position;
                vec_reflect(&impact_velocity,vars,&((BombFlightCollResult *)coll_result)->normal);
                vec_set_length(&impact_velocity,&impact_velocity,0.04000000283122063f);
                vec_set_length(&impact_normal,&((BombFlightCollResult *)coll_result)->normal,1.0f);
            } else if (((BombFlightCollResult *)coll_result)->count>0) {
                moby[0xBC]=1;
                *(vu0_q *)(moby+0x10)=*(vu0_q *)&((BombFlightCollResult *)coll_result)->position;
                vec_reflect(&impact_velocity,vars,&((BombFlightCollResult *)coll_result)->normal);
                vec_set_length(&impact_velocity,&impact_velocity,0.04000000283122063f);
                vec_set_length(&impact_normal,&((BombFlightCollResult *)coll_result)->normal,1.0f);
            }
        }
    } else if (timer_tick((s32 *)(vars+0x18))) {
        moby[0xBC]=1;
        vec_add_ab(&impact_velocity,&impact_velocity,vars);
    }
done:
    if (moby[0xBC]) {
        projectile_curve_release(*(s32 *)(vars+0x1C));
        bomb_explode(moby,&impact_velocity,&impact_normal);
    }
}
/* localdecomp:end func_L01_002F9B08 */

/* localdecomp:start func_L01_002F9F20 */
#include "vu0.h"
typedef struct {
    vu0_v4 vector;
    u8 *owner;
    u32 flags;
    u8 type, enabled;
    u16 kind;
    f32 scale;
    s32 active;
} BombUnderwaterDamageRecord;
typedef struct {
    u8 pad[0x18];
    u8 *object;
    s32 count;
    vu0_v4 position;
    u8 pad30[0x10];
    vu0_v4 normal;
} BombUnderwaterCollResult;
extern u8 coll_result[];
extern u8 *hero_moby[];
extern s32 D_L01_001D9E60;
/* One frame of a bomb under water: moves it, releases bubbles and tests for a hit. A hit or the
   fuse running out explodes it, with the underwater explosion once it has been under for 17
   frames or more. */
void bomb_update_underwater(u8 *moby) {
    extern void gravity_direction(void *,void *,s32);
    extern void vec_scale(f32 *,f32 *,f32);
    extern void moby_emit_bubbles(u8 *);
    extern void set_vector_length_xy(void *,void *,f32);
    extern s32 coll_line(void *,void *,s32,void *,void *);
    extern void vec_reflect(void *,void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern s32 timer_tick(s32 *);
    extern void projectile_curve_release(s32);
    extern void bomb_explode(u8 *,void *,void *);
    extern void bomb_explode_underwater(u8 *,void *,void *);
    vu0_v4 impact_velocity = {0,0,0,0};
    vu0_v4 impact_normal = {0,0,0,0};
    vu0_v4 previous_position;
    vu0_v4 up;
    BombUnderwaterDamageRecord damage_record;
    u8 *vars = *(u8 **)(moby+0x68);
    previous_position=*(vu0_v4 *)(moby+0x10);
    impact_velocity.z=0.04000000283122063f;
    impact_normal.z=1.0f;
    vec_add_ab(moby+0x10,moby+0x10,vars);
    gravity_direction(moby+0x10,&up,0);
    vec_scale((f32 *)&up,(f32 *)&up,0.0004400000034365803f);
    moby_emit_bubbles(moby);
    damage_record.owner=moby;
    damage_record.flags=0x1030000;
    if (*(s32 *)(vars+0x18)<242) damage_record.flags=0x1030001;
    damage_record.scale=1;
    damage_record.active=1;
    damage_record.vector=*(vu0_v4 *)vars;
    set_vector_length_xy(&damage_record.vector,&damage_record.vector,1.0f);
    damage_record.type=2;
    damage_record.vector.w=5627.9248046875f;
    damage_record.kind=*(u16 *)(moby+0xAA);
    damage_record.vector.z=1;
    damage_record.enabled=1;
    (*(s32 *)(vars+0x14))++;
    if (coll_line(&previous_position,moby+0x10,16,moby,&damage_record)) {
        if(((BombUnderwaterCollResult *)coll_result)->object) {
            if ((((BombUnderwaterCollResult *)coll_result)->object==hero_moby[0] || *(s16 *)(((BombUnderwaterCollResult *)coll_result)->object+0xAA)==0xC0) && *(s32 *)(vars+0x18)>=242) goto done;
            if (*(s32 *)(((BombUnderwaterCollResult *)coll_result)->object+0x64)==D_L01_001D9E60 && *(s16 *)(((BombUnderwaterCollResult *)coll_result)->object+0xAA)!=0x336) goto done;
            moby[0xBC]=1;
            *(vu0_v4 *)(moby+0x10)=((BombUnderwaterCollResult *)coll_result)->position;
            vec_reflect(&impact_velocity,vars,&((BombUnderwaterCollResult *)coll_result)->normal);
            vec_set_length(&impact_velocity,&impact_velocity,0.04000000283122063f);
            vec_set_length(&impact_normal,&((BombUnderwaterCollResult *)coll_result)->normal,1.0f);
        } else if (((BombUnderwaterCollResult *)coll_result)->count>0) {
            moby[0xBC]=1;
            *(vu0_v4 *)(moby+0x10)=((BombUnderwaterCollResult *)coll_result)->position;
            vec_reflect(&impact_velocity,vars,&((BombUnderwaterCollResult *)coll_result)->normal);
            vec_set_length(&impact_velocity,&impact_velocity,0.04000000283122063f);
            vec_set_length(&impact_normal,&((BombUnderwaterCollResult *)coll_result)->normal,1.0f);
        }
    } else if(timer_tick((s32 *)(vars+0x18))) {
        moby[0xBC]=1;
        vec_add_ab(&impact_velocity,&impact_velocity,vars);
    }
done:
    if (moby[0xBC]) {
        projectile_curve_release(*(s32 *)(vars+0x1C));
        if (*(s32 *)(vars+0x14)<17) bomb_explode(moby,&impact_velocity,&impact_normal);
        else bomb_explode_underwater(moby,&impact_velocity,&impact_normal);
    }
}
/* localdecomp:end func_L01_002F9F20 */

/* localdecomp:start func_L01_002FA1F8 */
#include "vu0.h"
typedef int Q_002FA1F8 __attribute__((mode(TI)));
typedef struct { Q_002FA1F8 q[5]; } BombLightTemplate;
typedef struct { s32 c[6]; } BombFireballColors;
extern BombLightTemplate bomb_explosion_light_template_002FA1F8;
extern BombFireballColors bomb_fireball_start_colors;
extern BombFireballColors bomb_fireball_end_colors;
typedef struct { vu0_v4 pos; u8 pad[0x10]; f32 shake_strength; s32 unused, shake_frames, shake_timer; } BombShakeCamera;
extern BombShakeCamera camera_transform_002FA1F8;
extern u8 ball_touched_mobys[];
/* Explodes a bomb: deals blast damage, puts it in state 1, throws debris, fireballs and shock
   effects around the surface normal, plays its sound and spawns a light. Probably also shakes
   the camera, more strongly the nearer it is. */
void bomb_explode(u8 *moby, f32 *impact_velocity, f32 *normal) {
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 vec_length(void *);
    extern s32 ball_damage(u8 *, f32, s32, u8 *, s32);
    extern void blast_damage_apply(u8 *, vu0_v4 *, u8 *, s32, s32, s32, f32, s32, s32, s32, f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 vec3_dot(f32 *, f32 *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern void clamp_vector_length(f32 *, f32 *, f32);
    extern s32 colour_swap_channels(s32, s32);
    extern void particle_spawn_fireball(u8 *, f32 *, s32, s32, f32, s32, s32, f32, s32, s32);
    extern u8 *explosion_l01_dome_spawn(u8 *, u8 *, f32 *, s32, f32, s32, s32, s32, s32);
    extern void swap_color_channel_words(s32 *, s32 *, s32 *, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void light_moby_spawn(void *, u8 *, s32, s32);
    extern u8 *debris_piece_spawn(Q_002FA1F8 *, Q_002FA1F8 *, s32, s32, s32, s32);
    BombLightTemplate light_template;
    vu0_v4 to_camera, along_normal, velocity, random_dir;
    BombFireballColors colsA, colsB;
    s32 r1, g1, b1;
    s32 r2, g2, b2;
    s32 *vars;
    f32 scale;
    f32 camera_distance, twice, speed, force, dot;
    s32 i, n, hit, count, start_colour, end_colour, na;

    light_template = bomb_explosion_light_template_002FA1F8;
    vars = *(s32 **)(moby + 0x68);
    scale = 2.0f;
    vec_scale(impact_velocity, impact_velocity, scale);
    vec_sub_ba(&to_camera, &camera_transform_002FA1F8.pos, moby + 0x10);
    camera_distance = vec_length(&to_camera);
    hit = ball_damage(moby + 0x10, 1.0f, 0x10, moby, 0);
    *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)(moby + 0x10);
    blast_damage_apply(moby, &velocity, ball_touched_mobys, hit, 0, 0x01030000, 1.0f, 2, 1, -1, 1.0f, 1.0f);
    moby[0x20] = 1;
    for (i = 0; i < 10; i++) {
        *(Q_002FA1F8 *)&random_dir = 0;
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)&random_dir;
        dot = vec3_dot((f32 *)&velocity, normal);
        vec_set_length(&along_normal, normal, dot);
        vec_sub_ab(&velocity, &velocity, &along_normal);
        vec_set_length(&along_normal, normal, rand_range(0.0f, 1.0f));
        vec_add_ab(&velocity, &velocity, &along_normal);
        vec_set_length(&velocity, &velocity, scale * rand_range(3.5f, 6.5f) * 0.020000001f);
        vec_add_ab(&velocity, &velocity, impact_velocity);
        debris_piece_spawn((Q_002FA1F8 *)(moby + 0x10), (Q_002FA1F8 *)&velocity, rand_int(50, 100), 0, 1, 0);
    }
    twice = camera_distance + camera_distance;
    for (n = 0; n < 4; n++) {
        *(Q_002FA1F8 *)&random_dir = 0;
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)&random_dir;
        dot = vec3_dot((f32 *)&velocity, normal);
        vec_set_length(&along_normal, normal, dot);
        vec_sub_ab(&velocity, &velocity, &along_normal);
        vec_set_length(&along_normal, normal, rand_range(0.0f, 1.0f));
        vec_add_ab(&velocity, &velocity, &along_normal);
        vec_set_length(&velocity, &velocity, scale * rand_range(6.5f, 10.0f) * 0.020000001f);
        vec_add_ab(&velocity, &velocity, impact_velocity);
        debris_piece_spawn((Q_002FA1F8 *)(moby + 0x10), (Q_002FA1F8 *)&velocity, rand_int(50, 75), 1, 1, 0);
    }
    *(Q_002FA1F8 *)&random_dir = 0;
    random_dir.x = rand_range(-1.0f, 1.0f);
    random_dir.y = rand_range(-1.0f, 1.0f);
    random_dir.z = rand_range(-1.0f, 1.0f);
    to_camera.z = to_camera.z + camera_distance * 0.5f;
    *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)&random_dir;
    vec_set_length(&velocity, &velocity, camera_distance / 5.0f * 0.020000001f);
    vec_set_length(&to_camera, &to_camera, twice * 0.020000001f);
    vec_add_ab(&velocity, &velocity, &to_camera);
    clamp_vector_length((f32 *)&velocity, (f32 *)&velocity, 0.20000002f);
    debris_piece_spawn((Q_002FA1F8 *)(moby + 0x10), (Q_002FA1F8 *)&velocity, rand_int(50, 75), 1, 1, 0);
    if (camera_distance < 6.0f) {
        count = (s32)camera_distance + 1;
    } else {
        count = 4;
    }
    twice = 0.0f;
    if (camera_distance < 7.0f) {
        twice = 7.0f - camera_distance;
    }
    for (i = 0; i < count; i++) {
        force = scale;
        speed = scale * rand_range(8.0f, 10.0f);
        speed *= 0.020000001f;
        force *= 400000.0f;
        colsA = bomb_fireball_start_colors;
        colsB = bomb_fireball_end_colors;
        speed -= twice * 0.020000001f;
        start_colour = colour_swap_channels(colsA.c[rand_below(6)], 1);
        end_colour = colour_swap_channels(colsB.c[rand_below(6)], 1);
        na = rand_int(12, 17);
        particle_spawn_fireball(moby + 0x10, impact_velocity, start_colour, end_colour, force, na, rand_int(21, 25), speed, 0, 0);
    }
    if (camera_distance > 9.0f) {
        f32 size = scale * 4.0f;
        explosion_l01_dome_spawn(moby, moby + 0x10, impact_velocity, 0xC, size, 0x7F, 0x7F, 0x7F, 0x20);
        r1 = 0x7F;
        g1 = 0x20;
        b1 = 0;
        swap_color_channel_words(&r1, &g1, &b1, 1);
        explosion_l01_dome_spawn(moby, moby + 0x10, impact_velocity, 0x14, size, (u8)r1, (u8)g1, (u8)b1, 0x20);
    }
    r2 = 0x7F;
    g2 = 0x3F;
    b2 = 0;
    swap_color_channel_words(&r2, &g2, &b2, 1);
    explosion_l01_dome_spawn(moby, moby + 0x10, impact_velocity, 0x11, scale * 4.0f, (u8)r2, (u8)g2, (u8)b2, 0x30);
    r2 = 0x60;
    g2 = 0x10;
    b2 = 0;
    swap_color_channel_words(&r2, &g2, &b2, 1);
    explosion_l01_dome_spawn(moby, moby + 0x10, impact_velocity, 0x16, scale * 3.5f, (u8)r2, (u8)g2, (u8)b2, 0x40);
    r2 = 0x20;
    g2 = 0;
    b2 = 0;
    swap_color_channel_words(&r2, &g2, &b2, 1);
    explosion_l01_dome_spawn(moby, moby + 0x10, impact_velocity, 0x18, scale * 3.0f, (u8)r2, (u8)g2, (u8)b2, 0x20);
    *vars = 0;
    moby[0xBC] = 0;
    moby_play_sound(0, 0, moby);
    {
        BombShakeCamera *cam = &camera_transform_002FA1F8;
        if (camera_distance < 20.0f) {
            cam->shake_strength = 0.4f - camera_distance * 0.0175f;
        } else {
            cam->shake_strength = 0.050000012f;
        }
    }
    camera_transform_002FA1F8.shake_frames = 0x15;
    camera_transform_002FA1F8.shake_timer = 0;
    light_moby_spawn(&light_template, moby + 0x10, 0, 0);
}
/* localdecomp:end func_L01_002FA1F8 */

/* localdecomp:start func_L01_002FAAA0 */
typedef int Q_002FAAA0 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 shake_strength;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_timer;
} BombWaterShakeCamera;
extern const P_002FAAA0 bomb_explosion_light_template;
extern BombWaterShakeCamera camera_transform;
extern u8 *particle_type_textures[];
/* The underwater explosion of a bomb: throws debris and 150 bubbles, adds spray and splash puffs
   when the water surface is apparently close above, spawns a light and removes the bomb.
   Probably also shakes the camera. */
void bomb_explode_underwater(u8 *moby, vu0_v4 *impact_velocity, vu0_v4 *normal) {
    extern f32 rand_range(f32, f32);
    extern void moby_remove(void *);
    extern f32 surface_height_at(u8 *position, f32 *out);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void particle_spawn_bubble(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern f32 vec3_dot(void *, void *);
    extern void class_sound_play(s32, s32, u8 *, s32);
    extern f32 raycast_down_height_front(void *, s32, f32, s32);
    extern f32 ground_height_under(void *);
    extern f32 rand_angle(void);
    extern void particle_spawn_bursting_ember(vu0_v4 *, vu0_v4 *, s32, f32, f32, s32, s32, s32, f32);
    extern s32 func_L01_00447470(s32, s32, f32);
    extern void particle_spawn_fire_puff(vu0_v4 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, s32);
    extern void light_moby_spawn(void *, u8 *, s32, s32);
    extern u8 *debris_piece_spawn(Q_002FAAA0 *, Q_002FAAA0 *, s32, s32, s32, s32);
    P_002FAAA0 light_template;
    vu0_v4 to_camera;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 *vars = *(s32 **)(moby + 0x68);
    f32 scale;
    f32 camera_distance;
    f32 ground;
    f32 r;
    f32 floor;
    f32 size;
    f32 radius;
    f32 angle;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 start_colour;
    s32 end_colour;
    BombWaterShakeCamera *camera;
    s32 red;
    s32 green;
    s32 blue;

    light_template = bomb_explosion_light_template;
    scale = 2.0f;
    vec_scale((f32 *)impact_velocity, (f32 *)impact_velocity, scale);
    vec_sub_ba(&to_camera, &camera_transform, moby + 0x10);
    camera_distance = vec_length(&to_camera);
    for (i = 0; i < 10; i++) {
        *(Q_002FAAA0 *)&v90 = 0;
        v90.x = rand_range(-1.0f, 1.0f);
        v90.y = rand_range(-1.0f, 1.0f);
        v80 = v90;
        vec_set_length(&v70, normal, vec3_dot(&v80, normal));
        vec_sub_ab(&v80, &v80, &v70);
        vec_set_length(&v70, normal, rand_range(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        vec_set_length(&v80, &v80, scale * rand_range(3.5f, 6.5f) * 0.020000001f);
        vec_add_ab(&v80, &v80, impact_velocity);
        debris_piece_spawn((Q_002FAAA0 *)(moby + 0x10), (Q_002FAAA0 *)&v80, rand_int(50, 100), 0, 1, 0);
    }
    *(f32 *)(moby + 0x18) += 1.0f;
    ground = surface_height_at(moby + 0x10, (f32 *)&v80);
    *(f32 *)(moby + 0x18) -= 1.0f;
    for (j = 0; j < 150; j++) {
        *(Q_002FAAA0 *)&vA0 = 0;
        vA0.x = rand_range(-1.0f, 1.0f);
        vA0.y = rand_range(-1.0f, 1.0f);
        vA0.z = rand_range(-0.5f, 2.0f);
        v90 = vA0;
        vec_set_length(&v90, &v90, scale * rand_range(0.080000006f, 0.16000001f));
        particle_spawn_bubble(moby + 0x10, (f32 *)&v90, rand_range(0.05f, 0.1f) * 210000.0f, ground, 0x88A0A0A0);
    }
    *vars = 0;
    moby[0xBC] = 0;
    class_sound_play(0x16, 0, moby, 0);
    v90 = *(vu0_v4 *)(moby + 0x10);
    v90.z += 3.5f;
    ground = raycast_down_height_front(&v90, 0, 0.5f, 0);
    floor = ground_height_under(&v90);
    red = 0x60;
    green = 0x60;
    blue = 0x7F;
    if (ground != floor && ground - floor < 1.2f) {
        for (k = 0; k < 100; k++) {
            *(Q_002FAAA0 *)&vB0 = 0;
            vB0.x = rand_range(-0.015000001f, 0.015000001f);
            vB0.y = rand_range(-0.015000001f, 0.015000001f);
            vB0.z = rand_range(0.080000006f, 0.28000003f);
            vA0 = vB0;
            radius = rand_range(0.0f, 0.35f);
            angle = rand_angle();
            vB0.x = fast_cos(angle) * radius;
            vB0.y = fast_sin(angle) * radius;
            vB0.z = 0.0f;
            vec_add_ba(&vB0, &vB0, moby + 0x10);
            vB0.z = ground + 0.5f;
            vA0.z -= radius * 0.020000001f * 8.0f;
            particle_spawn_bursting_ember(&vB0, &vA0, 0, rand_range(0.25f, 1.0f), ground, (0x16 << 24) | (blue << 16) | (green << 8) | red, (blue << 16) | (green << 8) | red, 1, 0.008f);
        }
        for (m = 0; m < 20; m++) {
            start_colour = func_L01_00447470(0x7F000000, 0x7F000000 | (blue << 16) | (green << 8) | red, rand_range(0.25f, 1.0f));
            end_colour = func_L01_00447470(0, ((blue / 2) << 16) | ((green / 2) << 8) | (red / 2), rand_range(0.5f, 1.0f));
            vB0.x = rand_range(-3.0f, 3.0f);
            vB0.y = rand_range(-3.0f, 3.0f);
            vB0.z = rand_range(0.080000006f, 0.28000003f);
            vec_set_length(&vB0, &vB0, rand_range(1.5f, 3.0f) * 0.020000001f);
            r = rand_range(3.0f, 6.0f);
            vA0 = *(vu0_v4 *)(moby + 0x10);
            vB0.z = r * 0.020000001f;
            vA0.z = ground;
            size = rand_range(31500.002f, 52500.0f);
            particle_spawn_fire_puff(&vA0, &vB0, start_colour, end_colour, size, rand_int(0x4B, 0x7D), 1, *particle_type_textures[11], -1, 0);
        }
    }
    camera = &camera_transform;
    if (camera_distance < 20.0f) {
        camera->shake_strength = 0.4f - camera_distance * 0.0175f;
    } else {
        camera->shake_strength = 0.050000012f;
    }
    camera_transform.shake_frames = 0x15;
    camera_transform.shake_timer = 0;
    light_moby_spawn(&light_template, moby + 0x10, 0, 0);
    moby_remove(moby);
}
/* localdecomp:end func_L01_002FAAA0 */

/* localdecomp:start func_L01_002FB208 */
typedef int Q_002FB208 __attribute__((mode(TI)));
extern u8 ball_touched_mobys[];
/* The bomb's blast: for 12 frames damages everything in a ball that grows from 0.5 to 5.5 units,
   then removes the moby. */
void bomb_blast_update(u8 *moby) {
    extern f32 lerp(f32, f32, f32);
    extern s32 ball_damage(u8 *, s32, u8 *, s32, f32);
    extern void blast_damage_apply(u8 *, Q_002FB208 *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Q_002FB208 position;
    s32 hit;
    f32 radius;
    *(u16 *)(moby + 0x34) |= 0x41;
    radius = lerp(0.5f, 5.5f, (f32)moby[0xBC] / 12.0f);
    hit = ball_damage(moby + 0x10, 16, moby, 0, radius);
    position = *(Q_002FB208 *)(moby + 0x10);
    blast_damage_apply(moby, &position, ball_touched_mobys, hit, 0, 0x01030001, 2, 1, 1.0f, 1.0f, 1.0f, -1);
    if (++moby[0xBC] > 12) moby_remove(moby);
}
/* localdecomp:end func_L01_002FB208 */

/* localdecomp:start func_L01_002FB2F0 */
extern s32 frame_counter;
/* Every 8 frames, spawns one trail particle behind a flying bomb, with jittered velocity, random
   colors and random fade times. */
void bomb_spawn_trail(u8 *moby) {
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_random_direction_length(f32 *, f32, f32);
    extern f32 rand_range(f32, f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern void offset_down_gravity(u8 *, f32 *, f32 *, f32);
    extern void particle_spawn_three_phase(u8 *, f32 *, f32 *, u32, u32, s32, s32, s32, s32);
    f32 velocity[4] __attribute__((aligned(16)));
    f32 sphere[4] __attribute__((aligned(16)));
    f32 jitter[4] __attribute__((aligned(16)));
    f32 *vars = *(f32 **)(moby + 0x68);
    s32 i;
    u32 start_colour, end_colour;
    s32 fade_in, blend_frames, fade_out;
    if ((frame_counter & 7) != 0) return;
    {
    f32 *jitter_p = jitter;
    f32 *velocity_p = velocity;
    f32 *sphere_p = sphere;
    for (i = 0; i >= 0; i--) {
        vec_scale(velocity, vars, 0.5f);
        vec_random_direction_length(jitter_p, 0.0f, 0.020000001f);
        vec_add_ab(velocity, jitter, velocity);
        qzero(sphere);
        velocity[3] = rand_range(0.25f, 0.15f);
        sphere[3] = rand_range(0.15f, 0.05f);
        start_colour = colour_lerp(0x804080FF, 0x8040FFFF, rand_range(0.0f, 1.0f));
        end_colour = colour_lerp(0x80104040, 0x80002080, rand_range(0.0f, 1.0f));
        fade_in = (s32)(((rand_range(0.0f, 1.0f) + 1.0f) * 5.0f + 2.0f) / 6.0f);
        blend_frames = (s32)(((rand_range(-0.5f, 0.5f) + 1.0f) * 30.0f * 5.0f + 2.0f) / 6.0f);
        fade_out = (s32)(((rand_range(-0.5f, 0.5f) + 1.0f) * 10.0f * 5.0f + 2.0f) / 6.0f);
        offset_down_gravity(moby + 0x10, sphere_p, sphere_p, (f32)blend_frames * 0.0016000001f);
        particle_spawn_three_phase(moby + 0x10, velocity_p, sphere_p, start_colour, end_colour, fade_in, blend_frames, fade_out, 0x10019);
    }
    }
}
/* localdecomp:end func_L01_002FB2F0 */

/* localdecomp:start func_L01_002FB5A8 */
extern s32 rand_below(s32);
extern f32 surface_height_at(u8 *position, f32 *out);
extern void vec_scale(f32 *, f32 *, f32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_bubble(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);

/* One frame in four on average, a bubble (particle_spawn_bubble, type 0x22) at the moby, moving
 * at a quarter of the vector its vars start with; `surface_height_at`'s result (it also writes the
 * buffer, which the scale then overwrites) goes to the bubble as its f13. */
void moby_emit_bubbles(u8 *moby)
{
    f32 velocity[4];
    f32 floor_height;
    u8 *vars = *(u8 **)(moby + 0x68);

    if (rand_below(4) != 0) {
        return;
    }
    floor_height = surface_height_at(moby + 0x10, velocity);
    vec_scale(velocity, (f32 *)vars, 0.25f);
    particle_spawn_bubble(moby + 0x10, velocity, rand_range(0.05f, 0.1f) * 210000.0f, floor_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_002FB5A8 */

/* localdecomp:start func_L01_002FB660 */
typedef int Q_002FB660 __attribute__((mode(TI)));
/* Spawns a piece of debris (class 0x7A) with the given velocity, lifetime in frames, color shift
   and random tumble; mode 0 shrinks it at random, and bounces makes it collide with the world.
   Returns the moby, or 0. */
u8 *debris_piece_spawn(Q_002FB660 *position, Q_002FB660 *velocity, s32 life, s32 mode, s32 colour_shift, s32 bounces) {
    u8 *moby = (u8 *)moby_spawn_002F9578(0x7A, 0x80);
    u8 *vars;
    if (moby) {
        vars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x23] = 0x80;
        *(s32 *)(vars + 0x24) = bounces;
        moby_set_colour(moby, 0x7F, 0x7F, 0x7F);
        *(Q_002FB660 *)(moby + 0x10) = *position;
        *(Q_002FB660 *)vars = *velocity;
        *(f32 *)(vars + 0x10) = rand_range(0.12566371262073517f, 0.25132742524147034f);
        *(f32 *)(vars + 0x14) = rand_range(0.12566371262073517f, 0.25132742524147034f);
        *(s16 *)(vars + 0x18) = life;
        *(s16 *)(vars + 0x1A) = life;
        if (mode == 2) {
            mode = 1;
            *(s32 *)(vars + 0x20) = mode;
        }
        if (mode == 0) *(f32 *)(moby + 0x2C) *= rand_range(0.5f, 0.75f);
        *(f32 *)(vars + 0x1C) = *(f32 *)(moby + 0x2C);
        moby[0xBC] = mode | (colour_shift << 1);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002FB660 */

/* localdecomp:start func_L01_002FB7D8 */
#include "vu0.h"
typedef struct { s32 a[4]; } DebrisSmokeColors;
extern DebrisSmokeColors debris_smoke_colors;
extern vu0_v4 coll_hit_normal;
/* Update of a debris piece: may leave smoke, tumbles, moves (bouncing off the world if set to),
   falls, shrinks over the last quarter of its life and is removed when it expires or leaves the
   map. */
void debris_piece_update(u8 *moby)
{
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 colour_swap_channels(s32,s32);
    extern void particle_spawn_smoke_puff(void *,void *,s32,s32,s32,s32,s32,s32);
    extern f32 angle_add(f32,f32);
    extern s32 coll_line(void *,void *,s32,void *,s32);
    extern void vec_reflect(void *,void *,void *);
    extern f32 vec_length(void *);
    extern void moby_offset_along_gravity(void *,void *,void *,f32);
    extern void moby_remove(void *);
    extern s32 timer_tick_short(void *);
    u8 *vars=*(u8 **)(moby+0x68);
    s32 may_smoke=1;
    s32 fade_frames;
    union { DebrisSmokeColors colors; vu0_v4 old; } temporary;
    if(*(s32 *)(vars+0x20)!=0) {
        if(rand_below(2)) may_smoke=0;
    }
    if((moby[0xbc]&1) && may_smoke) {
        vu0_v4 direction;
        temporary.colors=debris_smoke_colors;
        {
            vu0_v4 random={0};
            random.x=rand_range(-1.0f,1.0f);
            random.y=rand_range(-1.0f,1.0f);
            random.z=rand_range(-1.0f,1.0f);
            direction=random;
        }
        vec_set_length(&direction,&direction,0.020000001f);
        if(moby[0xbc]&0xfe) {
            s32 start_colour=colour_swap_channels(temporary.colors.a[rand_below(4)],moby[0xbc]>>1);
            s32 end_colour=colour_swap_channels(0x4fff,moby[0xbc]>>1);
            particle_spawn_smoke_puff(moby+0x10,&direction,start_colour,end_colour,37,50,120,1);
        } else {
            particle_spawn_smoke_puff(moby+0x10,&direction,temporary.colors.a[rand_below(4)],0x4fff,37,50,120,1);
        }
    }
    *(f32 *)(moby+0xf0)=angle_add(*(f32 *)(moby+0xf0),*(f32 *)(vars+0x10));
    *(f32 *)(moby+0xf4)=angle_add(*(f32 *)(moby+0xf4),*(f32 *)(vars+0x14));
    if(*(s32 *)(vars+0x24)) {
        temporary.old=*(vu0_v4 *)(moby+0x10);
        vec_add_ab(moby+0x10,moby+0x10,vars);
        if(coll_line(&temporary.old,moby+0x10,16,moby,0)) {
            vec_reflect(vars,vars,&coll_hit_normal);
            vec_set_length(vars,vars,vec_length(vars)*0.76f);
        }
    } else {
        vec_add_ab(moby+0x10,moby+0x10,vars);
    }
    moby_offset_along_gravity(moby,vars,vars,0.0058400002f);
    if(*(f32 *)(moby+0x10)<0.0f || *(f32 *)(moby+0x14)<0.0f || *(f32 *)(moby+0x18)<0.0f) {
        moby_remove(moby);
        return;
    }
    fade_frames=*(s16 *)(vars+0x1a)/4;
    if(*(s16 *)(vars+0x18)<fade_frames) {
        *(f32 *)(moby+0x2c)=*(f32 *)(vars+0x1c)*(f32)*(s16 *)(vars+0x18)/(f32)fade_frames;
    }
    if(timer_tick_short(vars+0x18)) moby_remove(moby);
}
/* localdecomp:end func_L01_002FB7D8 */

/* localdecomp:start func_L01_002FBB10 */
typedef struct RespawnerMoby RespawnerMoby;
typedef struct {
    s32 unused;
    s32 timer;
    s32 hits_left;
    s32 hit_cooldown;
    s32 indices[4];
    RespawnerMoby *children[4];
} RespawnerVars;
struct RespawnerMoby {
    u8 pad[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x68 - 0x21];
    RespawnerVars *vars;
    u8 pad6C[0xA8 - 0x6C];
    u8 active;
};
extern u8 *moby_array;
__asm__(".extern D_L01_001DC358, 4");
__asm__(".extern D_L01_001DC35C, 4");
extern s32 respawner_launch_delay;
extern s32 respawner_hit_cooldown;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick(s32 *);
extern void moby_remove(void *);
/* Update of a moby that owns four others. While any of them is in state 80, every so often it
   moves one to its own position and sets it to state 81. It is removed after three hits. */
void respawner_update(RespawnerMoby *moby) {
    RespawnerVars *vars = moby->vars;
    s32 hit;
    s32 i;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->timer = respawner_launch_delay;
        vars->hits_left = 3;
        vars->children[0] = (RespawnerMoby *)(moby_array + (vars->indices[0] << 8));
        vars->children[1] = (RespawnerMoby *)(moby_array + (vars->indices[1] << 8));
        vars->children[2] = (RespawnerMoby *)(moby_array + (vars->indices[2] << 8));
        vars->children[3] = (RespawnerMoby *)(moby_array + (vars->indices[3] << 8));
        break;
    case 1:
        hit = damage_queue_get(moby, 0x10000, 0);
        timer_tick(&vars->hit_cooldown);
        if (hit && vars->hit_cooldown == 0) {
            moby->active = 255;
            vars->hit_cooldown = respawner_hit_cooldown;
            if (--vars->hits_left <= 0) {
                moby_remove(moby);
                return;
            }
        }
        if (vars->children[0]->state == 80 || vars->children[1]->state == 80 || vars->children[2]->state == 80 || vars->children[3]->state == 80) {
            if (timer_tick(&vars->timer)) {
                vars->timer = respawner_launch_delay;
                for (i = 0; i < 4; i++) {
                    if (vars->children[i]->state == 80) {
                        vars->children[i]->state = 81;
                        vars->children[i]->position = moby->position;
                        vars->children[i]->active = 255;
                        break;
                    }
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_002FBB10 */

/* localdecomp:start func_L01_002FBCD0 */
typedef struct {
    vu0_v4 vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long tag[4];
} ThrusterFlameQuad;
typedef struct { s32 a, b; } ThrusterFlameJointList;
typedef struct { f32 x, y, z; } ThrusterConeVertex;
extern u8 hero[];
extern vu0_v4 camera_position;
extern vu0_v4 thruster_flame_first_quad_corners[] __attribute__((section(".sdata")));
extern vu0_v4 thruster_flame_second_quad_corners[] __attribute__((section(".sdata")));
extern f32 thruster_flame_quad_uvs[][2] __attribute__((section(".sdata")));
extern f32 thruster_flame_back_offset;
extern f32 thruster_flame_height_offset;
extern f32 thruster_flame_side_offset;
extern f32 thruster_flame_axis_height;
__asm__(".extern D_L01_001DC400, 4");
__asm__(".extern D_L01_001DC360, 8");
__asm__(".extern D_L01_001DC3A0, 8");
__asm__(".extern D_L01_001DC3E0, 8");
__asm__(".extern D_L01_001DC404, 4");
__asm__(".extern D_L01_001DC408, 4");
__asm__(".extern D_L01_001DC40C, 4");
extern ThrusterFlameJointList thruster_flame_joints_side_set[];
extern ThrusterFlameJointList thruster_flame_joints_side_clear[];
extern ThrusterConeVertex thruster_cone_vertices[];
extern vu0_v4 thruster_cone_model_vertices[];
extern f32 thruster_cone_uvs[][2];
extern u32 thruster_cone_colors[];
/* Draw callback for one thruster flame: positions the moby's matrix on the backpack (which side
   depends on the second pvar word), then draws the flame quads and the scrolling cone mesh.
   Draws nothing unless the backpack is moby class 0x260 or 0x96C. */
void thruster_pack_flame_draw(u8 *moby) {
    extern s32 hero_camera_allowed(void);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void moby_joint_points_world(void *, s32, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void mat4_identity(void *);
    extern void mat4_multiply(void *, void *, void *);
    extern unsigned long fx_tex0(s32);
    extern void fx_quad_draw(void *, void *, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_strip_vu1_setup(void);
    extern void fx_strip(s32, void *, void *, void *, s32);
    extern f32 rand_range(f32, f32);
    ThrusterFlameQuad quad;
    vu0_v4 matrix[4];
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 up;
    vu0_v4 offset;
    vu0_v4 view[4];
    vu0_v4 local[4];
    vu0_v4 glow[4];
    unsigned long color;
    u8 *vars;
    u8 *ratchet;
    u8 *backpack;
    f32 angle;
    s32 i;
    s32 j;

    ratchet = hero;
    backpack = *(u8 **)(ratchet + 0x12F0);
    vars = *(u8 **)(moby + 0x68);
    if (backpack == 0) {
        return;
    }
    if (*(s16 *)(backpack + 0xAA) != 0x260 && *(s16 *)(backpack + 0xAA) != 0x96C) {
        return;
    }
    quad.tag[2] = 0xFF9000000260UL;
    quad.tag[3] = 0x8000000048UL;
    quad.tag[0] = 0;
    if (hero_camera_allowed() == 2) {
        angle = angle_add(*(f32 *)(ratchet + 0x1580), *(s32 *)(vars + 4) ? 1.5707964f : -1.5707964f);
        offset.x = fast_cos(angle) * thruster_flame_side_offset;
        offset.y = fast_sin(angle) * thruster_flame_side_offset;
        offset.z = 0;
        angle = angle_add(*(f32 *)(ratchet + 0x1580), 3.1415927f);
        up.x = fast_cos(angle) * thruster_flame_back_offset;
        up.y = fast_sin(angle) * thruster_flame_back_offset;
        up.z = 0;
        vec_add_ab(&up, &up, ratchet + 0x80);
        vec_add_ab(&up, &up, &offset);
        up.z += thruster_flame_height_offset;
        to = up;
        from = up;
        to.z += thruster_flame_axis_height;
    } else if (*(s32 *)(vars + 4) != 0) {
        *(ThrusterFlameJointList *)&up = thruster_flame_joints_side_set[0];
        moby_joint_points_world(backpack, 2, &up, &from);
    } else {
        *(ThrusterFlameJointList *)&up = thruster_flame_joints_side_clear[0];
        moby_joint_points_world(backpack, 2, &up, &from);
    }
    *(vu0_q *)&up = 0;
    up.y = 1.0f;
    vec_sub_ab(&matrix[2], &from, &to);
    vec_set_length(&matrix[2], &matrix[2], 1.0f);
    matrix[2].w = 0;
    vec3_cross(&matrix[0], &up, &matrix[2]);
    vec_set_length(&matrix[0], &matrix[0], 1.0f);
    matrix[0].w = 0;
    vec3_cross(&matrix[1], &matrix[2], &matrix[0]);
    matrix[3] = to;
    matrix[1].w = 0;
    matrix[3].w = 1.0f;
    *(vu0_v4 *)(moby + 0xC0) = matrix[0];
    *(vu0_v4 *)(moby + 0xD0) = matrix[1];
    *(vu0_v4 *)(moby + 0xE0) = matrix[2];
    *(vu0_v4 *)(moby + 0x10) = matrix[3];
    color = 0x80800000;
    color |= 0x8080;
    mat4_identity(local);
    local[3].x = 0;
    local[3].y = 0;
    local[3].z = -0.075f;
    local[3].w = 1.0f;
    mat4_multiply(view, matrix, local);
    quad.tag[1] = fx_tex0(12);
    for (i = 0; i < 4; i++) {
        quad.colors[i] = color;
        if (i == 0 || i == 2) {
            vec_scale((f32 *)&quad.vertices[i], (f32 *)&thruster_flame_first_quad_corners[i], *(f32 *)(vars + 0x2C));
        } else {
            vec_scale((f32 *)&quad.vertices[i], (f32 *)&thruster_flame_first_quad_corners[i], *(f32 *)(vars + 0x2C));
            quad.vertices[i].z -= rand_range(0.0f, 0.1f);
        }
        quad.uv[i][0] = thruster_flame_quad_uvs[i][0];
        quad.uv[i][1] = thruster_flame_quad_uvs[i][1];
    }
    fx_quad_draw(&quad, view, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 2) {
            vec_scale((f32 *)&quad.vertices[i], (f32 *)&thruster_flame_second_quad_corners[i], *(f32 *)(vars + 0x2C));
        } else {
            vec_scale((f32 *)&quad.vertices[i], (f32 *)&thruster_flame_second_quad_corners[i], *(f32 *)(vars + 0x2C));
            quad.vertices[i].z -= rand_range(0.0f, 0.1f);
        }
    }
    fx_quad_draw(&quad, view, 0);
    quad.tag[1] = fx_tex0(11);
    vec_scale((f32 *)&glow[3], (f32 *)&matrix[2], -0.13f);
    vec_add_ab(&glow[3], &glow[3], &matrix[3]);
    vec_sub_ab(&glow[0], &camera_position, &glow[3]);
    vec_set_length(&glow[0], &glow[0], 1.0f);
    vec3_cross(&glow[1], &glow[0], hero + 0x2E0);
    vec_set_length(&glow[1], &glow[1], -1.0f);
    vec3_cross(&glow[2], &glow[1], &glow[0]);
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = 0x7F2020FF;
    for (j = 0; j < 4; j++) {
        vec_scale((f32 *)&quad.vertices[j], (f32 *)&thruster_flame_first_quad_corners[j], 0.1f);
        vec4_transform(&quad.vertices[j], &quad.vertices[j], glow);
    }
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(6, fx_tex0(10));
    packet_set_gs_register(0x42, quad.tag[3]);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x4A, 0);
    fx_strip_vu1_setup();
    for (i = 0; i < 196; i++) {
        f32 v;
        vec_scale((f32 *)&offset, (f32 *)&thruster_cone_model_vertices[i], *(f32 *)(vars + 0x20));
        vec4_transform(&offset, &offset, matrix);
        thruster_cone_vertices[i].x = offset.x;
        thruster_cone_vertices[i].y = offset.y;
        thruster_cone_vertices[i].z = offset.z;
        v = thruster_cone_uvs[i][1] - 0.025f;
        thruster_cone_uvs[i][1] = v;
        if (v < -7.0f) {
            thruster_cone_uvs[i][1] = v + 7.0f;
        }
    }
    fx_strip(0x94, thruster_cone_vertices, thruster_cone_colors, thruster_cone_uvs, 1);
    fx_strip(0x32, (u8 *)thruster_cone_vertices + 0x6D8, (u8 *)thruster_cone_colors + 0x248, (u8 *)thruster_cone_uvs + 0x490, 1);
}
/* localdecomp:end func_L01_002FBCD0 */

/* localdecomp:start func_L01_002FC3E8 */
#include "vu0.h"
#include "structs/hero.h"
extern vu0_v4 hero_carried;
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
/* Emits a thruster flame's smoke behind the nozzle, filling the gap since last frame's position
   with extra puffs. The amount, color and growth depend on the hero's state. */
void thruster_pack_emit_smoke(u8 *moby) {
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 rand_range(f32,f32);
    extern void vec_rotate_by_matrix(void *,void *,void *);
    extern u8 *particle_spawn_trailing_spark(void *,void *,s32,s32,s32,s32,f32);
    extern f32 vec_distance(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_smoke(void *,f32,f32,f32,f32,s32,void *,s32,s32);
    vu0_v4 velocity, pos, delta, step;
    u8 *vars=*(u8 **)(moby+0x68);
    struct Hero *ratchet;
    f32 step_fraction, growth;
    s32 i,count,colour;
    u8 *particle;
    velocity.x=fast_cos(rand_angle())*0.05f;
    velocity.y=fast_sin(rand_angle())*0.05f;
    velocity.z=0.0f;
    velocity.z=-rand_range(0.01f,0.03f);
    vec_rotate_by_matrix(&velocity,&velocity,moby+0xC0);
    vec_add_ba(&velocity,&velocity,&hero_carried);
    *(vu0_q *)&pos=*(vu0_q *)(moby+0x10);
    if(*(s32 *)((u8 *)&hero_carried+0x2474)==128) {
        if(frame_counter%3==0)particle_spawn_trailing_spark(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,8,1,10000.0f);
    } else {
        particle_spawn_trailing_spark(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,8,1,10000.0f);
    }
    if(*(s32 *)(vars+0xC)) {
        step_fraction=vec_distance(vars+0x10,&pos)*0.5f;
        vec_sub_ab(&delta,vars+0x10,&pos);
        for(i=1;i<2;i++) {
            vec_set_length(&step,&delta,step_fraction*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle_spawn_trailing_spark(&step,&velocity,0x4F007FFF,0x1FFFFFFF,8,1,10000.0f);
        }
    }
    *(s32 *)vars=rand_below(8);
    velocity.x=0.0f;
    velocity.y=0.0f;
    velocity.z=-0.3f;
    velocity.w=1.0f;
    vec_rotate_by_matrix(&velocity,&velocity,moby+0xC0);
    vec_add_ab(&pos,moby+0x10,&velocity);
    velocity.z=-0.075f;
    velocity.w=1.0f;
    velocity.x=0.0f;
    velocity.y=0.0f;
    vec_rotate_by_matrix(&velocity,&velocity,moby+0xC0);
    velocity.z=0.025f;
    vec_add_ab(&velocity,&velocity,&hero_carried);
    ratchet=(struct Hero *)((u8 *)&hero_carried-0x150);
    colour=0x808080;
    growth=1.075f;
    if(ratchet->state==8) {
        velocity.z-=0.10000000894069672f;
        colour=0xA0A0A0;
        growth=1.0165f;
    }
    if(ratchet->state==128) {
        velocity.z-=0.06000000238418579f;
        colour=0xA0A0A0;
        growth=1.037f;
    }
    {
        particle=particle_spawn_smoke(&pos,0.05f,1.01f,growth,30000.0f,6,&velocity,colour,0);
        if(particle)particle[3]=68;
    }
    if(*(s32 *)(vars+0xC)) {
        step_fraction=vec_distance(vars+0x10,&pos)*0.16667f;
        count=4;
        if(ratchet->state==8)count=2;
        if(ratchet->state==128)count=1;
        vec_sub_ab(&delta,vars+0x10,&pos);
        for(i=1;i<count;i++) {
            vec_set_length(&step,&delta,step_fraction*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle=particle_spawn_smoke(&step,0.05f,1.01f,growth,30000.0f,6,&velocity,colour,0);
            if(particle)particle[3]=68;
        }
    }
    *(vu0_q *)(vars+0x10)=*(vu0_q *)&pos;
    *(s32 *)(vars+0xC)=1;
}
/* localdecomp:end func_L01_002FC3E8 */

/* localdecomp:start func_L01_002FC8A8 */
typedef struct {
    s32 w0;
    s32 side;
    s32 w8;
    s32 wC;
} ThrusterFlameSpawnVars;

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 update_dist;
    u8 drawn;
    s16 draw_dist;
    u8 pad34[0x68 - 0x34];
    ThrusterFlameSpawnVars *p68;
} ThrusterFlameSpawnMoby;

extern ThrusterFlameSpawnMoby *moby_spawn(s32 a0, s32 a1);

/* Spawns a thruster flame moby (class 0xA7) for one side of the pack, side being stored in its
   pvars. Returns the moby, or 0. */
ThrusterFlameSpawnMoby *thruster_pack_flame_spawn(s32 side) {
    ThrusterFlameSpawnMoby *moby = moby_spawn(167, 128);
    if (moby != 0) {
        ThrusterFlameSpawnVars *vars = moby->p68;
        vars->side = side;
        vars->w0 = 0;
        vars->w8 = 0;
        vars->wC = 0;
        moby->update_dist = 255;
        moby->draw_dist = 126;
        moby->drawn = 0;
        moby->b20 = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_002FC8A8 */

/* localdecomp:start func_L01_002FC910 */
typedef struct {
    u8 pad0[0x1B8]; s32 frame;
    u8 pad1BC[0x36E - 0x1BC]; s16 h36E;
    u8 pad370[0x46E - 0x370]; u8 disabled;
    u8 pad46F[0xC18 - 0x46F]; f32 anim;
    u8 padC1C[0x12F0 - 0xC1C]; void *backpack,*clank;
    u8 pad12F8[0x1318 - 0x12F8]; s32 item;
    u8 pad131C[0x25C0 - 0x131C]; u8 *moby;
    s32 state;
    u8 pad25C8[0x2884 - 0x25C8]; s16 suppressed;
} ThrusterHeroView;
typedef struct {
    s32 timer,kind; void *owner; s32 active;
    u8 pad10[0x20 - 0x10];
    f32 cone_scale,b,c,flame_scale,cone_scale_step,db,dc,flame_scale_step;
} ThrusterFlameVars;
extern ThrusterHeroView hero_002FC910;
extern u8 *hero_pad;
extern u16 D_001A8EA4[];
/* Update of the thruster-pack's flame moby: decides from the hero's state whether the thruster
   is firing, grows the flame when it starts, keeps it and emits smoke while it lasts, and
   shrinks it when it stops. Removes itself if the thruster-pack is no longer worn. */
void func_L01_002FC910(u8 *moby)
{
    extern s32 hero_item_in_slot(s32);
    extern s32 pad_button_for(s32,s32);
    extern void moby_remove(void *);
    extern void help_show(s32,s32);
    extern void thruster_pack_flame_draw(u8 *);
    extern void (draw_callback_add_002FC910)(void (*)(u8 *),u8 *);
    extern s32 timer_tick(s32 *);
    extern void thruster_pack_emit_smoke(u8 *);
    s32 firing=0;
    ThrusterFlameVars *vars=*(ThrusterFlameVars **)(moby+0x68);
    if((hero_002FC910.item==3 || hero_item_in_slot(3)==8) && (moby[0x20]==1 || moby[0x20]==3)) {
        ThrusterHeroView *ratchet=&hero_002FC910;
        if((u32)(ratchet->state-11)<4 || (ratchet->state==27 && ratchet->moby[0x42]==ratchet->moby[0x43] && ratchet->anim>=6.0f && ratchet->anim<=16.0f)) {if(!ratchet->disabled)firing=1;}
        if(hero_002FC910.state==135 && (*(s32 *)(hero_pad+0x1A0)&pad_button_for(64,0))) firing=1;
        if(hero_002FC910.state==16 && hero_002FC910.frame<=36)firing=1;
        if(hero_002FC910.state==33 && (hero_002FC910.frame<12 || (hero_002FC910.frame>=28 && hero_002FC910.h36E)))firing=1;
        if(hero_002FC910.state==8)firing=1;
        if(hero_002FC910.state==135)firing=1;
        if(hero_002FC910.suppressed)firing=0;
    }
    switch(moby[0x20]) {
    case 0:
        moby[0x20]=1;
        *(u16 *)(moby+0x34)|=1;
        moby[0x30]=255;
        *(f32 *)(moby+0x18)+=0.5f;
        break;
    case 1:
        if((hero_item_in_slot(3)!=3 && hero_item_in_slot(3)!=8) || !hero_002FC910.clank) {
            moby_remove(moby);
            return;
        }
        if(!D_001A8EA4[0] && hero_002FC910.item==3)help_show(0x18CD,0x161);
        if(firing) {
            moby[0x20]=2;
            vars->timer=2;
            vars->cone_scale_step=0.00625f;
            vars->db=0.1f;
            vars->dc=0.025f;
            vars->flame_scale_step=0.0125f;
            vars->cone_scale=0;
            vars->b=0;
            vars->c=0;
            vars->flame_scale=0;
        }
        break;
    case 2:
        vars->cone_scale+=vars->cone_scale_step;
        vars->b+=vars->db;
        vars->c+=vars->dc;
        vars->flame_scale+=vars->flame_scale_step;
        vars->owner=hero_002FC910.backpack;
        (draw_callback_add_002FC910)(thruster_pack_flame_draw,moby);
        if(timer_tick(&vars->timer)) {
            f32 c, b, a;
            moby[0x20]=3;
            a=0.0125f;
            b=0.2f;
            c=0.05f;
            vars->flame_scale=0.025f;
            vars->cone_scale=a;
            vars->b=b;
            vars->c=c;
            vars->active=0;
        }
        break;
    case 3:
        vars->owner=hero_002FC910.backpack;
        (draw_callback_add_002FC910)(thruster_pack_flame_draw,moby);
        if(!firing) {
            moby[0x20]=4;
            vars->timer=7;
            vars->cone_scale_step=0.0017857142956927419f;
            vars->db=0.02857142873108387f;
            vars->dc=0.0071428571827709675f;
            vars->flame_scale_step=0.0035714285913854837f;
        } else {
            vars->cone_scale=0.0125f;
            thruster_pack_emit_smoke(moby);
        }
        break;
    case 4:
        if(timer_tick(&vars->timer))moby[0x20]=1;
        else {
            vars->cone_scale-=vars->cone_scale_step;
            vars->b-=vars->db;
            vars->c-=vars->dc;
            vars->flame_scale-=vars->flame_scale_step;
            vars->owner=hero_002FC910.backpack;
            (draw_callback_add_002FC910)(thruster_pack_flame_draw,moby);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FC910 */

/* localdecomp:start func_L01_002FCDC0 */
typedef struct { s32 a, b, c; } BombLauncherAimParams;
typedef struct {
    u8 pad0[0x1210];
    s32 buttons;        /* 0x1210 */
    u8 pad1214[0xC];
    s32 health;         /* 0x1220 */
    u8 pad1224[0x25C4 - 0x1224];
    s32 state;          /* 0x25C4 */
    u8 pad25C8[0x25ED - 0x25C8];
    u8 busy;            /* 0x25ED */
    u8 pad25EE[0x28BC - 0x25EE];
    s32 timer;          /* 0x28BC */
} BombLauncherHeroView;
extern BombLauncherAimParams bomb_launcher_aim_params;
extern BombLauncherHeroView hero_002FCDC0;
extern void moby_point_position(void *, s32, void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void lob_velocity(void *, void *, void *, f32, f32, f32, f32, s32);
extern s32 throw_landing_find(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 ammo_use(s32, s32);
extern void hero_fire_anim(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void hero_fire_stop(void);
extern void draw_callback_add_002FCDC0(void (*)(u8 *), u8 *);
extern void bomb_launcher_marker_draw(u8 *);
extern u8 *bomb_spawn(Q_002F98F8 *, Q_002F98F8 *);
extern s32 timer_tick(s32 *);
/* Update of a held bomb-throwing gun: picks a target, solves the lob and predicts where the bomb
   lands. On the fire button, if there is ammo, it plays the firing animation and throws a bomb
   17 frames later, then waits 8 more. */
void bomb_launcher_update(u8 *moby) {
    Q_002F98F8 muzzle[1];
    BombLauncherAimParams aim_params;
    Q_002F98F8 throw_velocity[1];
    Q_002F98F8 *velocity_ptr;
    Q_002F98F8 hit[1];
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *ref;
    BombLauncherHeroView *ratchet;
    u8 *target;
    f32 distance;
    s32 can_fire;

    moby_point_position(moby, 0, muzzle);
    ref = (u8 *)&hero_002FCDC0 + 0x6F0;
    aim_params = bomb_launcher_aim_params;
    target = gun_aim_target(moby + 0x10, ref, 0.39269909262657166f, 0.7853981852531433f, 11.100000381469727f,
                               hit, 0, 0, 0, 0.0f, 0.0f, 0, &aim_params, 1, -1, 0);
    ratchet = &hero_002FCDC0;
    velocity_ptr = throw_velocity;
    distance = 10.0f;
    if (ratchet->state == 29) distance = 11.0f;
    can_fire = 1;
    lob_velocity(velocity_ptr, muzzle, target, 1.5f, distance, 0.20000001788139343f, 0.004399999976158142f, 0);
    *(s32 *)(vars + 0x24) = throw_landing_find(0.004399999976158142f, muzzle, velocity_ptr, vars, vars + 0x10, moby, 0, 0);
    if (ratchet->state == 29) {
        if (timer_tick(&ratchet->timer) == 0) can_fire = 0;
    } else {
        ratchet->timer = 33;
    }
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        *(s32 *)(vars + 0x24) = 0;
    case 1:
        if ((*(s32 *)(hero_pad + 0x1A0) & hero_002FCDC0.buttons) && hero_002FCDC0.busy == 0
            && hero_002FCDC0.health >= 19 && can_fire) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim(-1);
                moby[0x20] = 2;
                *(s32 *)(vars + 0x20) = 17;
            } else if (*(s32 *)(hero_pad + 0x1A4) & hero_002FCDC0.buttons) {
                moby_play_sound(2, 0, moby);
            }
        }
        break;
    case 2:
        if (timer_tick((s32 *)(vars + 0x20))) {
            u8 *bomb = bomb_spawn(muzzle, velocity_ptr);
            *(u8 **)(bomb + 0xB8) = moby;
            hero_fire_stop();
            moby[0x20] = 3;
            *(s32 *)(vars + 0x20) = 8;
        }
        break;
    case 3:
        if (timer_tick((s32 *)(vars + 0x20)) != 0) moby[0x20] = 1;
        break;
    }
    draw_callback_add_002FCDC0(bomb_launcher_marker_draw, moby);
}
/* localdecomp:end func_L01_002FCDC0 */

/* localdecomp:start func_L01_002FD090 */
extern void landing_marker_draw(u8 *, u8 *, s32, s32, float);
/* Draw callback: draws the landing marker of the bomb gun when a landing point was found this
   frame. */
void bomb_launcher_marker_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 36) != 0) {
        landing_marker_draw(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_002FD090 */

/* localdecomp:start func_L01_002FD0C8 */
#include "vu0.h"
__asm__(".extern D_L01_001DC434, 4");
extern f32 hook_gadget_glow_phase;
extern vu0_q hook_gadget_tip_position[1] __attribute__((section(".sdata")));
/* Draw callback of the hook gadget: draws its electric arcs, then three pulsing glow billboards
   at its tip. */
void hook_gadget_glow_draw(u8 *moby) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern void electric_arcs_draw(u8 *);
    extern void fx_billboard(vu0_q *, s32, u32, s32, f32, f32, f32);
    f32 pulse, a, b, c;
    u32 x, y, z;
    hook_gadget_glow_phase = angle_add(hook_gadget_glow_phase, 0.15f);
    pulse = (fast_cos(hook_gadget_glow_phase) + 1.0f) * 0.5f;
    a = pulse * 0.0625f + 0.0625f;
    b = pulse * 0.19999998807907104f + 0.15f;
    c = pulse * 0.125f + 0.125f;
    x = colour_lerp(0x2F007F00, 0x3F007F00, pulse);
    y = colour_lerp(0x2F7F7F7F, 0x5F7F7F7F, pulse);
    z = colour_lerp(0x10208040, 0x10208040, pulse);
    electric_arcs_draw(moby);
    fx_billboard(hook_gadget_tip_position, 0x31, x, 1, c, 0.125f, 0.0f);
    fx_billboard(hook_gadget_tip_position, 0x31, y, 1, a, 0.124f, 0.0f);
    fx_billboard(hook_gadget_tip_position, 0xB, z, 1, b, 0.123f, 0.0f);
}
/* localdecomp:end func_L01_002FD0C8 */

/* localdecomp:start func_L01_002FD288 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, source;
    u8 *target;
    s32 remaining, duration, finished;
} Effect_002FD288;
extern Effect_002FD288 electric_arcs_002FD288[];
extern vu0_q hook_gadget_tip_position[1] __attribute__((section(".sdata")));
/* Starts an electric arc from source to target lasting duration frames, in the first free of
   three slots, with random wobble for its two control points. Does nothing if all are busy. */
void electric_arc_start(s32 source, u8 *target, s32 duration) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *moby_damage_record(u8 *);
    extern void moby_gravity_up(u8 *, f32 *, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    f32 offset[4] __attribute__((aligned(16)));
    Effect_002FD288 *arcs = electric_arcs_002FD288;
    s32 i = 0;
    vu0_q *origin = hook_gadget_tip_position;
    Effect_002FD288 *arc;
    u8 *damage_record;
    for (; i < 3; i++) {
        arc = &arcs[i];
        if (arc->source != 0) continue;
        arc->source = source;
        *(vu0_q *)arc->origin = *origin;
        arc->angle[0] = rand_range(-3.1415927f, 3.1415927f);
        arc->angle[1] = rand_range(-3.1415927f, 3.1415927f);
        arc->angle[2] = rand_range(-3.1415927f, 3.1415927f);
        arc->angle2[0] = rand_range(-3.1415927f, 3.1415927f);
        arc->angle2[1] = rand_range(-3.1415927f, 3.1415927f);
        arc->angle2[2] = rand_range(-3.1415927f, 3.1415927f);
        arc->velocity[0] = rand_range_signed(0.001f, 0.005f);
        arc->velocity[1] = rand_range_signed(0.001f, 0.005f);
        arc->velocity[2] = rand_range_signed(0.001f, 0.005f);
        arc->velocity2[0] = rand_range_signed(0.001f, 0.005f);
        arc->velocity2[1] = rand_range_signed(0.001f, 0.005f);
        arc->velocity2[2] = rand_range_signed(0.001f, 0.005f);
        arc->scale[0] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->scale[1] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->scale[2] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->scale2[0] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->scale2[1] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->scale2[2] = rand_range(3.25f, 4.75f) * 0.5f;
        qzero(arc->pos);
        qzero(arc->second);
        arc->remaining = duration;
        arc->duration = duration;
        arc->timer = 12;
        arc->target = target;
        arc->finished = 0;
        damage_record = moby_damage_record(target);
        if (damage_record != 0) {
            moby_gravity_up(target, offset, 1);
            vec_scale(offset, offset, *(f32 *)(damage_record + 0x10));
            vec_add_ba(arc->attached, offset, target + 0x10);
        } else {
            *(vu0_q *)arc->attached = *(vu0_q *)(target + 0x10);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FD288 */

/* localdecomp:start func_L01_002FD530 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, source;
    u8 *target;
    s32 remaining, duration, finished;
} ElectricArc;
extern ElectricArc electric_arcs[];
extern vu0_q hook_gadget_tip_position[1] __attribute__((section(".sdata")));
/* Advances the electric arcs that start at source: re-anchors them at the gadget's tip, wobbles
   their control points (slower once fully extended), stretches the far end towards the target
   and frees each slot 12 frames after it has arrived. */
void electric_arc_update(s32 source) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *moby_damage_record(u8 *);
    extern void moby_gravity_up(u8 *, f32 *, s32);
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    extern s32 timer_tick(s32 *);
    f32 offset[4] __attribute__((aligned(16)));
    vu0_q *origin = hook_gadget_tip_position;
    ElectricArc *arcs = electric_arcs;
    s32 i;
    ElectricArc *arc;
    u8 *damage_record;
    for (i = 0; i < 3; i++) {
        arc = &arcs[i];
        if (arc->source != source) continue;
        *(vu0_q *)arc->origin = *origin;
        if (arc->remaining) {
            arc->angle[0] = angle_add(arc->angle[0], arc->velocity[0] * 100.0f);
            arc->angle[1] = angle_add(arc->angle[1], arc->velocity[1] * 100.0f);
            arc->angle[2] = angle_add(arc->angle[2], arc->velocity[2] * 100.0f);
            arc->angle2[0] = angle_add(arc->angle2[0], arc->velocity2[0] * 100.0f);
            arc->angle2[1] = angle_add(arc->angle2[1], arc->velocity2[1] * 100.0f);
            arc->angle2[2] = angle_add(arc->angle2[2], arc->velocity2[2] * 100.0f);
        } else {
            arc->angle[0] = angle_add(arc->angle[0], arc->velocity[0] * 50.0f);
            arc->angle[1] = angle_add(arc->angle[1], arc->velocity[1] * 50.0f);
            arc->angle[2] = angle_add(arc->angle[2], arc->velocity[2] * 50.0f);
            arc->angle2[0] = angle_add(arc->angle2[0], arc->velocity2[0] * 50.0f);
            arc->angle2[1] = angle_add(arc->angle2[1], arc->velocity2[1] * 50.0f);
            arc->angle2[2] = angle_add(arc->angle2[2], arc->velocity2[2] * 50.0f);
        }
        arc->pos[0] = fast_cos(arc->angle[0]) * arc->scale[0];
        arc->pos[1] = fast_sin(arc->angle[1]) * arc->scale[1];
        arc->pos[2] = -fast_sin(arc->angle[2]) * arc->scale[2];
        arc->second[0] = fast_cos(arc->angle2[0]) * arc->scale2[0];
        arc->second[1] = fast_sin(arc->angle2[1]) * arc->scale2[1];
        arc->second[2] = -fast_sin(arc->angle2[2]) * arc->scale2[2];
        if (arc->target) {
            damage_record = moby_damage_record(arc->target);
            if (damage_record) {
                moby_gravity_up(arc->target, offset, 1);
                vec_scale(offset, offset, *(f32 *)(damage_record + 0x10));
                vec_add_ab(arc->attached, offset, arc->target + 0x10);
            } else {
                *(vu0_q *)arc->attached = *(vu0_q *)(arc->target + 0x10);
            }
            vec3_lerp(arc->attached, arc->origin, arc->attached, 1.0f - (f32)arc->remaining / (f32)arc->duration);
        }
        if (timer_tick(&arc->remaining)) {
            if (!arc->finished) arc->finished = 1;
            if (timer_tick(&arc->timer)) arc->source = 0;
        }
    }
}
/* localdecomp:end func_L01_002FD530 */

/* localdecomp:start func_L01_002FD818 */
extern void electric_arc_draw(u8 *, void *);
extern void fx_billboard(vu0_q *, s32, u32, s32, f32, f32, f32);
/* Draws the electric arcs that start at source, adding three glows at the far end of those that
   have reached their target. */
void electric_arcs_draw(u8 *source) {
    s32 i;
    ElectricArc *arc;

    for (i = 0; i < 3; i++) {
        ElectricArc *arcs = electric_arcs;
        arc = &arcs[i];
        if (arc->source == (s32)source) {
            electric_arc_draw(source, arc);
            if (arc->remaining == 0) {
                fx_billboard((vu0_q *)arc->attached, 0x31, 0x3F007F00, 1, rand_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                fx_billboard((vu0_q *)arc->attached, 0x31, 0x5F7F7F7F, 1, rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                fx_billboard((vu0_q *)arc->attached, 0xB, 0x10003F00, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_002FD818 */

/* localdecomp:start func_L01_002FD988 */
/* Fills a quad buffer with the default GS tag words, texture coordinates and a unit square in
   the y-z plane. */
void ribbon_quad_init(f32 *quad) {
    *(long *)(quad + 32) = 0x0000FF9000000260L;
    *(long *)(quad + 28) = 0;
    quad[20] = 0.0f;
    quad[21] = 0.0f;
    quad[22] = 1.0f;
    quad[23] = 0.0f;
    quad[24] = 0.0f;
    quad[25] = 1.0f;
    quad[26] = 1.0f;
    quad[27] = 1.0f;
    quad[2] = -1.0f;
    quad[6] = 1.0f;
    quad[10] = -1.0f;
    quad[14] = 1.0f;
    quad[1] = -1.0f;
    quad[5] = -1.0f;
    quad[9] = 1.0f;
    quad[13] = 1.0f;
    quad[0] = 0.0f;
    quad[4] = 0.0f;
    quad[8] = 0.0f;
    quad[12] = 0.0f;
    quad[3] = 1.0f;
    quad[7] = 1.0f;
    quad[11] = 1.0f;
    quad[15] = 1.0f;
}
/* localdecomp:end func_L01_002FD988 */

/* localdecomp:start func_L01_002FDA10 */
#include "vu0.h"
/* Draws one electric arc: samples 24 points on a cubic curve between its two ends, jitters them
   and draws them as a ribbon that is brighter while the arc's fade timer is 6 or more. */
void electric_arc_draw(u8 *source, void *arc_ptr) {
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void electric_arc_ribbon_draw_002FDA10(void *, s32, void *, s32);
    ElectricArc *arc = (ElectricArc *)arc_ptr;
    vu0_q points[25];
    vu0_v4 control_a, control_b, jitter;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 24; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)arc->origin));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)arc->attached));
        *(vu0_q *)&control_a = *(vu0_q *)arc->pos;
        *(vu0_q *)&control_b = *(vu0_q *)arc->second;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&control_a));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_a) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&control_b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_b) : "j"(qb));
        vec_cubic(out, arc->origin, arc->attached, &control_a, &control_b, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length(&jitter, &jitter, 0.075f);
        vec_add_ab(out, out, &jitter);
    }
    if (arc->timer >= 6) electric_arc_ribbon_draw_002FDA10(source, rand_int(64, 128), points, 25);
    else electric_arc_ribbon_draw_002FDA10(source, rand_int(0, 64), points, 25);
}
/* localdecomp:end func_L01_002FDA10 */

/* localdecomp:start func_L01_002FDBD8 */
/* Sets the last of n points by continuing the line through the two before it. */
void points_extrapolate_end(f32 (*points)[4], s32 count) {
    f32 step[4];

    vec_sub_ab(step, points[count - 2], points[count - 3]);
    vec_add_ab(points[count - 1], points[count - 2], step);
}
/* localdecomp:end func_L01_002FDBD8 */

/* localdecomp:start func_L01_002FDC18 */
#include "vu0.h"
/* Draws a list of points as a camera-facing ribbon made of two layers, a thin core and a wider
   glow with a scrolling texture. alpha is the blend strength; the glow gets a third of it. */
void electric_arc_ribbon_draw(s32 unused, s32 alpha, f32 (*points)[4], s32 count) {
    extern unsigned long fx_tex0(s32);
    extern void points_extrapolate_end(f32 (*)[4], s32);
    extern void ribbon_quad_init(f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec4_transform(f32 *, f32 *, f32 *);
    extern void fx_quad_draw(f32 *, s32, s32);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 glow_quad[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_edge[4] __attribute__((aligned(16)));
    f32 glow_edge[4] __attribute__((aligned(16)));
    s32 i;
    s32 edgeColour = 0x8000FF00;
    unsigned long texture;
    f32 u, v;
    f32 k;
    texture = fx_tex0(43);
    *(unsigned long *)(core_quad + 28) = 0;
    *(unsigned long *)(core_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core_quad + 34) = ((unsigned long)(u32)alpha << 32) | 104;
    *(s32 *)(core_quad + 17) = 0x7FFFFFFF;
    *(s32 *)(core_quad + 16) = 0x7FFFFFFF;
    *(unsigned long *)(core_quad + 30) = texture;
    texture = fx_tex0(43);
    *(unsigned long *)(glow_quad + 28) = 0;
    *(unsigned long *)(glow_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(glow_quad + 34) = ((unsigned long)(u32)(alpha / 3) << 32) | 104;
    *(unsigned long *)(glow_quad + 30) = texture;
    *(vu0_q *)core_edge = 0;
    *(vu0_q *)glow_edge = 0;
    core_edge[2] = 0.05f;
    glow_edge[2] = 0.2f;
    *(s32 *)(core_quad + 17) = edgeColour;
    *(s32 *)(glow_quad + 16) = edgeColour;
    core_edge[3] = 1.0f; glow_edge[3] = 1.0f;
    points_extrapolate_end(points, count);
    ribbon_quad_init(core_quad);
    ribbon_quad_init(glow_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    glow_quad[20]=0.0f; glow_quad[21]=0.0f; glow_quad[22]=0.0f; glow_quad[23]=1.0f;
    glow_quad[24]=0.33f; glow_quad[25]=0.0f; glow_quad[26]=0.33f; glow_quad[27]=1.0f;
    vec_sub_ba(axis, points[1], points[0]);
    vec_set_length(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&camera_position, points[0]);
    vec3_cross(side, eye, axis);
    vec_set_length(side, side, 1.0f);
    /* axis, eye, side and pos are used together as the matrix that places each cross-section. */
    vec3_cross(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_edge;
    vec_scale(core_quad + 4, core_quad, -1.0f);
    vec4_transform(core_quad, core_quad, axis);
    vec4_transform(core_quad + 4, core_quad + 4, axis);
    *(vu0_q *)glow_quad = *(vu0_q *)glow_edge;
    vec_scale(glow_quad + 4, glow_quad, -1.0f);
    vec4_transform(glow_quad, glow_quad, axis);
    vec4_transform(glow_quad + 4, glow_quad + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(core_quad + 8) = *(vu0_q *)core_edge;
        vec_scale(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)(glow_quad + 8) = *(vu0_q *)glow_edge;
        vec_scale(glow_quad + 12, glow_quad + 8, -1.0f);
        vec_sub_ab(axis, points[i + 1], points[i]);
        vec_set_length(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&camera_position, points[i]);
        vec3_cross(side, eye, axis);
        vec_set_length(side, side, 1.0f);
        vec3_cross(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform(core_quad + 8, core_quad + 8, axis);
        vec4_transform(core_quad + 12, core_quad + 12, axis);
        vec4_transform(glow_quad + 8, glow_quad + 8, axis);
        k = 0.33f;
        vec4_transform(glow_quad + 12, glow_quad + 12, axis);
        *(s32 *)(core_quad + 19) = 0x7F7F7F7F;
        *(s32 *)(core_quad + 18) = 0x7F7F7F7F;
        *(s32 *)(glow_quad + 19) = edgeColour;
        *(s32 *)(glow_quad + 18) = edgeColour;
        fx_quad_draw(core_quad, 0, 0);
        fx_quad_draw(glow_quad, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow_quad[20] = u; glow_quad[24] = v; glow_quad[22] = u; glow_quad[26] = v;
        *(vu0_q *)core_quad = *(vu0_q *)(core_quad + 8);
        *(vu0_q *)(core_quad + 4) = *(vu0_q *)(core_quad + 12);
        *(vu0_q *)glow_quad = *(vu0_q *)(glow_quad + 8);
        *(vu0_q *)(glow_quad + 4) = *(vu0_q *)(glow_quad + 12);
    }
}
/* localdecomp:end func_L01_002FDC18 */

/* localdecomp:start func_L01_002FE0A0 */
extern f32 zero_vector;
extern u8 *hydra_glow_textures[];
/* Spawns sparks at pos: half the time a large ember at the point, and half the time a smaller
   one jittered by up to 0.04 units. The second argument is not used. */
void tether_spark_spawn(f32 *pos, f32 *unused, f32 size) {
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_ember(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    f32 point[4];
    u8 *p;
    size *= 210000.0f;
    if (rand_below(2)) {
        s32 spin = (s32)rand_range_signed(1.0f, -1.0f);
        p = particle_spawn_ember(pos, &zero_vector, 2, 6, 0x20FF40, spin, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) p[2] = hydra_glow_textures[0][1];
    }
    point[0] = pos[0] + rand_range_signed(0.0f, 0.04f);
    point[1] = pos[1] + rand_range_signed(0.0f, 0.04f);
    point[2] = pos[2] + rand_range_signed(0.0f, 0.04f);
    if (rand_below(2)) {
        s32 spin = (s32)rand_range_signed(1.0f, -1.0f);
        p = particle_spawn_ember(point, &zero_vector, 2, 127, 0x20FF40, spin, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) {
            p[3] = rand_below(2) ? 72 : 68;
            p[2] = hydra_glow_textures[0][0];
        }
    }
}
/* localdecomp:end func_L01_002FE0A0 */

/* localdecomp:start func_L01_002FE280 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_002FE280;
typedef struct {
    V4_002FE280 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long tag[4];
} TetherBeamQuad;
typedef struct {
    u8 pad0[0x14];
    u8 *hook;
    f32 wave_phase;
    f32 wave_length;
    f32 wave_amplitude;
    f32 uv_scroll;
} TetherBeamVars;
__asm__(".extern D_L01_001DC438, 4");
extern s32 tether_beam_blend_a;
__asm__(".extern D_L01_001DC43C, 4");
extern s32 tether_beam_blend_b;
__asm__(".extern D_L01_001DC440, 4");
extern s32 tether_beam_blend_c;
__asm__(".extern D_L01_001DC444, 4");
extern s32 tether_beam_blend_d;
__asm__(".extern D_L01_001DC448, 4");
extern u32 tether_beam_color;
__asm__(".extern D_L01_001DC44C, 4");
extern s32 tether_beam_texture;
__asm__(".extern D_L01_001DC450, 4");
extern s32 tether_beam_wide_texture;
extern f32 game_camera[];
extern u8 *sparkle_textures[];
extern unsigned long fx_tex0(int);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void fx_billboard(vu0_q *, s32, u32, s32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 angle_wrap_front(f32);
extern void fx_quad_draw(void *, s32, s32);
extern void tether_spark_spawn(f32 *, f32 *, f32);

/* Draw callback for the tether beam from the hook back to the gadget's tip: two layered ribbons
   with a scrolling texture and a sine wobble, plus sparks and glows at the hook end. */
void tether_beam_draw(u8 *moby) {
    TetherBeamQuad q;
    V4_002FE280 start;
    V4_002FE280 cur;
    V4_002FE280 end;
    V4_002FE280 direction;
    V4_002FE280 side;
    V4_002FE280 up;
    V4_002FE280 tmp;
    V4_002FE280 to;
    V4_002FE280 off;
    V4_002FE280 joint;
    V4_002FE280 pos;
    V4_002FE280 vel;
    TetherBeamVars *vars;
    s32 i;
    s32 n;
    f32 ang;
    f32 dang;
    f32 width;
    f32 length;
    f32 travelled;
    f32 step;
    f32 wave;
    f32 s;
    f32 sn;
    f32 a;
    f32 amp;
    f32 sc;
    u8 *r;
    s32 k;
    unsigned long tex;
    unsigned long t2 = 0xFF9000000260;

    vars = *(TetherBeamVars **)(moby + 0x68);
    if (vars == 0) {
        return;
    }
    vars->uv_scroll += 0.2f;
    if (vars->uv_scroll >= 3.0f) {
        vars->uv_scroll = 0.0f;
    }
    moby_point_position(moby, 1, &joint);
    tether_spark_spawn((f32 *)&joint, &zero_vector, 0.25f);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            tether_beam_texture = tether_beam_wide_texture;
            tether_beam_color = 0x3020FF20;
            width = 0.11f;
        } else {
            tether_beam_texture = 0x45;
            tether_beam_color = 0x80208040;
            width = 0.05f;
        }
        tex = fx_tex0(tether_beam_texture);
        q.col[3] = tether_beam_color;
        q.col[2] = tether_beam_color;
        q.col[1] = tether_beam_color;
        q.col[0] = tether_beam_color;
        q.tag[1] = tex;
        q.tag[3] = (long)tether_beam_blend_a | ((long)tether_beam_blend_b << 2) | ((long)tether_beam_blend_c << 4)
                 | ((long)tether_beam_blend_d << 6) | 0xFF00000000;
        q.tag[2] = t2;
        q.tag[0] = 0;
        q.uv[0][0] = vars->uv_scroll + 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = vars->uv_scroll + 1.0f;
        q.uv[1][1] = 0.0f;
        q.uv[2][0] = vars->uv_scroll + 0.0f;
        q.uv[2][1] = 1.0f;
        q.uv[3][0] = vars->uv_scroll + 1.0f;
        q.uv[3][1] = 1.0f;
        moby_point_position(moby, 1, &end);
        start = *(V4_002FE280 *)(vars->hook + 0x10);
        cur = start;
        dang = fast_atan2(game_camera[0x140 / 4] - *(f32 *)(moby + 0x10),
                            game_camera[0x144 / 4] - *(f32 *)(moby + 0x14));
        n = rand_range_signed(2.0f, 5.0f);
        pos.x = *(f32 *)(moby + 0x10) + rand_range(-0.01f, 0.01f);
        pos.y = *(f32 *)(moby + 0x14) + rand_range(-0.01f, 0.01f);
        pos.z = *(f32 *)(moby + 0x18) + rand_range(-0.01f, 0.01f);
        s = rand_range(0.4f, 0.6f);
        sc = rand_range(4.5f, 6.0f);
        ang = angle_add(dang, rand_range_signed(0.0f, 1.3962634f));
        sc *= 0.020000001f;
        vel.x = fast_cos(ang) * sc;
        vel.y = fast_sin(ang) * sc;
        vel.z = 0.0f;
        vel.z = rand_range(0.0f, 0.5f);
        vel.z *= 0.020000001f;
        particle_spawn_sprite(&start, &vel, (rand_int(15, 25) * 5 + 2) / 6, 0x40FF7F, n, 0x7F, 0x7F,
                          s * 210000.0f, 2100.0f, 0.0064000003f, 6);
        n = -(n * 2);
        k = rand_int(15, 25);
        s *= 3.0f;
        r = particle_spawn_sprite(&start, &vel, (k * 5 + 2) / 6, 0xFF20, n, 0x30, 0x30,
                              s * 210000.0f, 4200.0f, 0.0064000003f, 0);
        if (r != 0) {
            r[2] = sparkle_textures[0][0];
        }
        fx_billboard((vu0_q *)&start, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
        fx_billboard((vu0_q *)&start, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
        fx_billboard((vu0_q *)&start, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
        vec_sub_ab(&direction, &end, &start);
        length = vec_length(&direction);
        tmp = direction;
        tmp.z -= 0.1f;
        vec3_cross(&side, &direction, &tmp);
        vec3_cross(&up, &direction, &side);
        q.v[0] = start;
        q.v[2] = start;
        q.v[2].z += width;
        q.v[0].z -= width;
        amp = fast_cos(angle_wrap_front(vars->wave_phase));
        travelled = 0.0f;
        while (travelled < length) {
            step = 0.4f;
            if (length - travelled < step) {
                step = length - travelled;
            }
            travelled += step;
            a = travelled * 3.1415927f;
            sn = fast_sin(a / length);
            wave = fast_sin(angle_wrap_front(a / vars->wave_length)) * sn;
            wave *= amp;
            wave *= vars->wave_amplitude;
            vec_set_length(&direction, &direction, step);
            vec_add_ab(&cur, &cur, &direction);
            q.v[1] = cur;
            q.v[3] = cur;
            vec_sub_ba(&to, &camera_position, &cur);
            vec3_cross(&off, &to, &direction);
            vec_set_length(&off, &off, width);
            vec_add_ab(&q.v[1], &q.v[1], &off);
            vec_sub_ab(&q.v[3], &q.v[3], &off);
            vec_set_length(&tmp, &side, wave);
            vec_add_ab(&q.v[1], &q.v[1], &tmp);
            vec_add_ab(&q.v[3], &q.v[3], &tmp);
            fx_quad_draw(&q, 0, 1);
            start = cur;
            q.v[0] = q.v[1];
            q.v[2] = q.v[3];
        }
    }
}
/* localdecomp:end func_L01_002FE280 */
