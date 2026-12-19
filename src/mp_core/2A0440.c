#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002A0440 */
typedef struct { u32 c0, c1, c2, c3; } Color_002A0440;
typedef struct VT_002A0440 {
    u8 pad[0x20];
    void (*fill)(void *o, s32 a1, f32 *rect, s32 one);
} VT_002A0440;
typedef struct CVT_002A0440 {
    u8 pad[8];
    void (*fade)(void *c, s32 v);
} CVT_002A0440;
typedef struct { s32 f0; CVT_002A0440 *vt4; } Child_002A0440;
typedef struct {
    u8 pad0[8];
    VT_002A0440 *vt;
    u8 padC[0x14];
    f32 offx, offy;
    u32 background;
    u8 pad2C[0xC];
    u32 col0, col1, col2, col3;
    u16 count;
    u8 pad4A[2];
    u8 max, t, state;
    u8 pad4F;
    Child_002A0440 *child;
} Obj_002A0440;
extern f32 D_00243EE0;
extern f32 D_00243EE4;
extern s32 func_0029FDE8(void *, s32);
extern void func_0029FE38(void *, f32 *);
extern s32 func_002A0228(void *, f32 *);
extern void func_0029FF28(void *, f32 *);
extern void func_0027FED0(s32, s32, s32, s32, s32, Color_002A0440);

static __inline__ Color_002A0440 colors_002A0440(u32 c) {
    return (Color_002A0440){ c, c, c, c };
}

static __inline__ void fill_002A0440(Color_002A0440 c, f32 x0, f32 y0, f32 x1, f32 y1) {
    func_0027FED0((s32)(x0 * D_00243EE0), (s32)(y0 * D_00243EE4),
                  (s32)(x1 * D_00243EE0), (s32)(y1 * D_00243EE4), 0, c);
}

void func_002A0440(Obj_002A0440 *o, s32 a1)
{
    f32 rect[4];
    s32 invisible = 0;
    u32 c0 = o->col0, c1 = o->col1, c2 = o->col2, c3 = o->col3;
    u32 al0, al1, al2, al3;
    s32 diff;

    if (o->child != 0) {
        al0 = c0 >> 24;
        al1 = c1 >> 24;
        al2 = c2 >> 24;
        al3 = c3 >> 24;
        switch (o->state) {
        case 0:
            o->t = 0;
            break;
        case 4:
            o->t = o->t + 1;
            if (o->max < o->t) {
                o->t = o->max;
                o->state = 2;
            }
            goto fade;
        case 2:
            o->child->vt4->fade(o->child, o->count - 1);
            o->state = 3;
        case 3:
            o->t = o->max;
            if ((o->child->f0 ^ 2) == 0) {
                o->state = 1;
            }
            al3 = 0;
            al2 = 0;
            al1 = 0;
            al0 = 0;
            break;
        case 1:
            o->t = o->t - 1;
            if (o->t == 0) {
                o->state = 0;
                o->t = 0;
            }
        fade:
            diff = o->max - o->t;
            al0 = (u8)((s32)(al0 * diff) / o->max);
            al1 = (u8)((s32)(al1 * diff) / o->max);
            al2 = (u8)((s32)(al2 * diff) / o->max);
            al3 = (u8)((s32)(al3 * diff) / o->max);
            break;
        }
        {
        s32 inv = al0 == 0 && al1 == 0 && al2 == 0 && al3 == 0;
        o->col0 = (al0 << 24) | (c0 & 0xFFFFFF);
        o->col1 = (al1 << 24) | (c1 & 0xFFFFFF);
        o->col2 = (al2 << 24) | (c2 & 0xFFFFFF);
        o->col3 = (al3 << 24) | (c3 & 0xFFFFFF);
        invisible = inv;
        }
    }

    o->vt->fill(o, a1, rect, 1);
    func_0029FE38(o, rect);
    if (!invisible) {
        s32 more = 1;

        if (o->count != 0) {
            if (o->child != 0) {
                more = func_002A0228(o, rect);
            } else {
                func_0029FF28(o, rect);
                more = 0;
            }
        }
        if (more != 0) {
            if (func_0029FDE8(o, 0x40)) {
                fill_002A0440(colors_002A0440(o->background), rect[0] + o->offx, rect[1] + o->offy,
                              rect[2] + o->offx, rect[3] + o->offy);
            }
            fill_002A0440((Color_002A0440){ o->col0, o->col1, o->col2, o->col3 },
                          rect[0], rect[1], rect[2], rect[3]);
        }
    }
    if (o->child != 0) {
        o->col0 = c0;
        o->col1 = c1;
        o->col2 = c2;
        o->col3 = c3;
    }
}

typedef struct { u8 b[16]; } B16_3EA648;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3EA648;
/* localdecomp:end func_002A0440 */
LINKER_REMNANT("asm/mp_core/remnants", func_002A07F8);
