#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
extern struct Hero hero_us;
extern s32 hero_camera_allowed(void);

/* localdecomp:start func_L01_0050F410 */
extern f32 vec_distance_squared(void *, void *);
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 mirror_mode_active_us;
__asm__(".extern D_001D5477, 16");
extern f32 D_L01_001DC0C0_0050F410[2];
__asm__(".extern D_L01_001DC0C0_0050F410, 4");
extern f32 hero_fp_gun_bob_phase_us[];
extern u8 D_L01_001DFBC0_0050F410;
__asm__(".extern D_L01_001DFBC0_0050F410, 16");
extern u8 camera_transform_us[];
extern u8 coll_hit_point_us_l01[];
extern vu0_q D_L01_001E2AD0[];
/* First person only: places the hand item's moby in front of the camera using offsets from its
   weapon row, with a small bob, and pulls it back when a line test finds something in front. */
void hero_fp_gun_place_us(void) {
    extern s32 hero_slot_holds_item_30_us(s32);
    extern void moby_update_bounds_us(struct Moby *);
    extern void mat4_from_mat3_us(void *, void *);
    extern s32 hero_camera_allowed(void);
    extern void approach_float_us(f32 *, f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_sin_us(f32);
    extern void vec4_transform_us(HeroFacingVector *, HeroFacingVector *, HeroFacingMatrix *);
    extern void matrix_from_angles_us(HeroFacingMatrix *, u8 *);
    extern void matrix_multiply_us(void *, void *, void *);
    extern void matrix_to_angles_us(void *, void *);
    extern void matrix_from_angles_xyz_us(void *, void *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern s32 coll_line_us(void *, void *, s32, u8 *, s32);
    extern f32 vec_distance_us(void *, void *);
    extern void approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
    extern void copy_matrix_rows3_us(void *, void *);
    Mat4Rows matrix, rotation;
    GatlingVec4 offset, point, delta;
    struct Hero *g = &hero_us;
    struct Moby *m = g->item_slots[0].moby;
    u8 *weapon;
    u8 *attachment;
    struct ClassL01_0050f410Record *base;
    f32 speed, radius, height;
    if (m == 0) return;
    if (m->oclass == 0x47) {
        if (g->item_slots[0].unk_3C == 0 && m->state == 0) {
            m->in_view = 0;
            m->mode_flags |= 1;
        } else {
            m->in_view = 1;
            m->mode_flags &= ~1;
        }
        return;
    }
    if (hero_slot_holds_item_30_us(0)) {
        m->in_view = 0;
        m->mode_flags |= 1;
        if ((*(void (**)(u8 *))&m->update)) ((*(void (**)(u8 *))&m->update))(m);
        moby_update_bounds_us(m);
        return;
    }
    weapon = &weapon_table_l01_us[item_weapon_rows_us[g->item_slots[0].item]];
    mat4_from_mat3_us(&matrix, g->look_cam_matrix);
    attachment = weapon + 0xA0;
    offset.q = *(vu0_q *)attachment;
    offset.f[0] += g->unk_16B8;
    matrix.row[3].q = *(vu0_q *)&g->look_cam_matrix[3];
    matrix.row[3].f[3] = 1.0f;
    if (mirror_mode_active_us != 0 && !hero_camera_allowed()) offset.f[1] = -offset.f[1];
    {
        struct Hero *h = &hero_us;
        if (h->speed_own_b > 0.02f) {
            speed = D_L01_001DC0C0_0050F410[1] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        } else {
            speed = D_L01_001DC0C0_0050F410[0] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        }
    }
    approach_float_us(hero_fp_gun_bob_phase_us, speed, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME);
    base = (u8 *)hero_fp_gun_bob_phase_us - 0x16C4;
    base->unk_16C0 = angle_add_us(base->unk_16C0, base->unk_16C4);
    offset.f[2] += fast_sin_us(base->unk_16C0) * 0.02f;
    vec4_transform_us(&m->position, &offset, (HeroFacingMatrix *)&matrix);
    if (!hero_camera_allowed()) {
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(m->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(base->carried));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(m->position) : "j"(qr));
        }
    }
    matrix_from_angles_us((HeroFacingMatrix *)&rotation, attachment + 0x10);
    matrix_multiply_us(m->matrix, &matrix, &rotation);
    matrix_to_angles_us(m->matrix, &m->rotation);
    matrix_from_angles_xyz_us((u8 *)hero_fp_gun_bob_phase_us - 0x1C4, &m->rotation);
    m->in_view = 1;
    m->mode_flags &= ~1;
    moby_update_bounds_us(m);
    if (((D_L01_001DFBC0_0050F410 ^ 1) & 1) != 0) {
        f32 scale = 0.0009765625f;
        radius = m->bsphere.w * scale;
        vec_scale_us(point.f, (f32 *)m, scale);
        vec_set_length_us(delta.f, &m->matrix[1].x, radius * -1.2f);
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&delta));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&delta) : "j"(qr));
        }
        if (ASIA_ONLY(vec_distance_squared(camera_transform_us, &delta) < 3600.0f &&)
            coll_line_us(camera_transform_us, &delta, 0, base->body_moby, 0)) {
            height = (base->unk_16B8 - radius) + vec_distance_us(coll_hit_point_us_l01, &point);
            base->pull_back = height;
            if (height > 0.0f) base->pull_back = 0.0f;
            else if (height < -1.5f) base->pull_back = -1.5f;
        } else {
            struct Hero *h = ASIA_OR(&hero_us, (struct Hero *)base);

            *(s32 *)&h->pull_back = 0;
        }
    }
    {
    struct Hero *tail = &hero_us;
    if (tail->no_hold) tail->pull_back = -1.5f;
    approach_eased_us(&tail->unk_16B8, tail->unk_16B4, tail->pull_back, 0.00416666688f, 0.00416666688f, 0.0833333358f);
    copy_matrix_rows3_us(tail->aim_matrix, &matrix);
    {
        vu0_q a = *(vu0_q *)&matrix;
        vu0_q b = D_L01_001E2AD0[0];
        *(vu0_q *)&tail->aim_matrix[3] = a;
        *(vu0_q *)&tail->aim_angles = b;
    }
    if ((*(void (**)(u8 *))&m->update)) ((*(void (**)(u8 *))&m->update))(m);
    }
}
/* localdecomp:end func_L01_0050F410 */
