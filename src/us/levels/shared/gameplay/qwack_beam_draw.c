#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0037F738 */
typedef struct QwackWeaponRow {
    u8 pad0;
    u8 unk_01;
    u8 pad2[0xF0 - 2];
} QwackWeaponRow;
typedef struct I_00380880 {
    u8 pad0[0x8F];
    u8 unk_8F;
} I_00380880;
extern I_00380880 D_001425C0_00380880;
extern QwackWeaponRow D_L01_002C5640_00380880[];
extern vu0_v4 D_L01_0028F6E0_00380880[];
extern vu0_v4 D_L01_0028F7A0_00380880[];
extern vu0_v4 D_L01_0028F720_00380880[][20];
extern vu0_v4 D_L01_001E2A40_00380880;
extern void qwack_beam_spiral_draw(vu0_v4 *, s32, s32, s32, s32, f32, f32, f32);
extern void qwack_beam_pulses_draw(u8 *);
extern void qwack_muzzle_glow_draw(u8 *);
extern long fx_tex0_us(s32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern void fx_quad_draw_us(void *, s32, s32);
__asm__(".extern D_L01_001DDC98, 4");
__asm__(".extern D_L01_001DDC94, 4");
__asm__(".extern D_L01_001DDC7C, 4");
__asm__(".extern D_L01_001DDC80_0037F738, 4");
__asm__(".extern D_L01_001DDC84, 4");
__asm__(".extern D_L01_001DDC88, 4");
__asm__(".extern D_L01_001DDC8C, 4");
__asm__(".extern D_L01_001DDC9C, 4");
__asm__(".extern D_L01_001DDCA0, 4");
__asm__(".extern D_L01_001DDCA4, 4");
__asm__(".extern D_L01_001DDC20, 4");
__asm__(".extern D_L01_001DDC24, 4");
__asm__(".extern D_L01_001DDBE8, 4");
__asm__(".extern D_L01_001DDC2C, 4");
__asm__(".extern D_L01_001DDBF0, 4");
__asm__(".extern D_L01_001DDBF4, 4");
__asm__(".extern D_L01_001DDC38, 4");
extern f32 qwack_spiral_tex_speed_us;
extern f32 qwack_spiral_tex_scroll_us;
extern s32 qwack_spiral_ribbon_alpha_us;
extern s32 D_L01_001DDC80_0037F738;
extern f32 qwack_spiral_ribbon_half_width_us;
extern f32 qwack_spiral_core_half_width_us;
extern f32 qwack_spiral_core_end_stretch_us;
extern s32 qwack_tube_color_us;
extern s32 qwack_tube_color_upgraded_us;
extern s32 qwack_tube_texture_us;
extern f32 qwack_beam_tex_length_step_us;
extern f32 qwack_beam_tex_side_step_us;
extern f32 D_L01_001DDC28_00380880;
extern f32 qwack_beam_tex_length_speed_us;
extern f32 D_L01_001DDC30_00380880;
extern f32 D_L01_001DDC34_00380880;
extern f32 qwack_beam_tex_around_speed_us;
__asm__(".extern D_L01_001DDC28_00380880, 4");
__asm__(".extern D_L01_001DDC30_00380880, 4");
__asm__(".extern D_L01_001DDC34_00380880, 4");

/*
 * Copies one quadword vector. NTSC-U Qwack-O-Ray beam draw. Texture scroll uses the native
 * per-frame steps.
 */
static __inline__ void qcopy_00380880(vu0_v4 *d, vu0_v4 *s) { *d = *s; }

/* Draw callback for the Qwack-O-Ray beam: draws the two spiral ribbons, the pulses and the muzzle
   glow, then the textured tube of 20 sides round the beam, skipping faces turned away from the
   camera and scrolling the texture in two layers. */
void qwack_beam_draw_us(u8 *m) {
    QwackTubeQuad s;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 n;
    vu0_v4 e;
    u32 col;
    s32 c1;
    s32 c2;
    s32 i, j, k;
    f32 y, u0, u1;

    qwack_spiral_tex_scroll_us -= qwack_spiral_tex_speed_us;
    if (qwack_spiral_tex_scroll_us <= -8.0f) qwack_spiral_tex_scroll_us += 8.0f;
    c1 = 0xFF3F10;
    c2 = 0x7F1010;
    if ((D_L01_002C5640_00380880 + D_001425C0_00380880.unk_8F)->unk_01 >= 4) {
        c1 = 0x103FFF;
        c2 = 0x4080FF;
    }
    qwack_beam_spiral_draw(D_L01_0028F6E0_00380880, qwack_spiral_ribbon_alpha_us, D_L01_001DDC80_0037F738, 0xC, c1, qwack_spiral_ribbon_half_width_us, qwack_spiral_core_half_width_us, qwack_spiral_core_end_stretch_us);
    qwack_beam_spiral_draw(D_L01_0028F7A0_00380880, qwack_spiral_ribbon_alpha_us, D_L01_001DDC80_0037F738, 0xC, c2, qwack_spiral_ribbon_half_width_us, qwack_spiral_core_half_width_us, qwack_spiral_core_end_stretch_us);
    qwack_beam_pulses_draw(m);
    qwack_muzzle_glow_draw(m);
    col = (D_L01_002C5640_00380880 + D_001425C0_00380880.unk_8F)->unk_01 >= 4 ? qwack_tube_color_upgraded_us : qwack_tube_color_us;
    s.tex = fx_tex0_us(qwack_tube_texture_us);
    s.c = 0xFF9000000260;
    s.d = 0x8000000048;
    s.a = 0;
    s.col[3] = col;
    s.col[2] = col;
    s.col[1] = col;
    s.col[0] = col;

    y = D_L01_001DDC28_00380880;
    D_L01_001DDC28_00380880 = y - qwack_beam_tex_length_speed_us;
    if (D_L01_001DDC28_00380880 <= -8.0f) D_L01_001DDC28_00380880 += 8.0f;
    D_L01_001DDC30_00380880 -= qwack_beam_tex_around_speed_us;
    if (D_L01_001DDC30_00380880 <= -7.0f) D_L01_001DDC30_00380880 += 7.0f;
    D_L01_001DDC34_00380880 += qwack_beam_tex_around_speed_us;
    if (D_L01_001DDC34_00380880 >= 5.0f) D_L01_001DDC34_00380880 -= 5.0f;

    for (i = 2; i < 12; i++) {
        u0 = D_L01_001DDC30_00380880;
        u1 = D_L01_001DDC34_00380880;
        for (j = 0; j < 20; j++) {
            k = (j + 1) % 20;
            qcopy_00380880(&s.pos[0], D_L01_0028F720_00380880[i + 1] + j);
            qcopy_00380880(&s.pos[1], D_L01_0028F720_00380880[i + 1] + k);
            qcopy_00380880(&s.pos[2], D_L01_0028F720_00380880[i] + j);
            qcopy_00380880(&s.pos[3], D_L01_0028F720_00380880[i] + k);
            vec_sub_ba(&d0, &s.pos[0], &s.pos[1]);
            vec_sub_ab(&d1, &s.pos[2], &s.pos[1]);
            vec3_cross_us(&n, &d1, &d0);
            vec_sub_ab(&e, &s.pos[1], &D_L01_001E2A40_00380880);
            if (vec3_dot_us(&n, &e) >= 0.0f) {
                u0 += qwack_beam_tex_side_step_us;
                u1 += qwack_beam_tex_side_step_us;
            } else {
                f32 x;
                if (i == 11) {
                    s.col[0] = s.col[1] = qwack_tube_color_us & 0xFFFFFF;
                }
                s.uv[0][0] = y;
                s.uv[0][1] = u0;
                s.uv[1][0] = y;
                s.uv[1][1] = u0 + qwack_beam_tex_side_step_us;
                s.uv[2][0] = y - qwack_beam_tex_length_step_us;
                s.uv[2][1] = u0;
                s.uv[3][0] = y - qwack_beam_tex_length_step_us;
                s.uv[3][1] = u0 + qwack_beam_tex_side_step_us;
                u0 += qwack_beam_tex_side_step_us;
                fx_quad_draw_us(&s, 0, 0);
                s.uv[0][0] = y;
                s.uv[0][1] = u1;
                s.uv[1][0] = y;
                s.uv[1][1] = u1 + qwack_beam_tex_side_step_us;
                s.uv[2][0] = y - qwack_beam_tex_length_step_us;
                s.uv[2][1] = u1;
                s.uv[3][0] = y - qwack_beam_tex_length_step_us;
                s.uv[3][1] = u1 + qwack_beam_tex_side_step_us;
                u1 += qwack_beam_tex_side_step_us;
                fx_quad_draw_us(&s, 0, 0);
            }
        }
        y += qwack_beam_tex_length_step_us;
    }
}
/* localdecomp:end func_L01_0037F738 */
