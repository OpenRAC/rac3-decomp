#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0040B858 (src/levels/shared/L01_0040B3C0.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 *p0;
    f32 *p1;
    f32 *dir;
    f32 scale;
    f32 lo;
    f32 hi;
    f32 *a18;
    f32 *a1c;
    f32 *a20;
    f32 *a24;
    u32 c28;
    u32 c2c;
} BeamPieceSegment;
typedef struct {
    u8 pad[0x38];
    f32 r0;
    f32 r1;
    s32 x40;
    s32 x44;
    s32 x48;
} BeamPieceParams;
extern u8 D_L01_001E2A40_00409448[];
extern void beam_piece_draw_lod(BeamPieceParams *, BeamPieceSegment *);

/* localdecomp:start func_L01_00409448 */
typedef struct {vu0_v4 from,to; s32 state,time;} W16Line;
typedef struct {
    s32 fadein, fadeout;
    f32 fade;
    s32 a, b;
    f32 width, widthScale, first;
    f32 p0, p1, p2, p3, step;
    s32 count;
    u8 pad[8];
    void *a40, *a44, *a48;
    s32 texture;
} W16Params;
typedef struct {f32 v[4];} W16Vals;
typedef struct {void *a, *b, *cross; f32 length, width, other; f32 *f0, *f1, *f2, *f3; s32 a28, b2c;} W16Draw;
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
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 fast_fmod(f32, f32);
extern void func_003A3EF0(s32, unsigned long);
extern unsigned long func_00384EC0(s32);
extern void func_00388018(void);
extern void func_003886E8(void *, void *, f32);

void fx_beam_rings_us(W16Line *line, W16Params *p) {
    vu0_v4 dir, cam, cross, from, to;
    W16Draw draw;
    W16Vals vals;
    f32 t, wide, total, current, firstWide, seg, end, next, r;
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
    total = func_00388770(&dir);
    current = 0.0f;
    func_00388830(&dir, &dir, 1.0f);
    vec_sub_ba(&cam, D_L01_001E2A40_00409448, &line->from);
    func_00388758(&cross, &cam, &dir);
    func_00388830(&cross, &cross, 1.0f);
    if (!p->a40) p->a40 = &D_L01_001D6430_00409448;
    if (!p->a44) p->a44 = &D_L01_001D6450_00409448;
    if (!p->a48) p->a48 = &D_L01_001D6410_00409448;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, (1.0f / p->p0));
    t = (1.0f / p->p1);
    vals.v[1] = r / (1.0f / p->p0) - 8.0f;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, t);
    t = (1.0f / (p->p0 * p->p2));
    vals.v[0] = r / (1.0f / p->p1) - 8.0f;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, t);
    t = (1.0f / (p->p1 * p->p3));
    vals.v[3] = r / (1.0f / (p->p0 * p->p2)) - 8.0f;
    r = fast_fmod((f32)D_L01_001DFBC0_00409448, t);
    t = r / (1.0f / (p->p1 * p->p3)) - 8.0f;
    draw.a = &from; draw.b = &to; draw.cross = &cross;
    draw.width = wide; draw.other = wide;
    draw.f0 = &vals.v[0]; draw.f1 = &vals.v[1]; draw.f2 = &vals.v[2]; draw.f3 = &vals.v[3];
    draw.a28 = p->a; draw.b2c = p->b;
    vals.v[2] = t;
    func_003A3EF0(8, 0);
    func_003A3EF0(20, 0xff9000000260UL);
    func_003A3EF0(71, 0x513f1);
    func_003A3EF0(6, func_00384EC0(p->texture));
    func_00388018();
    if (p->first > 0.0f) {
        seg = p->first;
        if (total < seg) seg = total;
        from = line->from;
        func_003886E8(&to, &dir, seg);
        current = seg + current;
        vec_add_ab(&to, &to, &line->from);
        draw.width = firstWide; draw.length = seg;
        beam_piece_draw_lod((BeamPieceParams *)p, (BeamPieceSegment *)&draw);
        draw.width = wide;
    }
    while (current < total - 0.05f) {
        seg = total - current;
        if (p->step * (f32)p->count < seg) seg = p->step * (f32)p->count;
        func_003886E8(&from, &dir, current);
        next = current + seg;
        vec_add_ab(&from, &from, &line->from);
        func_003886E8(&to, &dir, next);
        current = next;
        vec_add_ab(&to, &to, &line->from);
        draw.length = seg;
        beam_piece_draw_lod((BeamPieceParams *)p, (BeamPieceSegment *)&draw);
    }
    func_003A3EF0(71, 0x5360b);
}
/* localdecomp:end func_L01_00409448 */
