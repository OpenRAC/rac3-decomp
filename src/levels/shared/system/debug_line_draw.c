#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00491768 */
#include "vu0.h"
typedef struct {
    vu0_v4 unk_00, v1, v2, v3;
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} DebugLineQuad;
extern long texture_tex0_get(s32);
extern void fx_quad_draw(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Draws a thick line between two points as three textured quads (start cap, body, end cap). */
void debug_line_draw(vu0_v4 *from, vu0_v4 *to, s32 colour, f32 half_width) {
    DebugLineQuad quads[3];
    vu0_v4 dir, side, up;
    s32 i;

    for (i = 0; i < 3; i++) {
        DebugLineQuad *quad = &quads[i];
        quad->tex0 = texture_tex0_get(6);
        quad->unk_80 = 0xFF9000000260LL;
        quad->unk_70 = 5;
        quad->unk_88 = 0x8000000044LL;
        quad->unk_50 = 0.0f;
        quad->unk_54 = 0.0f;
        quad->unk_58 = 0.0f;
        quad->unk_5C = 1.0f;
        quad->unk_60 = 1.0f;
        quad->unk_64 = 0.0f;
        quad->unk_68 = 1.0f;
        quad->unk_6C = 1.0f;
        quad->unk_4C = colour;
        quad->unk_48 = colour;
        quad->unk_44 = colour;
        quad->unk_40 = colour;
    }
    quads[0].unk_50 = 0.5f;
    quads[0].unk_58 = 0.5f;
    quads[1].unk_50 = 0.5f;
    quads[1].unk_58 = 0.5f;
    quads[1].unk_60 = 0.5f;
    quads[1].unk_68 = 0.5f;
    quads[2].unk_50 = 0.5f;
    quads[2].unk_58 = 0.5f;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    vec_sub_ba(&dir, from, to);
    vec_set_length(&dir, &dir, half_width);
    vec3_cross(&side, &dir, &up);
    vec_set_length(&side, &side, half_width);
    vec_add_ba(&quads[0].unk_00, from, &side);
    vec_sub_ba(&quads[0].v1, from, &side);
    vec_add_ba(&quads[0].v2, &quads[0].unk_00, &dir);
    vec_add_ba(&quads[0].v3, &quads[0].v1, &dir);
    vec_add_ba(&quads[1].unk_00, from, &side);
    vec_sub_ba(&quads[1].v1, from, &side);
    vec_add_ba(&quads[1].v2, to, &side);
    vec_sub_ba(&quads[1].v3, to, &side);
    vec_add_ba(&quads[2].unk_00, to, &side);
    vec_sub_ba(&quads[2].v1, to, &side);
    vec_sub_ba(&quads[2].v2, &quads[2].unk_00, &dir);
    vec_sub_ab(&quads[2].v3, &quads[2].v1, &dir);
    fx_quad_draw(&quads[0], 0, 0);
    fx_quad_draw(&quads[1], 0, 0);
    fx_quad_draw(&quads[2], 0, 0);
}
/* localdecomp:end func_L40_00491768 */

/* localdecomp:start func_L40_00491A38 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_q q;
} DebugMarkerQword;
static __inline__ void gp_sub_ab_s_00491A38(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qb) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qb));
}
typedef struct {
    vu0_v4 unk_00, v1, v2, v3;
    s32 unk_40, unk_44, unk_48, unk_4C;
    s32 unk_50, unk_54, unk_58;
    f32 unk_5C, unk_60;
    s32 unk_64;
    f32 unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
    vu0_v4 l1, l2, l3, l4, pp;
} DebugMarkerQuad;

/* Draws a small square marker (one textured quad) at a point. */
void debug_marker_draw(vu0_v4 *pos, s32 colour, f32 half_size) {
    DebugMarkerQuad quad;
    quad.tex0 = texture_tex0_get(6);
    quad.unk_4C = colour;
    quad.unk_48 = colour;
    quad.unk_44 = colour;
    quad.unk_50 = 0;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_64 = 0;
    quad.unk_68 = 1.0f;
    *(vu0_q *)&quad.l4 = 0;
    *(vu0_q *)&quad.l1 = 0;
    *(vu0_q *)&quad.l2 = 0;
    quad.unk_80 = 0xFF9000000260LL;
    quad.unk_70 = 5;
    quad.unk_88 = 0x8000000044LL;
    quad.unk_40 = colour;
    quad.unk_6C = 1.0f;
    quad.l1.x = half_size;
    quad.l2.y = half_size;
    quad.l4.y = half_size + half_size;
    quad.l3 = quad.l4;
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(DebugMarkerQword *)pos));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*pos));
        __asm__("sqc2 %1, %0" : "=m"(quad.pp) : "j"(qc), "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(quad.l1));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(quad.unk_00) : "j"(qr));
    }
    vec_add_ba(&quad.unk_00, &quad.unk_00, &quad.l2);
    vec_sub_ab(&quad.v1, &quad.unk_00, &quad.l3);
    gp_sub_ab_s_00491A38(&quad.v2, &quad.pp, &quad.l1);
    vec_add_ba(&quad.v2, &quad.v2, &quad.l2);
    vec_sub_ab(&quad.v3, &quad.v2, &quad.l3);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L40_00491A38 */
