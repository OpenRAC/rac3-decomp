/* functional: high. Written from the PAL assembly. Check it with --target boot_elf (the default frontbin target compares another function). w7c (2026-11-30): 253 LCS-aligned rows / 555 positional, 605 vs 601 words (was 584 positional / 486 aligned): base[4] as an initialiser (retail builds it at sp+0x10 and block-copies it with ldl/ldr), qx before qy, D_001D5B48[2] ($gp), D_001D55C0 section(".data"), the packet pointer loaded through the D_1DA050 alias (retail: lui for the loads and the final -= 0x20, $gp only for the first store), every glyph-size (f32) conversion unsigned (retail has the bltz/srl/or u32 sequence), page and u read as halfwords (retail lhu 0($s0), lhu 2($s0)), the space case reading D_001D55C4[0][0x20] in place. Left: snap in $fp and tex spilled at 0x60 (here the reverse), dy in $f31 and dx spilled (here the reverse), the colour-escape block (retail reloads str[i] and forms &D_001D5B48 with addiu gp), the switch table starts at 0 in retail (sltiu 9; a case 0 label made it worse), the packet header store order. Prototype inferred from register use (a0 colors, a1 str, a2 len, a3 align, t0 shadow, t1 shadow_color, f12-f17 x,y,sx,sy,dx,dy); no matched caller. Uses 38E7A0.c context. */
typedef int Q_0038F458 __attribute__((mode(TI)));
typedef struct { union { u32 w0; struct { u16 lo, hi; } h; } a; u32 w4; } E_0038F458;
typedef struct { s16 ch; s8 adj; u8 end; } K_389D18;
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern s32 D_001D55C8;
extern s32 *D_001D55C4[];
extern u8 D_001D5B42;
extern s32 func_0038E7A8(u8 *str, s32 len, f32 scale);
extern s32 func_0038E928(u8 *str, s32 len, f32 scale);
extern u8 D_001D5B40, D_001D5B41;
extern s32 D_001D5B48[2];
extern s32 *D_001D5B38;
extern s32 *D_001D5B3C;
extern u8 *D_001D55C0 __attribute__((section(".data")));
extern u8 *D_001DA050;
extern u8 *D_1DA050;
__asm__(".extern D_1DA050, 16");
extern Q_0038F458 D_001D77E0;
extern void func_0038E2B0(void);
extern void func_003A97F8(s32, unsigned long);
extern unsigned long func_0038A0E0(s32, s32, s32, s32, s32);
extern s32 func_0038BC30(s32 u, s32 v, s32 w, s32 h, long *c, long t1, s32 flag, f32 x, f32 y, f32 fw, f32 fh);

