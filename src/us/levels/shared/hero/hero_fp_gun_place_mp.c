#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"

/* localdecomp:start func_L39_00643980 */


extern s32 D_001A5E5C __attribute__((section(".data")));
extern const f32 D_001DAA30_sda;
extern f32 D_L39_002462C4;
extern s32 frame_count_mp_us;
extern u8 D_L39_0049C990[];
extern u8 coll_hit_point_mp_us[];

extern void hero_hand_item_show_settled_mp(struct MpHero *a, struct Moby *b);
extern s32 hero_camera_option_active_mp_us(void *);
extern void moby_update_bounds_us(void *);
extern void mat4_from_mat3_us(void *, void *);
extern void copy_matrix_rows3_us(void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void vec4_transform_us(void *, void *, void *);
extern void matrix_from_angles_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void matrix_from_angles_xyz_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec_distance_us(void *, void *);
extern void approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
extern void vec3_cross_us(void *, void *, void *);

/* Places the item moby of slot 0 in front of the first-person camera from the weapon's offsets,
   with a small bob, and pulls it back when a ray finds something in the way. Also saves the
   camera and item transforms; in other camera modes it only updates the moby. */
void hero_fp_gun_place_mp_us(struct MpHero *a) {
    struct Moby *m = a->item_moby;
    s32 st;
    s32 skip;
    u8 *ent;
    f32 k;
    f32 t;
    vu0_v4 mtx[4];
    vu0_v4 rot[4];
    vu0_v4 pos;
    vu0_v4 v90;
    vu0_v4 vA0;

    if (m == 0) {
        return;
    }
    if (m->oclass == 0x18AB) {
        hero_hand_item_show_settled_mp(a, m);
        return;
    }
    st = -1;
    if (a->unk_474 == 2) {
        st = a->item_in_hand;
    }
    if (st == 6 || st == 12) {
        skip = 1;
    } else {
        skip = 0;
    }
    if (skip) {
        m->mode_flags |= 1;
        m->in_view = 0;
        if ((*(void (**)(void *))&m->update)) {
            ((*(void (**)(void *))&m->update))(m);
        }
        moby_update_bounds_us(m);
        return;
    }
    if (a->look_cam_mode != 2) {
        if ((*(void (**)(void *))&m->update)) {
            ((*(void (**)(void *))&m->update))(m);
        }
        moby_update_bounds_us(m);
        return;
    }
    ent = D_L39_0049C990 + a->item_in_hand * 128;
    k = 0.15f;
    if (D_001A5E5C == 2) {
        k = 0.1f;
    }
    mat4_from_mat3_us(mtx, &a->look_cam_matrix);
    mtx[3] = *(vu0_v4 *)&a->unk_11D0;
    mtx[3].w = 1.0f;
    pos = *(vu0_v4 *)ent;
    pos.x += a->unk_1318;
    pos.z -= k;
    pos.y += 0.05f;
    t = (0.02f < a->flat_speed ? D_L39_002462C4 : D_001DAA30_sda) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    approach_float_us(&a->unk_1324, t, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME);
    a->unk_1320 = angle_add_us(a->unk_1320, a->unk_1324);
    pos.z += fast_sin_us(a->unk_1320) * 0.02f;
    vec4_transform_us(&m->position, &pos, mtx);
    if (hero_camera_option_active_mp_us(a) == 0) {
        vec_add_ab(&m->position, &m->position, &a->carried);
    }
    matrix_from_angles_us(rot, ent + 0x10);
    matrix_multiply_us(m->matrix, mtx, rot);
    matrix_to_angles_us(m->matrix, &m->rotation);
    matrix_from_angles_xyz_us(a->unk_1160, &m->rotation);
    m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
    if (a->no_firing) {
        m->in_view = 0;
        m->mode_flags |= 1;
    } else {
        m->in_view = 1;
        m->mode_flags &= 0xFFFE;
    }
    moby_update_bounds_us(m);
    if (((u8)frame_count_mp_us ^ 1) & 1) {
        f32 s = 0.0009765625f;
        f32 h = m->bsphere.w * s;

        vec_scale_us(&v90, m, s);
        vec_set_length_us(&vA0, &m->matrix[1], h * -1.2f);
        vec_add_ab(&vA0, &vA0, &v90);
        if (coll_line_us(a->own_camera, &vA0, 0, a->body_moby, 0)) {
            a->pull_back = a->unk_1318 - h + vec_distance_us(coll_hit_point_mp_us, &v90);
            if (a->pull_back > 0.0f) {
                a->pull_back = 0.0f;
            } else if (a->pull_back < -1.5f) {
                a->pull_back = -1.5f;
            }
        } else {
            a->pull_back = 0.0f;
        }
    }
    approach_eased_us(&a->unk_1318, (f32 *)a->unk_1314, a->pull_back, 0.004166667f, 0.004166667f, 0.083333336f);
    if (a->look_cam_mode == 2) {
        copy_matrix_rows3_us(&a->unk_380, mtx);
        *(vu0_v4 *)&a->aim_dir = mtx[0];
        *(vu0_v4 *)&a->unk_3C0 = ((struct HeroCameraRecord *)a->own_camera)->unk_10;
    } else {
        vu0_q qu;

        vec_sub_ba(&a->unk_380, &a->look_cam_aim_pos, &a->look_eye);
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(qu));
        *(vu0_q *)&v90 = qu;
        vec_set_length_us(&a->unk_380, &a->unk_380, 1.0f);
        vec3_cross_us(&a->unk_390, &a->unk_380, &v90);
        vec_set_length_us(&a->unk_390, &a->unk_390, 1.0f);
        vec3_cross_us(a->unk_3A0, &a->unk_390, &a->unk_380);
        matrix_to_angles_us(&a->unk_380, &a->unk_3C0);
        *(vu0_v4 *)&a->aim_dir = *(vu0_v4 *)&a->unk_380;
    }
    if ((*(void (**)(void *))&m->update)) {
        ((*(void (**)(void *))&m->update))(m);
    }
    mat4_from_mat3_us(a->unk_1340, m->matrix);
    *(vu0_v4 *)&a->unk_1370 = *(vu0_v4 *)&m->position;
}
/* localdecomp:end func_L39_00643980 */
