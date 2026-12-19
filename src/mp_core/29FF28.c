#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029FF28 */
extern f32 func_002809C8(f32);
extern s32 func_00284C60(s32, s32);
extern s32 func_00284C60();
extern s32 func_0029FDE8();
extern s32 func_0029FDE8(void *, s32);
s32 func_0029FDE8(void *p, s32 mask);
#include "structs/sprite.h"
typedef struct {
    u8 pad0[0x20];
    f32 ox, oy;
    u32 bg;
    f32 depth;
    u8 pad30[8];
    u32 c0, c1, c2, c3;
    u16 tex, frame;
} Obj_3EF698;
extern f32 D_00243EE0;
extern f32 D_00243EE4;
static __inline__ SpriteVertexColors fill_3EF698(u32 c) {
    return (SpriteVertexColors){ c, c, c, c };
}
static __inline__ void draw_3EF698(s32 tex, SpriteVertexColors c, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth) {
    extern f32 func_002809C8(f32);
    extern void func_00284F80(s32, f32, f32, f32, f32, const SpriteVertexColors *, f32);
    f32 hx = (x1 - x0) * 0.5f;
    f32 hy = (y1 - y0) * 0.5f;
    func_00284F80(tex, (f32)(s32)((x0 + hx) * D_00243EE0), (f32)(s32)((y0 + hy) * D_00243EE4),
                  (f32)(s32)(hx * D_00243EE0), (f32)(s32)(hy * D_00243EE4), &c, func_002809C8(depth));
}
static __inline__ void drawp_3EF698(s32 tex, SpriteVertexColors *c, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth) {
    draw_3EF698(tex, (SpriteVertexColors){ c->c0, c->c1, c->c2, c->c3 }, x0, y0, x1, y1, depth);
}
void func_0029FF28(Obj_3EF698 *o, f32 *r) {
    extern s32 func_00284C60(s32, s32);
    extern s32 func_0029FDE8(void *, s32);
    s32 tex = func_00284C60(o->tex, o->frame);
    SpriteVertexColors col = (SpriteVertexColors){ o->c0, o->c1, o->c2, o->c3 };
    if (func_0029FDE8(o, 0x40)) {
        SpriteVertexColors b = fill_3EF698(o->bg);
        {
            drawp_3EF698(tex, &b, r[0] + o->ox, r[1] + o->oy, r[2] + o->ox, r[3] + o->oy, o->depth);
        }
    }
    drawp_3EF698(tex, &col, r[0], r[1], r[2], r[3], o->depth);
}
/* localdecomp:end func_0029FF28 */

/* localdecomp:start func_002A0228 */
#include "structs/sprite.h"
extern f32 D_00243EE0;
extern f32 D_00243EE4;
typedef struct { s32 f0; s32 *vt4; } OB_3EA078;
typedef struct { u8 p0[8]; s32 f8; s32 fC; } PP_3EA078;
typedef struct { u8 pad0[0x20]; f32 f20, f24; s32 f28; f32 f2C; u8 pad1[0x8]; s32 f38; u8 pad2[0x14]; OB_3EA078 *f50; } O_3EA078;
extern f32 D_00243EE0 __attribute__((section(".rodata")));
extern f32 D_00243EE4 __attribute__((section(".rodata")));
extern unsigned long func_00287A18(s32);
extern void func_0027F0A8(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);
/* the same code as frontbin's func_003EF5E0 */
s32 func_002A0228(O_3EA078 *o, f32 *r) {
    OB_3EA078 *ob = o->f50;
    s32 k38;
    if ((ob->f0 ^ 2) == 0) {
        k38 = o->f38;
        if (func_0029FDE8(o, 0x40)) {
            f32 x1, y1, x0, y0, ox, oy, sc, w, h;
            s32 a, b, k28;
            unsigned long res;
            PP_3EA078 *pp;
            ox = o->f20;
            oy = o->f24;
            k28 = o->f28;
            pp = (PP_3EA078 *)((s32 (*)())*(s32 *)((u8 *)ob->vt4 + 0x18))(ob);
            x0 = r[0] + ox;
            y0 = r[1] + oy;
            x1 = r[2] + ox;
            y1 = r[3] + oy;
            sc = o->f2C;
            a = pp->f8;
            b = pp->fC;
            w = x1 - x0;
            h = y1 - y0;
            res = func_00287A18((s32)pp);
            func_0027F0A8((s32)(x0 * D_00243EE0), (s32)(y0 * D_00243EE4), (s32)(w * D_00243EE0), (s32)(h * D_00243EE4), 0, 0, a, b, sc, (unsigned long)(u32)k28, res);
        }
        {
            f32 x1, y1, x0, y0, sc;
            s32 a, b;
            unsigned long res;
            PP_3EA078 *pp;
            pp = (PP_3EA078 *)((s32 (*)())*(s32 *)((u8 *)ob->vt4 + 0x18))(ob);
            x0 = r[0];
            y0 = r[1];
            x1 = r[2] - x0;
            y1 = r[3] - y0;
            sc = o->f2C;
            a = pp->f8;
            b = pp->fC;
            res = func_00287A18((s32)pp);
            func_0027F0A8((s32)(x0 * D_00243EE0), (s32)(y0 * D_00243EE4), (s32)(x1 * D_00243EE0), (s32)(y1 * D_00243EE4), 0, 0, a, b, sc, (unsigned long)(u32)k38, res);
        }
    }
    return 0;
}
/* localdecomp:end func_002A0228 */
