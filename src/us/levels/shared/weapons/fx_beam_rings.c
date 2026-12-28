#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"

extern u8 D_L01_001E2A40_00409448[];
extern void beam_piece_draw_lod(BeamPieceParams *, BeamPieceSegment *);

/* localdecomp:start func_L01_00409448 */
extern W16Params D_L01_002C54F0_00409448;
extern s32 D_L01_001DFBC0_00409448;
extern s32 D_L01_001DFBC0_A00409448;
__asm__(".extern D_L01_001DFBC0_A00409448, 4");
extern s32 D_L01_001D6430_00409448;
__asm__(".extern D_L01_001D6430_00409448, 4");
extern s32 D_L01_001D6450_00409448;
__asm__(".extern D_L01_001D6450_00409448, 4");
extern s32 D_L01_001D6410_00409448;
__asm__(".extern D_L01_001D6410_00409448, 4");
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_fmod(f32, f32);
extern void random_point_near_us(s32, unsigned long);
extern unsigned long fx_tex0_us(s32);
extern void fx_strip_vu1_setup_us(void);
extern void vec_scale_us(void *, void *, f32);

/* Draws a beam in pieces of bounded length, its width growing while it fades in and shrinking
   while it fades out (state 2, which ends the line), with four texture layers scrolling by the
   frame counter. */
void fx_beam_rings_us(W16Line *line, W16Params *p) {
    vu0_v4 dir, cam, cross, from, to;
    W16Draw draw;
#ifdef VERSION_KR
    f32 seg;
#endif
    W16Vals vals;
#ifdef VERSION_KR
    f32 layer_offset;
    f32 t, wide, total, current, firstWide, next, r;
    f32 period;
#else
    f32 t, wide, total, current, firstWide, seg, end, next, r;
#endif
    s32 elapsed;
    if (!line->state) return;
    if (!p) p = &D_L01_002C54F0_00409448;
    if (line->state == 2) {
        elapsed = D_L01_001DFBC0_00409448 - line->time;
        if (elapsed >= p->fadeout) { line->state = 0; line->time = 0; return; }
        wide = 1.0f - (f32)elapsed / (f32)p->fadeout;
    } else if (line->time > 0) {
        elapsed = D_L01_001DFBC0_A00409448 - line->time;
        if (elapsed >= p->fadein) { line->time = 0; wide = 1.0f; }
        else wide = (f32)elapsed / (f32)p->fadein * p->fade;
    } else wide = 1.0f;
    wide = wide * p->width;
    firstWide = wide * p->widthScale;
    vec_sub_ba(&dir, &line->to, &line->from);
    total = vec_length_us(&dir);
    current = 0.0f;
    vec_set_length_us(&dir, &dir, 1.0f);
    vec_sub_ba(&cam, D_L01_001E2A40_00409448, &line->from);
    vec3_cross_us(&cross, &cam, &dir);
    vec_set_length_us(&cross, &cross, 1.0f);
    if (!p->unk_40) p->unk_40 = &D_L01_001D6430_00409448;
    if (!p->unk_44) p->unk_44 = &D_L01_001D6450_00409448;
    if (!p->unk_48) p->unk_48 = &D_L01_001D6410_00409448;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, (1.0f / p->p0));
    t = (1.0f / p->p1);
    vals.v[1] = r / (1.0f / p->p0) - 8.0f;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, t);
    t = (1.0f / (p->p0 * p->p2));
    vals.v[0] = r / (1.0f / p->p1) - 8.0f;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, t);
#ifdef VERSION_KR
    period = (1.0f / (p->p1 * p->p3));
#else
    t = (1.0f / (p->p1 * p->p3));
#endif
    vals.v[3] = r / (1.0f / (p->p0 * p->p2)) - 8.0f;
#ifdef VERSION_KR
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, period);
    layer_offset = r / (1.0f / (p->p1 * p->p3)) - 8.0f;
#else
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, t);
    t = r / (1.0f / (p->p1 * p->p3)) - 8.0f;
#endif
    draw.a = &from; draw.b = &to; draw.cross = &cross;
    draw.width = wide; draw.other = wide;
    draw.f0 = &vals.v[0]; draw.f1 = &vals.v[1]; draw.f2 = &vals.v[2]; draw.f3 = &vals.v[3];
    draw.unk_28 = p->a; draw.b2c = p->b;
#ifdef VERSION_KR
    vals.v[2] = layer_offset;
#else
    vals.v[2] = t;
#endif
    random_point_near_us(8, 0);
    random_point_near_us(20, 0xff9000000260UL);
    random_point_near_us(71, 0x513f1);
    random_point_near_us(6, fx_tex0_us(p->texture));
    fx_strip_vu1_setup_us();
    if (p->first > 0.0f) {
        seg = p->first;
        if (total < seg) seg = total;
        from = line->from;
        vec_scale_us(&to, &dir, seg);
#ifndef VERSION_KR
        current = seg + current;
#endif
        vec_add_ab(&to, &to, &line->from);
        draw.width = firstWide; draw.length = seg;
        beam_piece_draw_lod((BeamPieceParams *)p, (BeamPieceSegment *)&draw);
#ifdef VERSION_KR
        current = seg + current;
#endif
        draw.width = wide;
    }
    while (current < total - 0.05f) {
        seg = total - current;
        if (p->step * (f32)p->count < seg) seg = p->step * (f32)p->count;
        vec_scale_us(&from, &dir, current);
        next = current + seg;
        vec_add_ab(&from, &from, &line->from);
        vec_scale_us(&to, &dir, next);
        current = next;
        vec_add_ab(&to, &to, &line->from);
        draw.length = seg;
        beam_piece_draw_lod((BeamPieceParams *)p, (BeamPieceSegment *)&draw);
    }
    random_point_near_us(71, 0x5360b);
}
/* localdecomp:end func_L01_00409448 */
