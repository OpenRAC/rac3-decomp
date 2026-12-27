#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L39_005FBBC0 */
#include "vu0.h"

extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern s32 frame_count_mp_us;
__asm__(".extern D_L39_002412AC, 16");
extern s32 D_001D9928_sda_005FBBC0[2];
__asm__(".extern D_001D9928_sda_005FBBC0, 8");
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern void matrix_from_angles_us(void *, void *);
extern void mat4_multiply_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void fx_quad_draw_us(void *, void *, s32);
extern long texture_tex0_get_us(s32);

/* Draws two textured quads at pos, laid on the surface with the given normal and spinning in
   opposite directions with a period of 180 frames. scale is the half size, colors (two words)
   overrides the default colors and alt_texture picks the second texture pair. */
void spinning_decals_draw_mp_us(u8 *a0, u8 *a1, void *a2, s32 a3, f32 scale) {
    SpinningDecalPacket s;
    vu0_q m1[4];
    vu0_q m2[4];
    f32 e1[4];
    f32 e2[4];
    s32 i;
    s32 j;
    u8 b;
    f32 len;
    f32 r;

    if (D_L39_002412A8 == 2) {
        return;
    }
    for (i = 0; i < 2; i++) {
        len = sqrt_asm(((vu0_v4 *) a1)->x * ((vu0_v4 *) a1)->x + ((vu0_v4 *) a1)->z * ((vu0_v4 *) a1)->z);
        e1[0] = angle_add_us(-fast_atan2_us(len, ((vu0_v4 *) a1)->y), 1.5707964f);
        e1[1] = fast_atan2_us(((vu0_v4 *) a1)->z, ((vu0_v4 *) a1)->x);
        e1[2] = 0.0f;
        e1[3] = 0.0f;
        r = (f32)(frame_count_mp_us % 180) * 6.2831855f / 180.0f;
        e2[0] = 0.0f;
        r = angle_wrap_us(r);
        b = i & 1;
        if (b) {
            r = -r;
        }
        e2[1] = r;
        e2[2] = 0.0f;
        e2[3] = 0.0f;
        matrix_from_angles_us(m2, e2);
        matrix_from_angles_us(m1, e1);
        mat4_multiply_us(m1, m1, m2);
        m1[3] = *(vu0_q *)a0;
        if (a2 == 0) {
            for (j = 0; j < 4; j++) {
                s.col[j] = D_001D9928_sda_005FBBC0[i];
            }
        } else {
            for (j = 0; j < 4; j++) {
                s.col[j] = ((s32 *)a2)[i];
            }
        }
        if (a3) {
            s.tex0 = texture_tex0_get_us((i & 1) ? 0x57 : 0x58);
        } else {
            s.tex0 = texture_tex0_get_us((i & 1) ? 0x12 : 0x11);
        }
        s.unk_80 = 0xFF9000000260L;
        s.unk_88 = 0x8000000044L;
        s.unk_70 = 0;
        s.v[0][0] = -1.0f; s.v[0][1] = 0.0f; s.v[0][2] = 1.0f; s.v[0][3] = 1.0f;
        s.v[1][0] = 1.0f; s.v[1][1] = 0.0f; s.v[1][2] = 1.0f; s.v[1][3] = 1.0f;
        s.v[2][0] = -1.0f; s.v[2][1] = 0.0f; s.v[2][2] = -1.0f; s.v[2][3] = 1.0f;
        s.v[3][0] = 1.0f; s.v[3][1] = 0.0f; s.v[3][2] = -1.0f; s.v[3][3] = 1.0f;
        vec_scale_us(s.v[0], s.v[0], scale);
        vec_scale_us(s.v[1], s.v[1], scale);
        vec_scale_us(s.v[2], s.v[2], scale);
        vec_scale_us(s.v[3], s.v[3], scale);
        s.q[0] = 0.0f; s.q[1] = 1.0f; s.q[2] = 1.0f; s.q[3] = 1.0f;
        s.q[4] = 0.0f; s.q[5] = 0.0f; s.q[6] = 1.0f; s.q[7] = 0.0f;
        fx_quad_draw_us(&s, m1, 1);
    }
}
/* localdecomp:end func_L39_005FBBC0 */
