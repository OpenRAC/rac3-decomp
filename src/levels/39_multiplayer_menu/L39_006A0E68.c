#include "common.h"

typedef struct { char pad[0x70]; char *f70; } T;

LINKER_REMNANT("asm/levels", func_L39_006A0E68);

/* localdecomp:start func_L39_006A0E80 */
typedef struct { s32 kind; u8 pad04[0x34]; f32 x, y, w, h; } B_006A0E80;
typedef struct {
    B_006A0E80 b;
    s32 id, count;
    void *children[13];
    u8 pad84[0x14C];
} Root_006A0E80;
typedef struct {
    B_006A0E80 b;
    s32 count;
    void *options;
    s32 value;
    u8 pad54[0x1C];
} Select_006A0E80;
typedef struct { B_006A0E80 b; u8 pad48[8]; } Small_006A0E80;
typedef struct { B_006A0E80 b; char text[80]; u8 pad98[8]; } Text_006A0E80;
typedef struct {
    B_006A0E80 b;
    s32 f48, f4C;
    char *label;
    s32 max;
    s32 f58, f5C;
    s32 sel;
    s32 f64;
    u8 pad68[8];
} Spin_006A0E80;
typedef struct {
    B_006A0E80 b;
    f32 u0, u1, v0, v1;
    s32 tex;
    u32 color;
} Cell_006A0E80;
extern u8 D_L39_0047D730[];
/* The option list and five captions share the same empty string. The
 * one-byte hint lets Ps2EeAs expand the caption addresses relative to $gp
 * while the list uses a full address, as in func_L39_0068E160. */
__asm__(".extern D_L39_002485E0, 1");
extern char D_L39_002485E0[];
extern char D_L39_002485E8[];
extern char D_L39_002485F0[];
extern char D_L39_002485F8[];
extern char D_L39_00248600[];
extern char D_L39_00248608[];
extern char D_L39_00248610[];
extern char D_L39_00248618[];
extern void *func_L39_00688388(void *);
extern void *func_L39_006CC120(void *);
extern char *func_00381FF0(s32);
extern void func_00120D28(void *, void *, s32);
extern void func_L39_0068CD28(void *, char *, f32, f32, f32, f32);
extern void func_L39_00689670(void *, void *);

static __inline__ void base_006A0E80(B_006A0E80 *b, char *text, f32 x, f32 y, f32 w, f32 h) {
    b->kind = 0;
    func_L39_0068CD28(b, text, x, y, w, h);
}

static __inline__ Select_006A0E80 *select_006A0E80(Select_006A0E80 *p, char *text, f32 y, s32 count, void *options) {
    base_006A0E80(&p->b, text, 0.10500002f, y, 0.39f, 0.05f);
    p->b.kind = 3;
    p->count = count;
    p->options = options;
    p->value = 0;
    return p;
}

static __inline__ Small_006A0E80 *small_006A0E80(Small_006A0E80 *p, char *text, f32 x, f32 y, f32 w, f32 h) {
    base_006A0E80(&p->b, text, x, y, w, h);
    p->b.kind = 1;
    return p;
}

static __inline__ Text_006A0E80 *text_006A0E80(Text_006A0E80 *p, char *label, f32 x, f32 y, f32 w, f32 h, char *value) {
    base_006A0E80(&p->b, label, x, y, w, h);
    p->b.kind = 7;
    if (value) {
        func_00120D28(p->text, value, 79);
        p->text[79] = 0;
    } else p->text[0] = 0;
    return p;
}

static __inline__ void spin_006A0E80(Spin_006A0E80 *p, char *text, char *label, f32 x, f32 y, f32 w, f32 h, s32 n, s32 sel) {
    base_006A0E80(&p->b, text, x, y, w, h);
    p->label = label;
    p->b.kind = 5;
    p->f48 = 0;
    p->f4C = 0;
    p->max = n;
    p->f58 = 0;
    p->f5C = 0;
    p->sel = sel;
    p->f64 = 0;
}

static __inline__ void cell_006A0E80(Cell_006A0E80 *p, char *text, f32 x, f32 y, f32 w, f32 h, s32 id, u32 color, f32 lo, f32 hi) {
    base_006A0E80(&p->b, text, x, y, w, h);
    p->b.kind = 12;
    p->tex = id;
    p->u0 = lo;
    p->v0 = lo;
    p->u1 = hi;
    p->v1 = hi;
    p->color = color;
}

