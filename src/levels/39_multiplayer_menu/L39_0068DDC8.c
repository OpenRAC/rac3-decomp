#include "common.h"

/* localdecomp:start func_L39_0068DDC8 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern u8 D_L39_00247C30[];
extern u8 D_L39_00247C38[];
extern u8 D_L39_00247C40[];
extern s32 func_L39_006DD860(u8 *, s32);
extern s32 func_L39_006CEA18(u8 *, s32);
extern void func_L39_006D0DD0(u8 *);
extern s32 func_00120B70(u8 *, u8 *, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern u8 *func_00381FF0(s32);

typedef struct {
    s32 pad0;
    s32 count;
    u8 **items;
} S_0068DDC8;

typedef struct {
    u8 pad0[0x2F94];
    s32 sel;
    u8 pad2F98[4];
    S_0068DDC8 list[1];
} SS_0068DDC8;

typedef struct {
    u8 pad0[0x3F0];
    s32 sel;
    u8 pad3F4[0x10];
    S_0068DDC8 list[1];
} SD_0068DDC8;

void func_L39_0068DDC8(u8 *self) {
    void *args[140];
    u8 buf[0x50];
    u8 *s = (u8 *)D_L39_0024D760[0x54 / 4];
    S_0068DDC8 *p1 = 0;
    u8 *d;
    S_0068DDC8 *p0;
    s32 n;
    s32 i;
    s32 m;
    s32 neg;
    s32 cnt;
    u8 *sep = D_L39_00247C30;

    if (*(s32 *)(s + 0x2F94) >= 0) {
        p1 = &((SS_0068DDC8 *)s)->list[((SS_0068DDC8 *)s)->sel];
    }
    d = (u8 *)D_L39_0024D760[0x38 / 4];
    p0 = 0;
    if (d[0x3EC] != 0 && *(s32 *)(d + 0x3F0) >= 0) {
        p0 = &((SD_0068DDC8 *)d)->list[((SD_0068DDC8 *)d)->sel];
    }
    if (self[0x2A8] != 0 && s[0x2F89] == 0 && d[0x3F4] == 0) {
        func_L39_006DD860(s, 1);
        self[0x2A8] = 0;
    }
    if (self[0x2B8] != 0 && d[0x3F4] == 0 && s[0x2F89] == 0) {
        func_L39_006CEA18(d, 0);
        if (*(s32 *)d >= 0) {
            func_L39_006D0DD0(d);
        }
        self[0x2B8] = 0;
    }
    neg = 0;
    if (*(s32 *)d < 0) {
        neg = 1;
    }
    if ((neg || d[0x3F4] == 0) && s[0x2F89] == 0) {
        s32 c = *(s32 *)(s + 0x2F90);
        s32 ch0 = *(s32 *)(self + 0x2AC) != c;
        s32 ch1 = 0;
        if (!neg) {
            s32 gen = *(s32 *)(d + 0x3FC);
            ch1 = *(s32 *)(self + 0x2B4) != gen;
        }
        ch0 |= ch1;
        if (ch0) {
            n = 0;
            if (p1 != 0) {
                *(s32 *)(self + 0x2AC) = c;
                cnt = p1->count;
                *(s32 *)(self + 0x2B0) = cnt;
                if (cnt > 0x40) {
                    *(s32 *)(self + 0x2B0) = 0x40;
                }
                m = 0;
                for (i = 0; i < *(s32 *)(self + 0x2B0); i++) {
                    u8 *name = p1->items[i >> 1] + 0x20;
                    if (func_00120B70(name, D_L39_00247C38, 5) != 0) {
                        args[n++] = name;
                        args[n++] = sep;
                        m++;
                    }
                }
                *(s32 *)(self + 0x2B0) = m;
            }
            if (*(s32 *)d >= 0 && p0 != 0) {
                *(s32 *)(self + 0x2B4) = *(s32 *)(d + 0x3FC);
                cnt = p0->count;
                *(s32 *)(self + 0x2BC) = cnt;
                if (cnt > 6) {
                    *(s32 *)(self + 0x2BC) = 6;
                }
                if (*(s32 *)(self + 0x2BC) > 0) {
                    u8 *name;
                    args[n++] = func_00381FF0(0x1608);
                    name = d + 4;
                    args[n++] = sep;
                    if (name != 0) {
                        func_00120048(buf, D_L39_00247C40, name);
                    }
                    args[n++] = buf;
                    args[n++] = p0->items[0];
                }
            }
            {
                u8 *o = *(u8 **)(self + 0x114);
                (*(void (**)(void *, s32, void **))(*(u8 **)(o + 0x60) + 0x6C))(o, n, args);
            }
            {
                u8 *o = *(u8 **)(self + 0x114);
                (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x20))(o, 2, 0);
            }
        }
    }
}
/* localdecomp:end func_L39_0068DDC8 */

