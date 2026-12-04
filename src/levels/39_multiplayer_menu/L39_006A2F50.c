#include "common.h"

/* declared by functions of L39_006A29D0.c, which this file was cut from */
extern void *func_00381FF0(s32);

/* localdecomp:start func_L39_006A2F50 */
typedef struct H_006A2F50 {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} H_006A2F50;
typedef struct P_006A2F50 {
    H_006A2F50 h;
    u8 b48;
    s32 f4C;
} P_006A2F50;
typedef struct T_006A2F50 {
    H_006A2F50 h;
    char text[0x50];
    u8 pad98[0x8];
} T_006A2F50;
typedef struct S_006A2F50 {
    H_006A2F50 h;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    s32 f58;
    s32 f5C;
} S_006A2F50;
typedef struct F_006A2F50 {
    H_006A2F50 h;
    u8 b48;
    u8 pad49[0xC7];
    s32 max;
    u8 b114;
    u8 b115;
    u8 b116;
    u8 pad117[9];
} F_006A2F50;
typedef struct N_006A2F50 {
    H_006A2F50 h;
    s32 f48;
    s32 f4C;
    s32 data;
    s32 max;
    s32 f58;
    s32 f5C;
    s32 sel;
    f32 f64;
    u8 pad68[8];
} N_006A2F50;
typedef struct K_006A2F50 {
    H_006A2F50 h;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0xC];
} K_006A2F50;
typedef struct M_006A2F50 {
    H_006A2F50 h;
    s32 f48;
    s32 n;
    void *items[0x60];
} M_006A2F50;

extern u8 D_L39_0047D858[];
extern char D_L39_00248698[];
extern const f32 D_L39_004B0430[];
extern s32 D_L39_002487C0[8] __attribute__((section(".sdata")));

static __inline__ void item_006A2F50(void *it, s32 name, f32 x, f32 y, f32 w, f32 h) {
    extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
    ((H_006A2F50 *)it)->type = 0;
    func_L39_0068CD28(it, name, x, y, w, h);
}

static __inline__ void cell_006A2F50(S_006A2F50 *it) {
    item_006A2F50(it, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    it->h.type = 12;
    it->f58 = -1;
    it->f50 = 0.0f;
    it->f48 = 0.0f;
    it->f54 = 1.0f;
    it->f4C = 1.0f;
    it->f5C = 0x706EC8FF;
}

static __inline__ void f8_006A2F50(F_006A2F50 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 max, u8 c0, u8 c1, u8 c2) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 8;
    t->b48 = 0;
    t->b114 = c0;
    t->max = max;
    t->b115 = c1;
    t->b116 = c2;
}

static __inline__ void l1_006A2F50(P_006A2F50 *t, s32 text, f32 x, f32 y, f32 w, f32 h) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 1;
}

extern void func_00120D28(void *, void *, s32);
static __inline__ void t7_006A2F50(T_006A2F50 *t, s32 text, f32 x, f32 y, f32 w, f32 h, char *label) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 7;
    if (label != 0) {
        func_00120D28(t->text, label, 0x4F);
        t->text[0x4F] = 0;
    } else {
        t->text[0] = 0;
    }
}

static __inline__ void n5_006A2F50(N_006A2F50 *t, s32 text, f32 x, f32 y, f32 w, f32 h, void *data) {
    item_006A2F50(t, text, x, y, w, h);
    t->data = (s32)data;
    t->h.type = 5;
    t->f48 = 0;
    t->f4C = 0;
    t->max = 8;
    t->f58 = 0;
    t->f5C = 0;
    t->sel = -1;
    t->f64 = 0.0f;
}

static __inline__ void k6_006A2F50(K_006A2F50 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 v48, s32 v4C, s32 a, s32 b, s32 c, s32 d, s32 e) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 6;
    t->f48 = v48;
    t->f4C = v4C;
    t->f50 = a;
    t->f54 = b;
    t->f58 = c;
    t->f60 = e;
    t->f5C = d;
}

