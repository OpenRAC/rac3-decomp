#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/hero.h"
extern void *moby_spawn_us(s32, s32);

/* localdecomp:start func_L01_00382E18 */
typedef struct {
    vu0_v4 pos;
    vu0_v4 unk_10;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 fwd;
} RynoCameraAxes;
extern struct Hero D_001A4BE0_00382E18;
extern RynoCameraAxes D_L01_001E2A40_00382E18;
extern vu0_v4 coll_hit_point_us_l01;
extern s16 D_L01_001E01C0_00382E18[] __attribute__((section(".sdata")));
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];

/* Spawns a RY3NO missile (class 0x1873) at position, oriented from the camera, the weapon or the
   line to its target, and fills in its flight data. Returns the missile, or 0 if none could be
   spawned. */
struct Moby *ryno_missile_spawn_us(struct RynoMissileWeapon *owner, vu0_q *position, u8 *target, vu0_q *data) {
    extern void target_mark_draw(void *, void *, s32);
    extern void vec_scale_us(vu0_q *, vu0_q *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern void vec3_cross_us(void *, void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void moby_update_bounds_us(void *);
    extern void append_unique_moby_index(void *, short *, short);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_v4 tpos, start, off1, off2, end, delta;
    struct Moby *obj;
    struct ClassL01_00382e18Vars *d;
    f32 *p;
    u8 *r0, *r1, *r2;

    obj = moby_spawn_us(0x1873, 0x80);
    if (obj) {
        *(vu0_q *)&obj->position = *position;
        d = obj->pvar;
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->in_view = 1;
        obj->mode_flags |= 0x100;
        obj->state = 0;
        d->unk_50 = -1;
        if (target) {
            target_mark_draw(&tpos, target, 0);
            d->target = target;
        } else {
            qzero(&tpos);
        }
        if (D_001A4BE0_00382E18.state == 0x1D) {
            r0 = obj->matrix;
            r1 = &obj->matrix[1];
            r2 = &obj->matrix[2];
            *(vu0_q *)r0 = *(vu0_q *)&D_L01_001E2A40_00382E18.right;
            *(vu0_q *)r1 = *(vu0_q *)&D_L01_001E2A40_00382E18.up;
            *(vu0_q *)r2 = *(vu0_q *)&D_L01_001E2A40_00382E18.fwd;
            obj->position = D_L01_001E2A40_00382E18.pos;
            vec_scale_us((vu0_q *)&start, (vu0_q *)&D_L01_001E2A40_00382E18.fwd, -0.2f);
            vec_add_ba(&obj->position, &obj->position, &start);
            vec_scale_us((vu0_q *)&off1, (vu0_q *)&D_L01_001E2A40_00382E18.up, -0.25f);
            vec_add_ba(&obj->position, &obj->position, &off1);
            vec_scale_us((vu0_q *)&off2, (vu0_q *)&D_L01_001E2A40_00382E18.right, 0.0f);
            vec_add_ab(&obj->position, &obj->position, &off2);
            if (target) {
                vec_sub_ab(r0, &tpos, &obj->position);
                vec_set_length_us(r0, r0, 1.0f);
                vec3_cross_us(r1, r0, &D_001A4BE0_00382E18.body_moby->matrix[2]);
                vec_set_length_us(r1, r1, 1.0f);
                vec3_cross_us(r2, r1, r0);
            } else {
                vec_scale_us((vu0_q *)&end, (vu0_q *)&D_L01_001E2A40_00382E18.right, 30.0f);
                vec_add_ab(&end, &D_L01_001E2A40_00382E18.pos, &end);
                if (coll_line_us(&D_L01_001E2A40_00382E18.pos, &end, 0, (u8 *)D_001A4BE0_00382E18.body_moby, 0)) {
                    end = coll_hit_point_us_l01;
                }
                vec_sub_ab(&delta, &end, &obj->position);
                vec_set_length_us(r0, &delta, 1.0f);
                vec3_cross_us(r1, r0, &D_001A4BE0_00382E18.body_moby->matrix[2]);
                vec_set_length_us(r1, r1, 1.0f);
                vec3_cross_us(r2, r1, r0);
            }
        } else if (D_001A4BE0_00382E18.gun_points_up == 1) {
            vec_set_length_us(obj->matrix, &owner->unk_D0, -1.0f);
            vec_scale_us(&obj->matrix[1], &owner->unk_C0, -1.0f);
            obj->matrix[2] = owner->unk_E0;
        } else if (D_001A4BE0_00382E18.look_cam_mode == 1 && !target) {
            *(vu0_q *)&obj->matrix[0] = *(vu0_q *)&D_L01_001E2A40_00382E18.right;
            *(vu0_q *)&obj->matrix[1] = *(vu0_q *)&D_L01_001E2A40_00382E18.up;
            obj->matrix[2] = D_L01_001E2A40_00382E18.fwd;
        } else if (target) {
            vec_sub_ab(obj->matrix, &tpos, &obj->position);
            vec_set_length_us(obj->matrix, obj->matrix, 1.0f);
            vec3_cross_us(&obj->matrix[1], obj->matrix, &D_001A4BE0_00382E18.body_moby->matrix[2]);
            vec_set_length_us(&obj->matrix[1], &obj->matrix[1], 1.0f);
            vec3_cross_us(&obj->matrix[2], &obj->matrix[1], obj->matrix);
        } else {
            obj->matrix[0] = D_001A4BE0_00382E18.aim_matrix[3];
            vec3_cross_us(&obj->matrix[1], obj->matrix, &D_001A4BE0_00382E18.aim_matrix[2]);
            vec_set_length_us(&obj->matrix[1], &obj->matrix[1], 1.0f);
            vec3_cross_us(&obj->matrix[2], &obj->matrix[1], obj->matrix);
        }
        obj->matrix[0].w = obj->matrix[1].w = obj->matrix[2].w = 0.0f;
        d->owner = owner;
        d->unk_1C = rand_range_us(4.0f, 10.0f);
        d->unk_20 = rand_range_signed_us(6.0f, 10.0f);
        d->unk_18 = (weapon_table_l01_us + item_weapon_rows_us[0x97])->shot_speed * 0.016666668f;
        d->angle = rand_angle_us();
        d->unk_27 = 1;
        d->unk_26 = 1;
        d->unk_30 = obj->matrix[0];
        *(vu0_q *)&d->unk_40 = *data;
        d->unk_24 = 300;
        if (target) {
            p = (f32 *)(target + 0x10);
            d->unk_00 = p[0];
            d->unk_04 = p[1];
            d->unk_08 = p[2];
        }
        start = owner->unk_10;
        start.z = ((vu0_v4 *) position)->z;
        if (coll_line_us(&start, position, 0, (u8 *)D_001A4BE0_00382E18.body_moby, 0)) {
            obj->class_byte = 1;
            obj->position = coll_hit_point_us_l01;
        }
        moby_update_bounds_us(obj);
        append_unique_moby_index(obj, D_L01_001E01C0_00382E18, 31);
        d->curve = projectile_curve_acquire(obj, 0, 0.6f, 1.0f, 1.0f);
        obj->scale *= 2.5f;
    }
    return obj;
}
/* localdecomp:end func_L01_00382E18 */
