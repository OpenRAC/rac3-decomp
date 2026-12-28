#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"

/* localdecomp:start func_L39_00595380 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
} MpBoomCollResult;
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
extern f32 D_001D7168_sda_00595380;
extern f32 D_001D716C_sda_00595380;
__asm__(".extern D_001D7168_sda_00595380, 4");
__asm__(".extern D_001D716C_sda_00595380, 4");
extern MpBoomCollResult D_L39_0025F840_00595380;

/*
 * Places the camera behind the pivot: finds where the offset puts it, pulls in at once when level
 * geometry is in the way, eases back out when clear and sweeps a sphere so it does not clip
 * through a wall.
 */
void camera_boom_collide_mp_us(struct CameraBoomCollideCam *o, vu0_v4 *a, vu0_v4 *b) {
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

    v0 = *a;
    v10 = *b;
    v30 = v0;
    vec_sub_ab(&v20, &v0, &v10);
    d = vec3_dot_us(&v20, &v20);
    len = vec_length_us(&o->boom);
    if (fabs_asm(d) > 0.01f ASIA_ONLY(&& fabs_asm(d) < 8.0f)) {
        t = coll_sphere_cast(pv10, &v0, 0x84, D_001D7168_sda_00595380, o->skip_moby);
        if (t < 1.0f) {
            if (D_L39_0025F840_00595380.unk_18 == 0 || t > 0.0f) {
                v0 = D_L39_0025F840_00595380.unk_30;
            }
        }
    }
    if (len == 0.0f) {
        *(vu0_v4 *)&o->pos = *pv0;
        return;
    }
    if (o->flags & 4) {
        o->flags &= ~4;
        approach_eased_us(&o->boom_length, &o->vel_x, 0.0f, 0.0222222228f, 0.0444444455f, 1.3333333731f);
    } else {
        vec_rotate_by_matrix_us(&v50, &o->boom, o);
        vec_set_length_us(&v50, &v50, len + 0.5f);
        vec_add_ab(&v50, &v50, &v30);
        if (coll_line_us(pv0, &v50, 4, o->skip_moby, 0) != 0) {
            *(vu0_q *)&v60 = *(vu0_q *)&D_L39_0025F840_00595380.unk_20;
            if (D_L39_0025F840_00595380.unk_18 != 0 && ball_damage_us(&o->pos, 0, 0.51f, o->skip_moby, 0) != 0) {
                len = vec_distance_us(&v30, &v60) - 0.5f;
            } else if (coll_line_us(pv0, &v50, 2, o->skip_moby, 0) != 0) {
                len = vec_distance_us(&v30, &D_L39_0025F840_00595380.unk_20) - 0.5f;
            }
            if (len < 0.0f) {
                *(vu0_v4 *)&o->pos = *pv0;
                return;
            }
        }
        if (len < o->boom_length) {
            o->boom_length = len;
            o->vel_x = 0.0f;
        } else if (len > o->boom_length) {
            if (o->vel_x < 0.0f) {
                o->vel_x = 0.0f;
            }
            approach_eased_us(&o->boom_length, &o->vel_x, len, 0.00555555569f, 0.00555555569f, 0.3333333433f);
        }
    }
    vec_rotate_by_matrix_us(&o->pos, &o->boom, o);
    vec_set_length_us(&v40, &o->pos, o->boom_length - 1.0f);
    vec_set_length_us(&o->pos, &o->pos, o->boom_length);
    vec_add_ba(&o->pos, &o->pos, &v30);
    vec_add_ba(&v40, &v40, pv0);
    if (coll_sphere_cast(&v40, &o->pos, 0x104, D_001D716C_sda_00595380, o->skip_moby) < 1.0f) {
        *(vu0_q *)&o->pos = *(vu0_q *)&D_L39_0025F840_00595380.unk_30;
    }
    mat3_from_euler_vu0_us(m70, o->unk_D0);
    matrix_multiply_us(o, o, m70);
}
/* localdecomp:end func_L39_00595380 */
