#include "common.h"
#include "names/us/frontbin.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/moby.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `quick_select_camera_orbit` in src/frontbin/render/overlay_draw.c, with its
 * regional timing coefficients.
 */
/* localdecomp:start func_U_003DE560 */
extern CameraPose D_U_00222480_003E2258;
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void camera_look_at(f32 *position);

__asm__(".extern D_U_001D9D8C_003E3AB0, 16");
__asm__(".extern D_U_001D9D90_003E3AB0, 16");
extern f32 D_U_001D9D8C_003E3AB0;
extern f32 D_U_001D9D90_003E3AB0;
extern u8 cheat_big_clank_us[8];
__asm__(".extern D_001D5470, 16");
extern QuickSelectCameraOrbitQuickSelectOrbit quick_select_orbit_us;
extern f32 hero_position_us[];
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 quick_select_pause_active(void);

/* Per-frame camera motion of the quick-select pause: when `quick_select_camera_orbit_on` is set,
   the camera eases its distance and orbits the pivot, speeding up to 0.031 radians a frame, while
   looking toward `hero_position` (the hero). */
void quick_select_camera_orbit(void) {
    vu0_v4 axis;
    vu0_v4 p1;
    vu0_v4 p0;
    f32 scale;
    s32 i;
    QuickSelectCameraOrbitQuickSelectOrbit *s;

    if (1.0f < D_U_001D9D8C_003E3AB0 || 1.0f < D_U_001D9D90_003E3AB0)
        scale = 2.0f;
    else
        scale = 1.0f;
    vec_sub_ab(&axis, &D_U_00222480_003E2258, &quick_select_orbit_us.unk_10);
    vec_set_length(&axis, &axis, quick_select_orbit_us.unk_54);
    for (i = 0; i < 10; i++) {
        vec_rotate_axis(&p0, &axis, &quick_select_orbit_us.unk_30, angle_wrap_front((f32)i * 6.2831855f / 10.0f));
        vec_add_ba(&p0, &p0, &quick_select_orbit_us.unk_10);
        vec_rotate_axis(&p1, &axis, &quick_select_orbit_us.unk_30, angle_wrap_front((f32)(i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&p1, &p1, &quick_select_orbit_us.unk_10);
    }
    if (!quick_select_pause_active() || !cheat_big_clank_us[4] || quick_select_orbit_us.unk_50)
        return;
    if (quick_select_orbit_us.unk_48 < (DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME))
        quick_select_orbit_us.unk_48 += scale * (DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME);
    else
        quick_select_orbit_us.unk_48 = DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME;
    s = &quick_select_orbit_us;
    s->unk_4C = s->unk_48 / (DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
    {
        f32 d = s->unk_54 - s->unk_40;
        if (fabs_asm(d) > 0.1f) {
            vec_sub_ba(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->unk_10);
            s->unk_40 = s->unk_40 + s->unk_4C * 0.0350000262f * d;
            vec_set_length(&D_U_00222480_003E2258, &D_U_00222480_003E2258, s->unk_40);
            vec_add_ab(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->unk_10);
        }
    }
    vec_sub_ba(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->unk_10);
    vec_rotate_axis(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->unk_30, scale * s->unk_48 * s->unk_44);
    vec_add_ba(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->unk_10);
    vec3_lerp(s, s, hero_position_us, s->unk_4C * 0.0199999809f);
    camera_look_at((f32 *)s);
}
/* localdecomp:end func_U_003DE560 */