static __inline__ void root_006A0E80(Root_006A0E80 *p) {
    base_006A0E80(&p->b, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    p->id = 46;
    p->count = 0;
    p->b.x = 0.0f;
    p->b.y = 0.0f;
    p->b.w = 1.0f;
    p->b.h = 1.0f;
}

/* The option lists are initialised with string lookups before the widgets.
 * The menu constructor copies the completed widget tree from this frame. */
void *func_L39_006A0E80(u8 *self) {
    func_L39_00688388(self);
    *(void **)(self + 0x60) = D_L39_0047D730;
    func_L39_006CC120(self + 0x10C4);
    func_L39_006CC120(self + 0x1298);
    func_L39_006CC120(self + 0x146C);
    *(void **)(self + 0x2A4) = self + 0x1644;
    {
        char *a[11] = { func_00381FF0(0xFBF), func_00381FF0(0xBB1), func_00381FF0(0xBB2), func_00381FF0(0xDA),
                        func_00381FF0(0xBB4), func_00381FF0(0xD8), func_00381FF0(0xD4), func_00381FF0(0x18C4),
                        func_00381FF0(0x18C5), func_00381FF0(0x18C6), func_00381FF0(0x18C7) };
        char *d[4] = { func_00381FF0(0xFBF), func_00381FF0(0x1024), func_00381FF0(0x10E2), func_00381FF0(0x1026) };
        char *e[2] = { func_00381FF0(0x116C), func_00381FF0(0xF67) };
        char *one[1] = { D_L39_002485E0 };
        char *g[8] = { func_00381FF0(0xFBF), D_L39_002485E8, D_L39_002485F0, D_L39_002485F8, D_L39_00248600,
                       D_L39_00248608, D_L39_00248610, D_L39_00248618 };
        Select_006A0E80 s0;
        Select_006A0E80 s1;
        Select_006A0E80 s2;
        Text_006A0E80 t;
        Select_006A0E80 s3;
        Select_006A0E80 s4;
        Small_006A0E80 l0;
        Small_006A0E80 l1;
        Spin_006A0E80 sp;
        Cell_006A0E80 c0;
        Cell_006A0E80 c1;
        Cell_006A0E80 c2;
        Cell_006A0E80 c3;
        Root_006A0E80 root;

        select_006A0E80(&s0, func_00381FF0(0xFEA), 0.20383331f, 2, e);
        select_006A0E80(&s1, func_00381FF0(0xFBA), 0.3055f, 11, a);
        select_006A0E80(&s2, func_00381FF0(0xFBB), 0.40716666f, 4, d);
        text_006A0E80(&t, func_00381FF0(0x160B), 0.10500002f, 0.50883335f, 0.39f, 0.05f,
                      func_00381FF0(0xFBF));
        select_006A0E80(&s3, func_00381FF0(0xFB8), 0.6105f, 8, g);
        select_006A0E80(&s4, func_00381FF0(0x116C), 0.71216667f, 1, one);
        small_006A0E80(&l0, func_00381FF0(0x10E9), 0.3f, 0.82f, 0.39f, 0.05f);
        small_006A0E80(&l1, func_00381FF0(0x10EA), 0.715f, 0.19f, 1.0f, 1.0f);
        spin_006A0E80(&sp, D_L39_002485E0, func_00381FF0(0x1016), 0.716f, 0.52f, 0.36f, 0.6f, 12, -1);
        cell_006A0E80(&c0, D_L39_002485E0, 0.48f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&c1, D_L39_002485E0, 0.445f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&c2, D_L39_002485E0, 0.405f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&c3, D_L39_002485E0, 0.37f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        root_006A0E80(&root);
        root.count = 13;
        root.children[0] = &s0;
        root.children[1] = &s1;
        root.children[2] = &s2;
        root.children[3] = &t;
        root.children[4] = &s3;
        root.children[5] = &s4;
        root.children[6] = &l0;
        root.children[7] = &l1;
        root.children[8] = &sp;
        root.children[9] = &c0;
        root.children[10] = &c1;
        root.children[11] = &c2;
        root.children[12] = &c3;
        func_L39_00689670(self, &root);
    }
    self[0x2A8] = 0;
    *(s32 *)(self + 0x2B0) = 0;
    *(s32 *)(self + 0x2B4) = 0;
    *(s32 *)(self + 0x1640) = 0;
    return self;
}
/* localdecomp:end func_L39_006A0E80 */

LINKER_REMNANT("asm/levels", func_L39_006A1728);

/* localdecomp:start func_L39_006A1730 */
void func_L39_00688400(void *, s32);
void func_L39_006CC158(void *, s32);
extern u8 D_L39_0047D730[];

void func_L39_006A1730(void *arg0, s32 arg1) {
    *(void **)((u8 *)arg0 + 0x60) = D_L39_0047D730;
    func_L39_006CC158(arg0 + 0x146C, 2);
    func_L39_006CC158(arg0 + 0x1298, 2);
    func_L39_006CC158(arg0 + 0x10C4, 2);
    func_L39_00688400(arg0, arg1);
}
/* localdecomp:end func_L39_006A1730 */
