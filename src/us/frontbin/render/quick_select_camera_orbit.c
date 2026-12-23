#include "common.h"
#include "names/us/frontbin.h"
#include "vu0.h"

/* NTSC-U counterpart of func_003E3AB0, with its regional timing coefficients. */
/* localdecomp:start func_U_003DE560 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E2258;
typedef struct { V4_003E2258 position; V4_003E2258 angles; f32 matrix[16]; } CameraPose;
extern CameraPose D_U_00222480_003E2258;
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void camera_look_at(f32 *position);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E3AB0;
typedef struct {
    V4_003E3AB0 v0;
    V4_003E3AB0 v10;
    V4_003E3AB0 v20;
    V4_003E3AB0 v30;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
} QuickSelectOrbit;
__asm__(".extern D_U_001D9D8C_003E3AB0, 16");
__asm__(".extern D_U_001D9D90_003E3AB0, 16");
extern f32 D_U_001D9D8C_003E3AB0;
extern f32 D_U_001D9D90_003E3AB0;
extern u8 cheat_big_clank_us[8];
__asm__(".extern D_001D5470, 16");
extern QuickSelectOrbit quick_select_orbit_us;
extern f32 hero_position_us[];
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 quick_select_pause_active(void);

void quick_select_camera_orbit(void) {
    V4_003E3AB0 axis;
    V4_003E3AB0 p1;
    V4_003E3AB0 p0;
    f32 scale;
    s32 i;
    QuickSelectOrbit *s;

    if (1.0f < D_U_001D9D8C_003E3AB0 || 1.0f < D_U_001D9D90_003E3AB0)
        scale = 2.0f;
    else
        scale = 1.0f;
    vec_sub_ab(&axis, &D_U_00222480_003E2258, &quick_select_orbit_us.v10);
    vec_set_length(&axis, &axis, quick_select_orbit_us.f54);
    for (i = 0; i < 10; i++) {
        vec_rotate_axis(&p0, &axis, &quick_select_orbit_us.v30, angle_wrap_front((f32)i * 6.2831855f / 10.0f));
        vec_add_ba(&p0, &p0, &quick_select_orbit_us.v10);
        vec_rotate_axis(&p1, &axis, &quick_select_orbit_us.v30, angle_wrap_front((f32)(i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&p1, &p1, &quick_select_orbit_us.v10);
    }
    if (!quick_select_pause_active() || !cheat_big_clank_us[4] || quick_select_orbit_us.f50)
        return;
    if (quick_select_orbit_us.f48 < 0.0261799414f)
        quick_select_orbit_us.f48 += scale * 0.000145444108f;
    else
        quick_select_orbit_us.f48 = 0.0261799414f;
    s = &quick_select_orbit_us;
    s->f4C = s->f48 / 0.0261799414f;
    {
        f32 d = s->f54 - s->f40;
        if (fabs_asm(d) > 0.1f) {
            vec_sub_ba(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->v10);
            s->f40 = s->f40 + s->f4C * 0.0350000262f * d;
            vec_set_length(&D_U_00222480_003E2258, &D_U_00222480_003E2258, s->f40);
            vec_add_ab(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->v10);
        }
    }
    vec_sub_ba(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->v10);
    vec_rotate_axis(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->v30, scale * s->f48 * s->f44);
    vec_add_ba(&D_U_00222480_003E2258, &D_U_00222480_003E2258, &s->v10);
    vec3_lerp(s, s, hero_position_us, s->f4C * 0.0199999809f);
    camera_look_at((f32 *)s);
}
/* localdecomp:end func_U_003DE560 */
