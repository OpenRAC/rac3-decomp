#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `quick_select_camera_orbit` in src/boot_elf/text/render/overlay_draw.c, with
 * its regional timing coefficients.
 */
/* localdecomp:start func_U_003E3D20 */
extern f32 D_U_00222480_003E37B0[];
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void camera_look_at(f32 *position);

extern QuickSelectCameraOrbitQuickSelectOrbit quick_select_orbit_us;
extern f32 frame_load_ratio_us;
extern f32 frame_timer_load_us;
extern u8 D_001D5471[6]; /* 0x1D5471..0x1D5476; [3] is the byte at 0x1D5474 */
extern f32 hero_position[];
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 quick_select_pause_active(void);

/* Per-frame camera motion of the quick-select pause: when `quick_select_camera_orbit_on` is set,
   the camera eases its distance and orbits the pivot, speeding up to 0.031 radians a frame, while
   looking toward `hero_position` (the hero). */
void quick_select_camera_orbit_boot_us(void) {
    vu0_v4 dir;
    vu0_v4 b;
    vu0_v4 a;
    f32 scale;
    s32 i;
    QuickSelectCameraOrbitQuickSelectOrbit *p;
    f32 d;

    if (frame_load_ratio_us > 1.0f || frame_timer_load_us > 1.0f) {
        scale = 2.0f;
    } else {
        scale = 1.0f;
    }
    vec_sub_ab(&dir, D_U_00222480_003E37B0, &quick_select_orbit_us.unk_10);
    vec_set_length(&dir, &dir, quick_select_orbit_us.unk_54);
    for (i = 0; i < 10; i++) {
        vec_rotate_axis(&a, &dir, &quick_select_orbit_us.unk_30, angle_wrap_front(i * 6.2831855f / 10.0f));
        vec_add_ba(&a, &a, &quick_select_orbit_us.unk_10);
        vec_rotate_axis(&b, &dir, &quick_select_orbit_us.unk_30, angle_wrap_front((i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&b, &b, &quick_select_orbit_us.unk_10);
    }
    if (quick_select_pause_active() != 0 && D_001D5471[3] != 0 && quick_select_orbit_us.unk_50 == 0) {
        if (quick_select_orbit_us.unk_48 < (DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME)) {
            quick_select_orbit_us.unk_48 = quick_select_orbit_us.unk_48 + scale * (DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME);
        } else {
            quick_select_orbit_us.unk_48 = DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME;
        }
        p = &quick_select_orbit_us;
        p->unk_4C = p->unk_48 / (DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
        d = p->unk_54 - p->unk_40;
        if (fabs_asm(d) > 0.1f) {
            vec_sub_ba(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->unk_10);
            p->unk_40 = p->unk_40 + p->unk_4C * 0.0350000262f * d;
            vec_set_length(D_U_00222480_003E37B0, D_U_00222480_003E37B0, p->unk_40);
            vec_add_ab(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->unk_10);
        }
        vec_sub_ba(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->unk_10);
        vec_rotate_axis(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->unk_30, scale * p->unk_48 * p->unk_44);
        vec_add_ab(D_U_00222480_003E37B0, D_U_00222480_003E37B0, &p->unk_10);
        vec3_lerp(p, p, hero_position, p->unk_4C * 0.0199999809f);
        camera_look_at((f32 *)p);
    }
}
/* localdecomp:end func_U_003E3D20 */
