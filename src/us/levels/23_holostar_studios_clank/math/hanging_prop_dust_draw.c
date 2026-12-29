#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

#include "version.h"
#include "vu0.h"
#include "vu0.h"
extern s32 frame_counter_holostar;
#include "vu0.h"
#include "structs/globals_system.h"
#include "structs/math_types.h"
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L23_003A8490 */
#include "vu0.h"
extern struct CameraState camera_state_holostar_us;
extern long fx_tex0_us(s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void fx_quad_draw_us(DustRingQuad *, vu0_v4 *, s32);

/* Draws a ring of quads around the moby using fx_tex0 and fx_quad_draw: for each of about 8/3 of
 * its radius steps it computes an angle toward a global position, rotates an axis with
 * vec_rotate_axis and draws one quad. */
void hanging_prop_dust_draw_us(struct Moby *self)
{
    struct HangingPropDustVars *v = self->pvar;
    DustRingQuad s;
    s32 i;
    s32 n;
    s32 c;
    f32 ang;
    f32 b;
    f32 t;

    s.tex0 = fx_tex0_us(0x6A);
    s.unk_80 = 0xFF9000000260L;
    s.unk_70 = 4;
    s.unk_88 = 0x8000000044L;
    s.unk_50 = 0;
    s.unk_54 = 0;
    s.unk_58 = 0;
    s.unk_5C = 1.0f;
    s.unk_60 = 1.0f;
    s.unk_64 = 0;
    s.unk_68 = 1.0f;
    s.unk_6C = 1.0f;
    c = (v->unk_2C << 24) | 0x303030;
    qzero(s.m[0]);
    qzero(s.m[1]);
    qzero(s.m[2]);
    qzero(s.m[3]);
    *(vu0_q *)&s.axis = 0;
    s.unk_4C = c;
    s.unk_48 = c;
    s.unk_44 = c;
    s.unk_40 = c;
    s.m[0][0] = 3.0f;
    s.m[0][3] = 1.0f;
    s.m[1][1] = 3.0f;
    s.m[1][3] = 1.0f;
    s.m[2][1] = -3.0f;
    s.m[2][3] = 1.0f;
    s.m[3][0] = -3.0f;
    s.m[3][3] = 1.0f;
    s.axis.z = 1.0f;
    s.axis.w = 1.0f;
    n = v->unk_24 * 8.0f / 3.0f;
    for (i = 0; i < n; ) {
        ang = fast_atan2_us(camera_state_holostar_us.unk_140 - self->position.x,
                            camera_state_holostar_us.unk_144 - self->position.y);
        b = angle_wrap_us((f32)i * 2 * 3.1415927f / (f32)n);
        t = BY_VERSION((f32)((frame_counter_holostar + i * 16) % 120) / 120.0f * DEG_TO_RAD(360.0f),
                       (f32)((frame_counter_holostar + i * 16) % 120) / 120.0f * DEG_TO_RAD(360.0f),
                       (f32)((frame_counter_holostar + i * 16) % 120) * DEG_TO_RAD(3.0f)) - 1.5707964f;
        if (angle_wrap_us(ang - b) > 0.0f) {
            t = -t;
        }
        i++;
        s.r[2].x = fast_cos_us(ang);
        s.r[2].y = fast_sin_us(ang);
        s.r[2].z = 0.0f;
        vec_rotate_axis_us(&s.r[0], &s.axis, &s.r[2], t);
        vec3_cross_us(&s.r[1], &s.r[0], &s.r[2]);
        s.r[3].x = fast_cos_us(b) * (v->unk_24 * 0.6f);
        s.r[3].y = fast_sin_us(b) * (v->unk_24 * 0.6f);
        s.r[3].z = 0.0f;
        vec_add_ab(&s.r[3], &s.r[3], &v->unk_30);
        s.r[3].z = v->unk_08 + 0.6f;
        fx_quad_draw_us(&s, &s.r[0], 1);
    }
}
/* localdecomp:end func_L23_003A8490 */
