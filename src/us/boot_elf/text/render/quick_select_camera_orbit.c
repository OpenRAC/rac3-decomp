#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"

/* NTSC-U counterpart of func_003E3E68, with its regional timing coefficients. */
/* localdecomp:start func_U_003E3D20 */
extern f32 D_U_00222480_003E37B0[];
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void camera_look_at(f32 *position);

typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
} QuickSelectOrbit;
extern QuickSelectOrbit quick_select_orbit_us;
extern f32 frame_load_ratio_us;
extern f32 frame_timer_load_us;
extern u8 D_001D5471[6]; /* 0x1D5471..0x1D5476; [3] is the byte at 0x1D5474 */
extern f32 hero_position[];
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 quick_select_pause_active(void);

void quick_select_camera_orbit_boot_us(void) {
    vu0_v4 dir;
    vu0_v4 b;
    vu0_v4 a;
    f32 scale;
    s32 i;
    QuickSelectOrbit *p;
    f32 d;

    if (frame_load_ratio_us > 1.0f || frame_timer_load_us > 1.0f) {
        scale = 2.0f;
    } else {
        scale = 1.0f;
    }
    vec_sub_ab(&dir, D_U_00222480_003E37B0, &quick_select_orbit_us.v10);
    vec_set_length(&dir, &dir, quick_select_orbit_us.f54);
    for (i = 0; i < 10; i++) {
        vec_rotate_axis(&a, &dir, &quick_select_orbit_us.v30, angle_wrap_front(i * 6.2831855f / 10.0f));
        vec_add_ba(&a, &a, &quick_select_orbit_us.v10);
        vec_rotate_axis(&b, &dir, &quick_select_orbit_us.v30, angle_wrap_front((i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&b, &b, &quick_select_orbit_us.v10);
    }
    if (quick_select_pause_active() != 0 && D_001D5471[3] != 0 && quick_select_orbit_us.f50 == 0) {
        if (quick_select_orbit_us.f48 < 0.0261799414f) {
            quick_select_orbit_us.f48 = quick_select_orbit_us.f48 + scale * 0.000145444108f;
        } else {
            quick_select_orbit_us.f48 = 0.0261799414f;
        }
        p = &quick_select_orbit_us;
        p->f4C = p->f48 / 0.0261799414f;
        d = p->f54 - p->f40;
        if (fabs_asm(d) > 0.1f) {
            vec_sub_ba(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->v10);
            p->f40 = p->f40 + p->f4C * 0.0350000262f * d;
            vec_set_length(D_U_00222480_003E37B0, D_U_00222480_003E37B0, p->f40);
            vec_add_ab(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->v10);
        }
        vec_sub_ba(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->v10);
        vec_rotate_axis(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->v30, scale * p->f48 * p->f44);
        vec_add_ab(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->v10);
        vec3_lerp(p, p, hero_position, p->f4C * 0.0199999809f);
        camera_look_at((f32 *)p);
    }
}
/* localdecomp:end func_U_003E3D20 */
