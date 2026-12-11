#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern u8 D_001D5B42;
typedef struct { u32 w0; u32 w4; } E_389D18;
typedef struct { s16 ch; s8 adj; u8 end; } K_389D18;
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038EBC8 */
__asm__(".extern D_001D5B40, 1");
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B48, 8");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001DA050, 4");
extern u8 D_001D5B40;
extern u8 D_001D5B41;
extern s32 D_001D5B48[2];
extern s32 *D_001D5B38;
extern s32 *D_001D5B3C;
extern u8 *D_001DA050;
typedef struct { s16 w, h; } FD_0038EBC8;
typedef struct { u8 pad[0x10]; u8 pg[16][2]; u8 pad2[0x10]; u8 fmt[16]; FD_0038EBC8 dim[16]; } T_0038EBC8;
extern T_0038EBC8 *D_001D55C0;
extern E_389D18 *D_001D55C4;
extern u8 *D_001D55C8;
extern void func_0038E2B0(void);
extern s32 func_0038E7A8(u8 *str, s32 len, f32 scale);
extern s32 func_0038E928(u8 *str, s32 len, f32 scale);
extern void func_003A97F8(s32, unsigned long);
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern unsigned long func_0038A0E0(s32, s32, s32, s32, s32);
extern u8 *D_001DA050_0038EBC8;
__asm__(".extern D_001DA050_0038EBC8, 16");
typedef unsigned int U128_0038EBC8 __attribute__((mode(TI)));
extern U128_0038EBC8 D_001D77D0;
extern s32 func_0038BA50(s32, s32, s32, s32, long, long, s32, f32, f32, f32, f32);
extern s32 func_0038BE10(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, long, long, long, s32);

