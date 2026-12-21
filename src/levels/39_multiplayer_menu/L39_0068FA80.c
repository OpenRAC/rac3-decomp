#include "common.h"

/* declared by functions of L39_0068F810.c, which this file was cut from */
extern s32 *D_L39_0024D760;

/* localdecomp:start func_L39_0068FA80 */
/*
 * mp_player_panel_update: Fills the details panel of the highlighted player of the IGNORE LIST screen (the BUDDIES screen has its own copy, func_L39_00691900):
 * looks the player up (func_L39_006D6E50), asks for the
 * online status (func_L39_006D31B8) and writes the player's name, clan, ranks and statistics
 * into the text fields, each formatted with D_L39_00247CD8. The title and description lines
 * follow from the status: the texts 0xFAE with 0xFAC, 0xFAD, 0xF76, 0xFAF or 0xFB1, and 0x12C6
 * when the player cannot be found.
 */
extern u8 D_L39_00247CD8[];
extern s32 func_L39_006D6E50(s32, s32, s32, void *);
extern s32 func_L39_006D31B8(s32, s32, s32);
extern char *func_L39_006D6CF8(s32, s32, s32, s32);
extern char *func_L39_006D98C8(s32, s32);
extern char *func_L39_006D9328(s32, s32);
extern s32 func_L39_006DF598(f32, f32);
extern char *func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);

typedef struct {
    s32 pad0[2];
    s32 f08;
    s32 f0C;
    s32 pad10;
    s32 f14;
    s32 f18;
    s32 pad1C[3];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 pad34[0x57];
} S_0068FA80_Info;

typedef struct {
    f32 a[4];
    f32 b[4];
    s32 rest[5];
} S_0068FA80_Ranges;

typedef struct S_0068FA80_Obj S_0068FA80_Obj;
typedef struct {
    u8 pad0[0x1C];
    void (*setVisible)(S_0068FA80_Obj *, s32, s32);
    u8 pad20[0x24];
    void (*setScale)(S_0068FA80_Obj *, s32, f32, f32);
    u8 pad48[0x44];
    s32 (*getSelected)(S_0068FA80_Obj *);
    u8 pad90[0x28];
    void (*setText)(S_0068FA80_Obj *, void *);
} S_0068FA80_Vt;
struct S_0068FA80_Obj {
    u8 pad0[0x60];
    S_0068FA80_Vt *vt;
};
typedef struct {
    u8 pad0[0x110];
    S_0068FA80_Obj *list;
    u8 pad114[0x10];
    S_0068FA80_Obj *title;
    S_0068FA80_Obj *desc;
    S_0068FA80_Obj *name;
    S_0068FA80_Obj *t130;
    u8 pad134[4];
    S_0068FA80_Obj *t138;
    S_0068FA80_Obj *t13C;
    S_0068FA80_Obj *t140;
    S_0068FA80_Obj *t144;
    S_0068FA80_Obj *t148;
    S_0068FA80_Obj *t14C;
    S_0068FA80_Obj *star[4];
    u8 pad160[0x150];
    s32 enabled;
    s32 ids[0x40];
    s32 cur;
    s32 prev;
} S_0068FA80_Self;