/* localdecomp:start func_L39_0068E0E8 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern void func_L39_006DCAD0(s32, s32);

/* from rac4-decomp's func_L00_00708980 */
void func_L39_0068E0E8(void) {
    func_L39_006DCAD0(D_L39_0024D760[0x50 / 4], 0);
}
/* localdecomp:end func_L39_0068E0E8 */

/* localdecomp:start func_L39_0068E110 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern s32 func_L39_006DE180(s32);
extern s32 func_L01_003A4720(s32);

void func_L39_0068E110(void) {
    func_L39_006DE180(D_L39_0024D760[0x54 / 4]);
    func_L01_003A4720(D_L39_0024D760[0x30 / 4]);
}
/* localdecomp:end func_L39_0068E110 */

LINKER_REMNANT("asm/levels", func_L39_0068E148);

/* localdecomp:start func_L39_0068E160 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} H_0068E160;

typedef struct {
    H_0068E160 h;
    s32 x48;
    s32 x4C;
    void *help;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    u8 pad68[8];
} B_0068E160;

typedef struct {
    H_0068E160 h;
    u8 pad48[8];
} A_0068E160;

typedef struct {
    H_0068E160 h;
    char str[0xC8];
    s32 x110;
    u8 x114;
    u8 x115;
    u8 x116;
    u8 pad117[9];
} T_0068E160;

typedef struct {
    H_0068E160 h;
    f32 x48;
    f32 x4C;
    f32 x50;
    f32 x54;
    s32 x58;
    s32 x5C;
} C_0068E160;

typedef struct {
    H_0068E160 h;
    s32 x48;
    s32 x4C;
    void *items[20];
    u8 pad[0x1D0 - 0xA0];
} D_0068E160;

extern u8 D_L39_0047C720[];
extern u8 D_L39_00247CA0[];
__asm__(".extern D_L39_00247CA0, 4");
extern f32 D_L39_00247C9C;
__asm__(".extern D_L39_00247C9C, 4");
extern void *func_L39_00688388(void *);
extern void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_L39_00689670(void *, void *);

static __inline__ void lab_0068E160(H_0068E160 *t, s32 text, f32 x, f32 y, f32 w, f32 h) {
    t->type = 0;
    func_L39_0068CD28((u8 *)t, text, x, y, w, h);
}

static __inline__ void B_init_0068E160(B_0068E160 *t, s32 text, void *help, f32 x, f32 y, f32 w, f32 h, s32 n, s32 sel) {
    lab_0068E160(&t->h, text, x, y, w, h);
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

static __inline__ void A_init_0068E160(A_0068E160 *t, s32 text, f32 x, f32 y, f32 w, f32 h) {
    lab_0068E160(&t->h, text, x, y, w, h);
    t->h.type = 1;
}

static __inline__ void T_init_0068E160(T_0068E160 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 n, u8 c0, u8 c1, u8 c2) {
    lab_0068E160(&t->h, text, x, y, w, h);
    t->h.type = 8;
    t->str[0] = 0;
    t->x114 = c0;
    t->x110 = n;
    t->x115 = c1;
    t->x116 = c2;
}

static __inline__ void C_init_0068E160(C_0068E160 *t, s32 text, f32 x, f32 y, f32 w, f32 h, s32 id, s32 col, f32 u0, f32 u1) {
    lab_0068E160(&t->h, text, x, y, w, h);
    t->h.type = 0xC;
    t->x58 = id;
    t->x48 = u0;
    t->x50 = u0;
    t->x4C = u1;
    t->x54 = u1;
    t->x5C = col;
}

static __inline__ void D_init_0068E160(D_0068E160 *t) {
    lab_0068E160(&t->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    t->x48 = 0x2E;
    t->x4C = 0;
    t->h.x = 0;
    t->h.y = 0;
    t->h.w = 1.0f;
    t->h.h = 1.0f;
}

void *func_L39_0068E160(const s32 arg) {
    u8 *self = (u8 *)arg;
    B_0068E160 panel;
    A_0068E160 lab0;
    A_0068E160 lab1;
    A_0068E160 lab2;
    A_0068E160 lab3;
    T_0068E160 txt0;
    T_0068E160 txt1;
    T_0068E160 txt2;
    T_0068E160 txt3;
    C_0068E160 bar0;
    C_0068E160 bar1;
    C_0068E160 bar2;
    C_0068E160 bar3;
    T_0068E160 txt4;
    T_0068E160 txt5;
    T_0068E160 txt6;
    T_0068E160 txt7;
    T_0068E160 txt8;
    T_0068E160 txt9;
    T_0068E160 txt10;
    D_0068E160 list;
    f32 y;
    f32 ly;
    f32 tx = 0.475f;
    f32 tw = 0.41f;
    f32 bh = 0.04f;
    f32 zero = 0.0f;

    func_L39_00688388(self);
    *(u8 **)(self + 0x60) = D_L39_0047C720;
    *(u8 **)(self + 0x2A4) = self + 0x3BC;
    B_init_0068E160(&panel, (s32)D_L39_00247CA0, func_00381FF0(0x1328), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    ly = D_L39_00247C9C;
    A_init_0068E160(&lab0, (s32)func_00381FF0(0xF90), 0.687f, ly, 1.0f, 1.0f);
    ly += 0.05f;
    A_init_0068E160(&lab1, (s32)func_00381FF0(0x10ED), 0.687f, ly, 1.0f, 1.0f);
    ly += 0.05f;
    A_init_0068E160(&lab2, (s32)func_00381FF0(0xFC1), 0.687f, ly, 1.0f, 1.0f);
    A_init_0068E160(&lab3, (s32)func_00381FF0(0xFC2), 0.27f, 0.185f, 1.0f, 1.0f);
    y = 0.182f;
    T_init_0068E160(&txt0, (s32)func_00381FF0(0xF8A), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt1, (s32)func_00381FF0(0x10FC), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt2, (s32)func_00381FF0(0x1322), 0.48f, y, 0.39f, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt3, (s32)func_00381FF0(0x1101), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    C_init_0068E160(&bar0, (s32)D_L39_00247CA0, 0.877f, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar1, (s32)D_L39_00247CA0, 0.877f - bh, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar2, (s32)D_L39_00247CA0, 0.877f - 2 * bh, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar3, (s32)D_L39_00247CA0, 0.877f - 3 * bh, y, 0.03f, bh, 0xED26, 0x706EC8FF, zero, 1.0f);
    T_init_0068E160(&txt4, (s32)func_00381FF0(0x160B), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt5, (s32)func_00381FF0(0x12A4), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt6, (s32)func_00381FF0(0x1334), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt7, (s32)func_00381FF0(0x1335), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt8, (s32)func_00381FF0(0x1336), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt9, (s32)func_00381FF0(0x1337), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt10, (s32)func_00381FF0(0x133E), tx, y, tw, 1.0f, 0x20, 0, 0, 0);
    D_init_0068E160(&list);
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
    func_L39_00689670(self, &list);
    return self;
}
/* localdecomp:end func_L39_0068E160 */

LINKER_REMNANT("asm/levels", func_L39_0068E9E8);

/* localdecomp:start func_L39_0068E9F0 */
extern u8 D_L39_0047C720[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0068E9F0(void *object, s32 flags)
{
    *(void **)((u8 *)object + 96) = D_L39_0047C720;
    func_L39_00688400(object, flags);
}
/* localdecomp:end func_L39_0068E9F0 */