void func_0038EBC8(f32 x, f32 y, f32 sx, f32 sy, unsigned long color, u8 *str, s32 len, s32 align, s32 shadow,
                   unsigned long extra, f32 fa, f32 fb) {
    s32 idx;
    s32 idx2;
    s32 i;
    s32 ok;
    s32 first;
    s32 page;
    s32 count;
    s32 snap;
    s32 cur;
    s32 w;
    s32 h;
    unsigned long tex;
    f32 q;
    f32 qy;
    f32 kern;
    f32 step;
    u8 *pkt;
    E_389D18 *e;

    q = sx * 0.25f;
    qy = sy * 0.25f;
    cur = color;
    snap = 0;
    ok = 1;
    first = 1;
    kern = 0.0f;
    page = -1;
    tex = 0;
    if (sx == 1.0f && sy == 1.0f && D_001D5B40) {
        snap = 1;
    }
    func_0038E2B0();
    func_003A97F8(0x47, 0x33001);
    if (D_001D5B41 == 0) {
        D_001D5B48[0] = color;
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(func_0038E928(str, len, sx) >> 1);
        break;
    case 2:
        x -= (f32)func_0038E928(str, len, sx);
        break;
    case 3:
        y -= (f32)(func_0038E7A8(str, len, sy) >> 1);
        break;
    case 4:
        w = func_0038E928(str, len, sx);
        h = func_0038E7A8(str, len, sy);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = func_0038E928(str, len, sx);
        h = func_0038E7A8(str, len, sy);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)func_0038E7A8(str, len, sy);
        break;
    case 7:
        w = func_0038E928(str, len, sx);
        h = func_0038E7A8(str, len, sy);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = func_0038E928(str, len, sx);
        h = func_0038E7A8(str, len, sy);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    pkt = D_001DA050_0038EBC8;
    count = 0;
    D_001DA050 = pkt + 0x20;
    for (i = 0; ok && i != len; i++) {
        if (str[i] == 0) {
            ok = 0;
        } else if (str[i] >= 8 && str[i] < 16) {
            if (D_001D5B42) {
                cur = (color & 0xFF000000) | (D_001D5B48[str[i] - 8] & 0xFFFFFF);
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((D_001D55C4[0x20].w4 >> 29) + 2) & 0xFC) * q
                + (f32)((D_001D55C4[0x20].w4 >> 23) & 0x3F) * sx;
            kern = 0.0f;
        } else {
            f32 b;
            f32 fw;
            f32 fh;
            f32 yo;
            s32 t;
            s32 r;
            i += func_0038E488(str, i, &idx);
            e = &D_001D55C4[idx];
            if (e->w4 & 0x1F800000) {
                if (idx < 0x20) {
                    s32 a = (u32)cur >> 24;
                    if (a >= 0x41) {
                        color = 0x80C0C0C0;
                    } else if (a > 0x20) {
                        a = (a - 0x20) * 3 + 0x20;
                        color = (a << 24) | 0xC0C0C0;
                    } else {
                        color = (cur & 0xFF000000) | 0xC0C0C0;
                    }
                } else {
                    color = cur;
                }
                if (((u16)e->w0 & 0xF) != page) {
                    T_0038EBC8 *tb;
                    s32 b0;
                    s32 b1;
                    page = (u16)e->w0 & 0xF;
                    tb = D_001D55C0;
                    b0 = tb->pg[page][0];
                    b1 = tb->pg[page][1];
                    tex = func_0038A0E0(D_001D5B38[b0], D_001D5B3C[b1], tb->dim[b0].w, tb->dim[b0].h,
                                        tb->fmt[b0] == 0x14 ? 0x14 : 0x13);
                }
                fw = (f32)((e->w4 >> 23) & 0x3F) * sx;
                fh = (f32)((e->w4 >> 17) & 0x3F) * sy;
                b = (f32)(s32)(((e->w0 >> 25) + 2) & 0xFC) * q;
                step = (kern + (f32)(((e->w4 >> 29) + 2) & 0xFC)) * q + (f32)((e->w4 >> 23) & 0x3F) * sx;
                t = e->w4 >> 9;
                t &= 0xFF;
                if (t < 0x80) {
                    yo = (f32)t * qy;
                } else {
                    yo = ((f32)t - 256.0f) * qy;
                }
                if (first == 0) {
                    x -= b;
                } else {
                    first = 0;
                }
                if (idx >= 0x21 && shadow) {
                    r = func_0038BE10(x + kern, y + yo, fw, fh, fa, fb, (e->w0 >> 16) & 0x1FF, e->w4 & 0x1FF,
                                      (e->w4 >> 23) & 0x3F, (e->w4 >> 17) & 0x3F, color, extra, tex, snap);
                    if (r) {
                        count += 2;
                    }
                } else {
                    r = func_0038BA50((e->w0 >> 16) & 0x1FF, e->w4 & 0x1FF, (e->w4 >> 23) & 0x3F, (e->w4 >> 17) & 0x3F,
                                      color, tex, snap, x + kern, y + yo,
                                      fw, fh);
                    if (r) {
                        count += 1;
                    }
                }
                x += step;
                kern = 0.0f;
                if ((e->w0 & 0xFFF0) && i != len) {
                    func_0038E488(str, i + 1, &idx2);
                    if (idx2 != 0) {
                        K_389D18 *k = (K_389D18 *)(D_001D55C8 + ((e->w0 >> 2) & 0x3FFC));
                        if (k != 0) {
                            s32 j;
                            for (j = 0; k[j].end == 0; j++) {
                                if (k[j].ch == idx2) { r = k[j].adj; goto done; }
                            }
                        }
                        r = 0;
                    done:
                        kern = (f32)r;
                        kern = kern * q;
                    }
                }
            }
        }
    }
    if (count != 0) {
        u32 n = count * 6 + 1;
        ((u32 *)pkt)[1] = 0;
        ((u32 *)pkt)[2] = 0;
        ((u32 *)pkt)[0] = n | 0x10000000;
        ((u32 *)pkt)[3] = n | 0x50000000;
        *(U128_0038EBC8 *)(pkt + 0x10) = D_001D77D0;
        ((u32 *)pkt)[4] = count | 0x8000;
        func_003A97F8(8, 5);
    } else {
        D_001DA050_0038EBC8 -= 0x20;
    }
}
/* localdecomp:end func_0038EBC8 */

