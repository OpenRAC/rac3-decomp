#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `morph_beam_draw` in src/levels/shared/network/mp_is_valid_target.c. Constants
 * changed from PAL to NTSC-U: 0.36 -> 0.3; 0.048 -> 0.04; 0.012 -> 0.01.
 */
#include "vu0.h"
extern f32 vec3_dot_us(void *, void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/network_types.h"
extern void vec3_cross_us(void *, void *, void *);
extern void morph_beam_draw_us(struct Moby *);

/* localdecomp:start func_L39_00526B18 */
#include "vu0.h"


extern vu0_v4 morph_beam_strand_a_mp_us[];
extern vu0_v4 morph_beam_strand_b_mp_us[];
extern vu0_v4 morph_beam_rings_draw_mp_us[][12][20];
extern void func_L39_00526FB8_00526B18(void *, void *, s32, s32, f32, f32, f32, f32, s32, s32);
extern void morph_beam_nozzle_draw(struct Moby *);
extern long texture_tex0_get_us(s32);
extern void fx_quad_draw_us(void *, s32, s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} MorphBeamDrawData;


/* Copies one vector from src to dst. */
static __inline__ void qcopy_00526FC0(vu0_v4 *d, vu0_v4 *s) { *d = *s; }

/* Draw callback for a live moby of class 0x10A7: draws its two side strands as ribbons, the
   nozzle glow, and the tube of textured quads between the beam's rings, skipping faces turned
   away from the camera and scrolling the texture. */
void morph_beam_draw_us(struct Moby *m) {
    MorphBeamQuad s;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 n;
    vu0_v4 e;
    struct MorphBeamVars *v;
    u8 *p;
    s32 idx;
    u32 col;
    s32 i, j, k;
    f32 y, u0, u1;

    if (m == 0) return;
    if (m->oclass != 0x10A7) return;
    if (m->state == 0xFE) return;
    if (m->state == 0xFD) return;
    v = m->pvar;
    if (v == 0) return;
    idx = 0;
    p = v->player;
    if (p != 0) idx = ((MorphBeamDrawData *)p)->unk_2544;

    v->half_width -= 0.300000012f;
    if (v->half_width <= -8.0f) v->half_width += 8.0f;
    func_L39_00526FB8_00526B18(&morph_beam_strand_a_mp_us[idx * 12], p + 0x23A0, 0x80, 0x40, 0.05f, 0.4f, 0.9f, v->half_width, 0xC, 0x103FFF);
    col = 0x400000FF;
    func_L39_00526FB8_00526B18(&morph_beam_strand_b_mp_us[idx * 12], p + 0x23A0, 0x80, 0x40, 0.05f, 0.4f, 0.9f, v->half_width, 0xC, 0x10107F);
    morph_beam_nozzle_draw(m);
    s.tex = texture_tex0_get_us(0xD);
    s.c = 0xFF9000000260;
    s.d = 0x8000000048;
    s.a = 0;
    s.col[3] = col;
    s.col[2] = col;
    s.col[1] = col;
    s.col[0] = col;

    y = v->unk_3C;
    v->unk_3C = y - 0.0399999991f;
    if (v->unk_3C <= -8.0f) v->unk_3C += 8.0f;
    v->unk_20 -= 0.00999999978f;
    if (v->unk_20 <= -7.0f) v->unk_20 += 7.0f;
    v->unk_24 += 0.00999999978f;
    if (v->unk_24 >= 5.0f) v->unk_24 -= 5.0f;

    for (i = 2; i < 12; i++) {
        u0 = v->unk_20;
        u1 = v->unk_24;
        for (j = 0; j < 20; j++) {
            k = (j + 1) % 20;
            qcopy_00526FC0(&s.pos[0], morph_beam_rings_draw_mp_us[idx][i + 1] + j);
            qcopy_00526FC0(&s.pos[1], morph_beam_rings_draw_mp_us[idx][i + 1] + k);
            qcopy_00526FC0(&s.pos[2], morph_beam_rings_draw_mp_us[idx][i] + j);
            qcopy_00526FC0(&s.pos[3], morph_beam_rings_draw_mp_us[idx][i] + k);
            vec_sub_ba(&d0, &s.pos[0], &s.pos[1]);
            vec_sub_ab(&d1, &s.pos[2], &s.pos[1]);
            vec3_cross_us(&n, &d1, &d0);
            vec_sub_ab(&e, &s.pos[1], p + 0x23A0);
            if (vec3_dot_us(&n, &e) >= 0.0f) {
                u0 += 0.05f;
                u1 += 0.05f;
            } else {
                f32 x;
                if (i == 11) {
                    s.col[1] = 0xFF;
                    s.col[0] = 0xFF;
                }
                x = y - 0.066667f;
                s.uv[0][0] = y;
                s.uv[0][1] = u0;
                s.uv[1][0] = y;
                s.uv[1][1] = u0 + 0.05f;
                s.uv[2][0] = x;
                s.uv[2][1] = u0;
                s.uv[3][0] = x;
                s.uv[3][1] = u0 + 0.05f;
                u0 += 0.05f;
                fx_quad_draw_us(&s, 0, 0);
                s.uv[0][0] = y;
                s.uv[0][1] = u1;
                s.uv[1][0] = y;
                s.uv[1][1] = u1 + 0.05f;
                s.uv[2][0] = x;
                s.uv[2][1] = u1;
                s.uv[3][0] = x;
                s.uv[3][1] = u1 + 0.05f;
                u1 += 0.05f;
                fx_quad_draw_us(&s, 0, 0);
            }
        }
        y += 0.066667f;
    }
}
/* localdecomp:end func_L39_00526B18 */