static __inline__ void m_006A2F50(M_006A2F50 *t) {
    item_006A2F50(t, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    t->f48 = 0x2E;
    t->n = 0;
    t->h.x = 0.0f;
    t->h.y = 0.0f;
    t->h.w = 1.0f;
    t->h.h = 1.0f;
}

static __inline__ void p4_006A2F50(P_006A2F50 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 sel) {
    item_006A2F50(t, text, x, y, w, h);
    t->f4C = sel;
    t->h.type = 4;
    t->b48 = 0;
}

void *func_L39_006A2F50(u8 *self) {
    extern void *func_L39_00688388(void *);
    extern void func_L39_00689670(void *, void *);
    P_006A2F50 box;
    S_006A2F50 c0[4];
    S_006A2F50 c1[8];
    F_006A2F50 f1;
    F_006A2F50 f2;
    F_006A2F50 f3;
    F_006A2F50 f4;
    T_006A2F50 txt;
    F_006A2F50 f6;
    P_006A2F50 l7;
    P_006A2F50 l8;
    N_006A2F50 spin;
    K_006A2F50 pk;
    P_006A2F50 l11;
    M_006A2F50 menu;
    s32 i;
    void *data;

    func_L39_00688388(self);
    *(u8 **)(self + 0x2A4) = self + 0x340;
    *(void **)(self + 0x60) = D_L39_0047D858;

    p4_006A2F50(&box, D_L39_00248698, 0.50025f, 0.2175f, 0.815f, 0.15f, -1);

    {
        S_006A2F50 *q = c0;
        s32 n = 3;
        do {
            cell_006A2F50(q);
            q++;
        } while (--n != -1);
    }
    {
        S_006A2F50 *q = c1;
        s32 n = 7;
        do {
            cell_006A2F50(q);
            q++;
        } while (--n != -1);
    }

    f8_006A2F50(&f1, func_00381FF0(0xFE6), D_L39_004B0430[0], D_L39_004B0430[5] * 0.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    f8_006A2F50(&f2, func_00381FF0(0xFE9), D_L39_004B0430[0], D_L39_004B0430[5] + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    f8_006A2F50(&f3, func_00381FF0(0xFEA), D_L39_004B0430[0], D_L39_004B0430[5] * 2.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    f8_006A2F50(&f4, func_00381FF0(0x116C), D_L39_004B0430[0], D_L39_004B0430[5] * 3.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    t7_006A2F50(&txt, func_00381FF0(0x1607), D_L39_004B0430[0], D_L39_004B0430[5] * 4.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], D_L39_00248698);
    f8_006A2F50(&f6, func_00381FF0(0x116D), D_L39_004B0430[0], D_L39_004B0430[5] * 5.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3], 0x20, 0, 0, 0);
    l1_006A2F50(&l7, func_00381FF0(0x169D), D_L39_004B0430[0], D_L39_004B0430[5] * 10.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3]);
    l1_006A2F50(&l8, D_L39_00248698, 0.0f, 0.0f, 0.0f, 0.0f);

    data = func_00381FF0(0x1015);
    n5_006A2F50(&spin, D_L39_00248698, 0.69f, 0.86f, 0.335f, 1.0f, data);

    k6_006A2F50(&pk, func_00381FF0(0xFE7), D_L39_004B0430[12], D_L39_004B0430[17] * 0.0f + D_L39_004B0430[13], D_L39_004B0430[14], D_L39_004B0430[15], 1, 1, 2, 1, -1, -1, -1);

    l1_006A2F50(&l11, func_00381FF0(0xF8C), 0.695f, 0.834f, 1.0f, 1.0f);

    m_006A2F50(&menu);
    menu.n = 24;
    menu.items[0] = &box;
    for (i = 0; i < 4; i++) {
        c0[i].f58 = 0xED26;
        menu.items[1 + i] = &c0[i];
    }
    for (i = 0; i < 8; i++) {
        c1[i].f58 = D_L39_002487C0[i];
        menu.items[5 + i] = &c1[i];
    }
    menu.items[13] = &f1;
    menu.items[14] = &f2;
    menu.items[15] = &f3;
    menu.items[16] = &f4;
    menu.items[17] = &txt;
    menu.items[18] = &f6;
    menu.items[19] = &l7;
    menu.items[20] = &l8;
    menu.items[21] = &spin;
    menu.items[22] = &pk;
    menu.items[23] = &l11;
    func_L39_00689670(self, &menu);
    *(s32 *)(self + 0x310) = 1;
    *(s32 *)(self + 0x2C0) = 0;
    return self;
}
/* localdecomp:end func_L39_006A2F50 */

LINKER_REMNANT("asm/levels", func_L39_006A3660);

/* localdecomp:start func_L39_006A3668 */
extern u8 D_L39_0047D858[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_006A3668(void *object, s32 flags)
{
    *(void **)((u8 *)object + 96) = D_L39_0047D858;
    func_L39_00688400(object, flags);
}
/* localdecomp:end func_L39_006A3668 */