/* colors: four 64-bit corner colours (RGBAQ), rewritten per glyph like retail does */
void func_0038F458(f32 x, f32 y, f32 sx, f32 sy, long *colors, u8 *str, s32 len, s32 align,
                   s32 shadow, long shadow_color, f32 dx, f32 dy) {
    E_0038F458 *e;
    K_389D18 *k;
    u32 *pkt;
    struct { s32 c[4]; } base = {{ colors[0], colors[1], colors[2], colors[3] }};
    long shade[4];
    unsigned long tex;
    f32 qx, qy, kern, gw, gh, bear, adv, yoff, px, py;
    s32 idx, nx, ok, first, page, snap, i, j, count, r, a, c, v, w, h, rgb;
    u8 *tbl;

    qx = sx * 0.25f;
    qy = sy * 0.25f;
    snap = 0;
    ok = 1;
    first = 1;
    page = -1;
    tex = 0;
    kern = 0.0f;
    shade[0] = shadow_color;
    shade[1] = shadow_color;
    shade[2] = shadow_color;
    shade[3] = shadow_color;
    if (sx == 1.0f && sy == 1.0f) {
        snap = D_001D5B40 != 0;
    }
    func_0038E2B0();
    func_003A97F8(0x47, 0x33001);
    if (D_001D5B41 == 0) D_001D5B48[0] = (s32)colors[0];
    switch (align) {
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

    pkt = (u32 *)D_1DA050;
    count = 0;
    D_001DA050 = (u8 *)pkt + 0x20;
    for (i = 0; ok && i != len; i++) {
        c = str[i];
        if (c == 0) {
            ok = 0;
            continue;
        }
        if ((u32)(c - 8) < 8) {
            /* colour escape 8..15: keep each corner's alpha, take RGB from the palette */
            if (D_001D5B42 != 0) {
                rgb = D_001D5B48[str[i] - 8] & 0xFFFFFF;
                for (j = 0; j < 4; j++)
                    base.c[j] = (s32)(colors[j] & 0xFF000000) | rgb;
            }
            continue;
        }
        if (c == 0x20) {
            bear = (f32)(((((E_0038F458 *)D_001D55C4[0])[0x20].w4 >> 29) + 2) & 0xFC) * qx;
            kern = 0.0f;
            x += bear + (f32)((((E_0038F458 *)D_001D55C4[0])[0x20].w4 >> 23) & 0x3F) * sx;
            continue;
        }
        i += func_0038E488(str, i, &idx);
        e = &((E_0038F458 *)D_001D55C4[0])[idx];
        if ((e->w4 & 0x1F800000) == 0) continue;
        if (idx < 0x20) {
            /* icon glyphs: fixed grey, alpha from the text colour */
            for (j = 0; j < 4; j++) {
                a = (u32)base.c[j] >> 24;
                if (a > 0x40)
                    colors[j] = 0x80C0C0C0UL;
                else if (a <= 0x20)
                    colors[j] = (unsigned long)(u32)(((u32)base.c[j] & 0xFF000000) | 0xC0C0C0);
                else
                    colors[j] = (long)(s32)(((((a - 0x20) * 3) + 0x20) << 24) | 0xC0C0C0);
            }
        } else {
            for (j = 0; j < 4; j++)
                colors[j] = base.c[j];
        }
        if ((s32)(e->a.h.lo & 0xF) != page) {
            s32 b0, b1;
            page = e->a.h.lo & 0xF;
            tbl = D_001D55C0;
            b0 = tbl[0x10 + page * 2];
            b1 = tbl[0x11 + page * 2];
            tex = func_0038A0E0(D_001D5B38[b0], D_001D5B3C[b1], *(s16 *)(tbl + 0x50 + b0 * 4),
                                *(s16 *)(tbl + 0x52 + b0 * 4), tbl[0x40 + b0] == 0x14 ? 0x14 : 0x13);
        }
        gw = (f32)((e->w4 >> 23) & 0x3F) * sx;
        gh = (f32)((e->w4 >> 17) & 0x3F) * sy;
        bear = (f32)(((e->a.w0 >> 25) + 2) & 0xFC) * qx;
        adv = (kern + (f32)(((e->w4 >> 29) + 2) & 0xFC)) * qx + (f32)((e->w4 >> 23) & 0x3F) * sx;
        v = (e->w4 >> 9) & 0xFF;
        if (v < 0x80)
            yoff = (f32)v * qy;
        else
            yoff = ((f32)v - 256.0f) * qy;
        if (first)
            first = 0;
        else
            x -= bear;
        px = x + kern;
        py = y + yoff;
        if (idx >= 0x21 && shadow != 0) {
            r = func_0038BC30(e->a.h.hi & 0x1FF, e->w4 & 0x1FF, (e->w4 >> 23) & 0x3F, (e->w4 >> 17) & 0x3F,
                              shade, tex, snap, px + dx, py + dy, gw, gh);
            if (r) count++;
        }
        x += adv;
        r = func_0038BC30(e->a.h.hi & 0x1FF, e->w4 & 0x1FF, (e->w4 >> 23) & 0x3F, (e->w4 >> 17) & 0x3F,
                          colors, tex, snap, px, py, gw, gh);
        kern = 0.0f;
        if (r) count++;
        if ((e->a.w0 & 0xFFF0) == 0) continue;
        if (i == len) continue;
        func_0038E488(str, i + 1, &nx);
        if (nx == 0) continue;
        k = (K_389D18 *)((u8 *)D_001D55C8 + ((e->a.w0 >> 2) & 0x3FFC));
        r = 0;
        if (k != 0) {
            for (; k->end == 0; k++) {
                if (k->ch == nx) {
                    r = k->adj;
                    break;
                }
            }
        }
        kern = (f32)r * qx;
    }

    if (count != 0) {
        v = count * 8 + 1;
        pkt[3] = v | 0x50000000;
        pkt[0] = v | 0x10000000;
        pkt[1] = 0;
        pkt[2] = 0;
        *(Q_0038F458 *)(pkt + 4) = D_001D77E0;
        pkt[4] = count | 0x8000;
        func_003A97F8(8, 5);
    } else {
        D_1DA050 -= 0x20;
    }
}
