#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_camera_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
extern void fps_cam_place_us(void *, void *, void *);
extern f32 fps_cam_probe_radius_us;

/* localdecomp:start func_L01_00411538 */
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern f32 fps_cam_end_sphere_radius_us;
__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6534, 4");
extern struct CollResult coll_result_us;

/* Places the first-person camera for the given eye and pivot: pulls the eye in where the sweep
   from the pivot hits something and, if the camera has an offset, puts it that far back,
   shortening the distance smoothly around obstacles. */
void fps_cam_place_us(void *o_, void *a, void *b) {
    struct FpsCamPlaceRecord *o = o_;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 m70[3];
    f32 d;
    f32 len;
    f32 t;
    vu0_v4 *pv0 = &v0;
    vu0_v4 *pv10 = &v10;

    v0 = *(vu0_v4 *)a;
    v10 = *(vu0_v4 *)b;
    v30 = v0;
    vec_sub_ab(&v20, &v0, &v10);
    d = vec3_dot_us(&v20, &v20);
    len = vec_length_us(&o->unk_C0[0]);
    if (fabs_asm(d) > 0.01f ASIA_ONLY(&& fabs_asm(d) < 8.0f)) {
        t = coll_sphere_cast(pv10, &v0, 0x84, fps_cam_probe_radius_us, o->skip_moby);
        if (t < 1.0f) {
            if (coll_result_us.moby == 0 || t > 0.0f) {
                v0 = coll_result_us.corrected;
            }
        }
    }
    if (len == 0.0f) {
        o->pos = *pv0;
        return;
    }
    if (o->flags & 4) {
        o->flags &= ~4;
        approach_eased_us((&o->len), &o->vel_x, 0.0f, 0.0222222228f, 0.0444444455f, 1.33333337f);
    } else {
        vec_rotate_by_matrix_us(&v50, &o->unk_C0[0], o);
        vec_set_length_us(&v50, &v50, len + 0.5f);
        vec_add_ab(&v50, &v50, &v30);
        if (coll_line_us(pv0, &v50, 4, o->skip_moby, 0) != 0) {
            *(vu0_q *)&v60 = *(vu0_q *)&coll_result_us.pos;
            if (coll_result_us.moby != 0 && coll_result_us.moby->oclass != 0xD54 && ball_damage_us(&o->pos, 0, 0.51f, o->skip_moby, 0) != 0) {
                len = vec_distance_us(&v30, &v60) - 0.5f;
            } else if (coll_line_us(pv0, &v50, 2, o->skip_moby, 0) != 0) {
                len = vec_distance_us(&v30, &coll_result_us.pos) - 0.5f;
            }
            if (len < 0.0f) {
                o->pos = *pv0;
                return;
            }
        }
        if (len < o->len) {
            o->len = len;
            o->vel_x = 0.0f;
        } else if (len > o->len) {
            if (o->vel_x < 0.0f) {
                o->vel_x = 0.0f;
            }
            approach_eased_us((&o->len), &o->vel_x, len, 0.00555555569f, 0.00555555569f, 0.333333343f);
        }
    }
    vec_rotate_by_matrix_us(&o->pos, &o->unk_C0[0], o);
    vec_set_length_us(&v40, &o->pos, o->len - 1.0f);
    vec_set_length_us(&o->pos, &o->pos, o->len);
    vec_add_ba(&o->pos, &o->pos, &v30);
    vec_add_ba(&v40, &v40, pv0);
    if (coll_sphere_cast(&v40, &o->pos, 0x104, fps_cam_end_sphere_radius_us, o->skip_moby) < 1.0f) {
        *(vu0_q *)&o->pos = *(vu0_q *)&coll_result_us.corrected;
    }
    mat3_from_euler_vu0_us(m70, &o->unk_C0[16]);
    matrix_multiply_us(o, o, m70);
}
/* localdecomp:end func_L01_00411538 */