/* localdecomp:start func_0038F458 */
typedef struct { s32 c[4]; } C4_0038F458;
typedef int Q_0038F458 __attribute__((mode(TI)));
extern u8 *D_001DA050_0038F458;
__asm__(".extern D_001DA050_0038F458, 16");
extern u8 D_001D77E0[];
extern s32 func_0038BC30(f32, f32, f32, f32, s32, s32, s32, s32, void *, unsigned long, s32);

void func_0038F458(unsigned long *colors, u8 *str, s32 len, s32 align, s32 shadow, unsigned long shcol,
                   f32 x, f32 y, f32 scale, f32 scale2, f32 sdx, f32 sdy) {
    C4_0038F458 cur;
    C4_0038F458 base;
    unsigned long shcols[4];
    s32 idx;
    s32 idx2;
    s32 ok;
    s32 first;
    s32 page;
    unsigned long tex;
    s32 mode;
    s32 w, h;
    s32 i;
    s32 n;
    u8 *p;
    E_389D18 *g;
    f32 q, q2;
    f32 kern;
    f32 gw, gh, adv, lead, yoff, dx, dy;

    mode = 0;
    q = scale * 0.25f;
    q2 = scale2 * 0.25f;
    base.c[0] = colors[0];
    base.c[1] = colors[1];
    base.c[2] = colors[2];
    base.c[3] = colors[3];
    cur = base;
    ok = 1;
    first = 1;
    kern = 0.0f;
    page = -1;
    tex = 0;
    shcols[0] = shcol;
    shcols[1] = shcol;
    shcols[2] = shcol;
    shcols[3] = shcol;
    if (scale == 1.0f && scale2 == 1.0f) {
        if (D_001D5B40 != 0) {
            mode = 1;
        } else {
            mode = 0;
        }
    }
    func_0038E2B0();
    func_003A97F8(0x47, 0x33001);
    if (D_001D5B41 == 0) {
        D_001D5B48[0] = colors[0];
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(func_0038E928(str, len, scale) >> 1);
        break;
    case 2:
        x -= (f32)func_0038E928(str, len, scale);
        break;
    case 3:
        y -= (f32)(func_0038E7A8(str, len, scale2) >> 1);
        break;
    case 4:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale2);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale2);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)func_0038E7A8(str, len, scale2);
        break;
    case 7:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale2);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale2);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    p = D_001DA050_0038F458;
    n = 0;
    D_001DA050 = p + 0x20;
    for (i = 0; ok && i != len; i++) {

        if (str[i] == 0) {
            ok = 0;
        } else if (str[i] >= 8 && str[i] <= 15) {
            if (D_001D5B42 != 0) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    cur.c[k] = (s32)(colors[k] & 0xFF000000) | (D_001D5B48[str[i] - 8] & 0xFFFFFF);
                }
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((D_001D55C4[0x20].w4 >> 29) + 2) & 0xFC) * q +
                 (f32)((D_001D55C4[0x20].w4 >> 23) & 0x3F) * scale;
            kern = 0.0f;
        } else {
            i += func_0038E488(str, i, &idx);
            g = &D_001D55C4[idx];
            if (g->w4 & 0x1F800000) {
                s32 k;

                if (idx < 0x20) {
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        s32 a = (u32)cur.c[k] >> 24;

                        if (a >= 0x41) {
                            colors[k] = 0x80C0C0C0;
                        } else if (a >= 0x21) {
                            a = (a - 0x20) * 3 + 0x20;
                            colors[k] = (s32)((a << 24) | 0xC0C0C0);
                        } else {
                            colors[k] = (u32)((cur.c[k] & 0xFF000000) | 0xC0C0C0);
                        }
                    }
                } else {
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        colors[k] = cur.c[k];
                    }
                }
                if ((*(u16 *)g & 0xF) != page) {
                    T_0038EBC8 *font = D_001D55C0;
                    s32 a, b;

                    page = *(u16 *)g & 0xF;
                    a = font->pg[page][0];
                    b = font->pg[page][1];
                    tex = func_0038A0E0(D_001D5B38[a], D_001D5B3C[b], font->dim[a].w, font->dim[a].h,
                                        font->fmt[a] == 0x14 ? 0x14 : 0x13);
                }
                gw = (f32)((g->w4 >> 23) & 0x3F) * scale;
                gh = (f32)((g->w4 >> 17) & 0x3F) * scale2;
                lead = (f32)(s32)(((g->w0 >> 25) + 2) & 0xFC) * q;
                adv = (kern + (f32)(((g->w4 >> 29) + 2) & 0xFC)) * q + (f32)((g->w4 >> 23) & 0x3F) * scale;
                {
                    s32 yo = g->w4 >> 9;

                    yo &= 0xFF;

                    if (yo < 0x80) {
                        yoff = (f32)yo * q2;
                    } else {
                        yoff = ((f32)yo - 256.0f) * q2;
                    }
                }
                if (first == 0) {
                    x -= lead;
                } else {
                    first = 0;
                }
                dx = x + kern;
                dy = y + yoff;
                if (idx >= 0x21 && shadow != 0) {
                    if (func_0038BC30(dx + sdx, dy + sdy, gw, gh, ((u16 *)g)[1] & 0x1FF, g->w4 & 0x1FF, (g->w4 >> 23) & 0x3F, (g->w4 >> 17) & 0x3F, shcols, tex, mode)) {
                        n++;
                    }
                }
                x += adv;
                if (func_0038BC30(dx, dy, gw, gh, ((u16 *)g)[1] & 0x1FF, g->w4 & 0x1FF, (g->w4 >> 23) & 0x3F, (g->w4 >> 17) & 0x3F, colors, tex, mode)) {
                    n++;
                }
                kern = 0.0f;
                if ((g->w0 & 0xFFF0) && i != len) {
                    func_0038E488(str, i + 1, &idx2);
                    if (idx2 != 0) {
                        K_389D18 *kk = (K_389D18 *)(D_001D55C8 + ((g->w0 >> 2) & 0x3FFC));
                        s32 r;

                        if (kk != 0) {
                            s32 j;
                            for (j = 0; kk[j].end == 0; j++) {
                                if (kk[j].ch == idx2) {
                                    r = kk[j].adj;
                                    goto done;
                                }
                            }
                        }
                        r = 0;
                    done:
                        kern = (f32)r;
                        kern = kern * q;
                    }
                }
            }
        }
    }
    if (n != 0) {
        *(u32 *)(p + 0x0) = (n * 8 + 1) | 0x10000000;
        *(u32 *)(p + 0x4) = 0;
        *(u32 *)(p + 0x8) = 0;
        *(u32 *)(p + 0xC) = (n * 8 + 1) | 0x50000000;
        *(Q_0038F458 *)(p + 0x10) = *(Q_0038F458 *)D_001D77E0;
        *(u32 *)(p + 0x10) = n | 0x8000;
        func_003A97F8(8, 5);
    } else {
        D_001DA050_0038F458 -= 0x20;
    }
}
/* localdecomp:end func_0038F458 */

/* localdecomp:start func_0038FDC0 */
void func_0038FDC0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    p[4] = e;
    p[5] = f;
    p[8] = g;
    p[9] = h;
    p[6] = 0;
    p[7] = 0;
    p[10] = 0;
    p[11] = 0;
}
/* localdecomp:end func_0038FDC0 */