void func_L39_0068FA80(char *menu) {
    S_0068FA80_Self *state = (S_0068FA80_Self *)menu;
    S_0068FA80_Info info;
    u8 text[0x100];
    S_0068FA80_Ranges r;
    char *g;
    s32 idx;
    s32 id;
    s32 list;
    s32 stats;
    s32 status;
    char *entry;
    char *p;
    char *q;
    s32 mode;
    s32 n;
    s32 i;
    f32 *pa;
    f32 *pb;

    if (state->enabled == 0) {
        return;
    }
    idx = state->list->vt->getSelected(state->list);
    if (idx == -1) {
        return;
    }
    id = state->ids[idx];
    state->cur = id;
    if (id == state->prev) {
        return;
    }
    g = (char *)D_L39_0024D760;
    list = *(s32 *)(g + 0x44);
    state->prev = id;
    if (func_L39_006D6E50(list, id, 0, &info) == 0) {
        return;
    }
    status = 0;
    if (info.f30 >= 0) {
        status = func_L39_006D31B8(*(s32 *)(g + 0x38), state->cur, info.f30);
    }
    if (status != 0) {
        state->name->vt->setText(state->name, (void *)(status + 0x20));
    } else {
        state->name->vt->setText(state->name, func_00381FF0(0x12C6));
    }
    state->name->vt->setScale(state->name, 1, 1.0f, 0.0f);

    entry = func_L39_006D6CF8(list, state->cur, 1, 0);
    if (entry != 0) {
        func_00120048(text, D_L39_00247CD8, *(s32 *)(entry + 0x1C));
    } else {
        text[0] = 0;
    }
    mode = 0;
    state->t130->vt->setText(state->t130, text);
    func_00120048(text, D_L39_00247CD8, info.f08);
    state->t13C->vt->setText(state->t13C, text);
    func_00120048(text, D_L39_00247CD8, info.f0C);
    state->t140->vt->setText(state->t140, text);
    func_00120048(text, D_L39_00247CD8, info.f14);
    state->t144->vt->setText(state->t144, text);
    func_00120048(text, D_L39_00247CD8, info.f18);
    state->t148->vt->setText(state->t148, text);
    func_00120048(text, D_L39_00247CD8, info.f28);
    state->t14C->vt->setText(state->t14C, text);
    func_00120048(text, D_L39_00247CD8, info.f2C);
    state->t138->vt->setText(state->t138, text);

    stats = *(s32 *)(g + 0x48);
    p = func_L39_006D98C8(stats, state->cur);
    q = func_L39_006D9328(stats, state->cur);
    if (p != 0) {
        if (*(s32 *)(p + 0x40) == 0) {
            mode = 3;
        } else {
            mode = (*(s32 *)(p + 0x40) == 1) ? 2 : 0;
        }
    } else if (q != 0) {
        mode = *(s32 *)(q + 0x40);
    }
    if (q != 0) {
        n = 1;
        r = *(S_0068FA80_Ranges *)(q + 0x48);
        pb = r.b;
        pa = r.a;
        for (i = 3; i >= 0; i--) {
            if (*pa > 0.0f) {
                n = (func_L39_006DF598(*pa, *pb) < n) ? n : func_L39_006DF598(*pa, *pb);
            }
            pb++;
            pa++;
        }
        state->star[0]->vt->setVisible(state->star[0], n > 0, 0);
        state->star[1]->vt->setVisible(state->star[1], n >= 2, 0);
        state->star[2]->vt->setVisible(state->star[2], n >= 3, 0);
        state->star[3]->vt->setVisible(state->star[3], n >= 4, 0);
    }

    if (**(s32 **)((char *)D_L39_0024D760 + 0x30) == state->cur) {
        state->title->vt->setText(state->title, func_00381FF0(0xFAE));
        state->desc->vt->setText(state->desc, func_00381FF0(0xFAC));
    } else if (mode == 0) {
        state->title->vt->setText(state->title, func_00381FF0(0xFAD));
        state->desc->vt->setText(state->desc, func_00381FF0(0xFAD));
    } else if (mode == 1) {
        state->title->vt->setText(state->title, func_00381FF0(0xFAE));
        state->desc->vt->setText(state->desc, func_00381FF0(0xF76));
    } else if (mode == 2) {
        state->title->vt->setText(state->title, func_00381FF0(0xFAE));
        state->desc->vt->setText(state->desc, func_00381FF0(0xFAF));
    } else if (mode == 3) {
        state->title->vt->setText(state->title, func_00381FF0(0xFAE));
        state->desc->vt->setText(state->desc, func_00381FF0(0xFB1));
    }
}
/* localdecomp:end func_L39_0068FA80 */

LINKER_REMNANT("asm/levels", func_L39_0068FFC8);

/* localdecomp:start func_L39_0068FFD8 */
/*
 * mp_buddies_screen_init: Constructor of the BUDDIES screen (screen 4, vtable D_L39_0047C820).
 * Same layout as the IGNORE LIST screen: a list box of buddies (text 0x101A), four labels,
 * eleven detail text fields and four image bars, built into widgets through
 * mp_menu_build_items.
 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} H_0068FFD8;

typedef struct {
    H_0068FFD8 h;
    s32 x48;
    s32 x4C;
    void *help;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    u8 pad68[8];
} B_0068FFD8;

typedef struct {
    H_0068FFD8 h;
    u8 pad48[8];
} A_0068FFD8;

typedef struct {
    H_0068FFD8 h;
    char str[0xC8];
    s32 x110;
    u8 x114;
    u8 x115;
    u8 x116;
    u8 pad117[9];
} T_0068FFD8;

typedef struct {
    H_0068FFD8 h;
    f32 x48;
    f32 x4C;
    f32 x50;
    f32 x54;
    s32 x58;
    s32 x5C;
} C_0068FFD8;

typedef struct {
    H_0068FFD8 h;
    s32 x48;
    s32 x4C;
    void *items[20];
    u8 pad[0x1D0 - 0xA0];
} D_0068FFD8;

extern u8 D_L39_0047C820[];
extern u8 D_L39_00247D38[];
__asm__(".extern D_L39_00247D38, 4");
extern f32 D_L39_00247D34;
__asm__(".extern D_L39_00247D34, 4");
extern void *func_L39_00688388(void *);
extern void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_L39_00689670(void *, void *);

static __inline__ void lab_0068FFD8(H_0068FFD8 *t, s32 text, f32 x, f32 y, f32 w, f32 h) {
    t->type = 0;
    func_L39_0068CD28((u8 *)t, text, x, y, w, h);
}

static __inline__ void B_init_0068FFD8(B_0068FFD8 *t, s32 text, void *help, f32 x, f32 y, f32 w, f32 h, s32 n, s32 sel) {
    lab_0068FFD8(&t->h, text, x, y, w, h);
    t->help = help;
    t->h.type = 5;
    t->x48 = 0;
    t->x4C = 0;
    t->x54 = n;
    t->x58 = 0;
    t->x5C = 0;
    t->x60 = sel;
    t->x64 = 0;
}

static __inline__ void A_init_0068FFD8(A_0068FFD8 *t, s32 text, f32 x, f32 y, f32 w, f32 h) {
    lab_0068FFD8(&t->h, text, x, y, w, h);
    t->h.type = 1;
}

static __inline__ void T_init_0068FFD8(T_0068FFD8 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 n, u8 c0, u8 c1, u8 c2) {
    lab_0068FFD8(&t->h, text, x, y, w, h);
    t->h.type = 8;
    t->str[0] = 0;
    t->x114 = c0;
    t->x110 = n;
    t->x115 = c1;
    t->x116 = c2;
}

static __inline__ void C_init_0068FFD8(C_0068FFD8 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 id, s32 col, f32 u0, f32 u1) {
    lab_0068FFD8(&t->h, text, x, y, w, h);
    t->h.type = 0xC;
    t->x58 = id;
    t->x48 = u0;
    t->x50 = u0;
    t->x4C = u1;
    t->x54 = u1;
    t->x5C = col;
}

static __inline__ void D_init_0068FFD8(D_0068FFD8 *t) {
    lab_0068FFD8(&t->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    t->x48 = 0x2E;
    t->x4C = 0;
    t->h.x = 0;
    t->h.y = 0;
    t->h.w = 1.0f;
    t->h.h = 1.0f;
}

void *func_L39_0068FFD8(const s32 menu_addr) {
    u8 *menu = (u8 *)menu_addr;
    B_0068FFD8 panel;
    A_0068FFD8 lab0;
    A_0068FFD8 lab1;
    A_0068FFD8 lab2;
    A_0068FFD8 lab3;
    T_0068FFD8 txt0;
    T_0068FFD8 txt1;
    T_0068FFD8 txt2;
    T_0068FFD8 txt3;
    C_0068FFD8 bar0;
    C_0068FFD8 bar1;
    C_0068FFD8 bar2;
    C_0068FFD8 bar3;
    T_0068FFD8 txt4;
    T_0068FFD8 txt5;
    T_0068FFD8 txt6;
    T_0068FFD8 txt7;
    T_0068FFD8 txt8;
    T_0068FFD8 txt9;
    T_0068FFD8 txt10;
    D_0068FFD8 list;
    f32 y;
    f32 ly;
    f32 tx = 0.475f;
    f32 tw = 0.41f;
    f32 bh = 0.04f;
    f32 zero = 0.0f;

    func_L39_00688388(menu);
    *(u8 **)(menu + 0x60) = D_L39_0047C820;
    *(u8 **)(menu + 0x2A4) = menu + 0x27C8;
    B_init_0068FFD8(&panel, (s32)D_L39_00247D38, func_00381FF0(0x101A), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    ly = D_L39_00247D34;
    A_init_0068FFD8(&lab0, (s32)func_00381FF0(0xF8E), 0.687f, ly, 1.0f, 1.0f);
    ly += 0.05f;
    A_init_0068FFD8(&lab1, (s32)func_00381FF0(0x10ED), 0.687f, ly, 1.0f, 1.0f);
    ly += 0.05f;
    A_init_0068FFD8(&lab2, (s32)func_00381FF0(0xFC2), 0.687f, ly, 1.0f, 1.0f);
    A_init_0068FFD8(&lab3, (s32)func_00381FF0(0xFC1), 0.27f, 0.185f, 1.0f, 1.0f);
    y = 0.182f;
    T_init_0068FFD8(&txt0, (s32)func_00381FF0(0xF8A), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt1, (s32)func_00381FF0(0x10FC), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt2, (s32)func_00381FF0(0x1322), 0.48f, y, 0.39f, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt3, (s32)func_00381FF0(0x1101), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    C_init_0068FFD8(&bar0, (s32)D_L39_00247D38, 0.877f, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar1, (s32)D_L39_00247D38, 0.877f - bh, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar2, (s32)D_L39_00247D38, 0.877f - 2 * bh, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar3, (s32)D_L39_00247D38, 0.877f - 3 * bh, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    T_init_0068FFD8(&txt4, (s32)func_00381FF0(0x160B), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt5, (s32)func_00381FF0(0x12A4), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt6, (s32)func_00381FF0(0x1334), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt7, (s32)func_00381FF0(0x1335), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt8, (s32)func_00381FF0(0x1336), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt9, (s32)func_00381FF0(0x1337), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068FFD8(&txt10, (s32)func_00381FF0(0x133E), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    D_init_0068FFD8(&list);
    list.x4C = 20;
    list.items[0] = &panel;
    list.items[1] = &lab0;
    list.items[2] = &lab1;
    list.items[3] = &lab2;
    list.items[4] = &lab3;
    list.items[5] = &txt0;
    list.items[6] = &txt1;
    list.items[7] = &txt2;
    list.items[8] = &txt3;
    list.items[9] = &txt4;
    list.items[10] = &txt5;
    list.items[11] = &txt6;
    list.items[12] = &txt7;
    list.items[13] = &txt8;
    list.items[14] = &txt9;
    list.items[15] = &txt10;
    list.items[16] = &bar0;
    list.items[17] = &bar1;
    list.items[18] = &bar2;
    list.items[19] = &bar3;
    func_L39_00689670(menu, &list);
    return menu;
}
/* localdecomp:end func_L39_0068FFD8 */

LINKER_REMNANT("asm/levels", func_L39_00690860);
