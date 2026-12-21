#include "common.h"

/* localdecomp:start func_L39_00689F00 */
/*
 * mp_menu_highlight_set: Places the selection highlight of a menu: three elements (a bar and
 * two end pieces). The elements are the screen's own (+0x78, +0x7C, +0x80) when it owns them
 * (+0x29C is set, as popups do), otherwise the shared ones (ids 0x14 to 0x16 of the frame
 * table). The bar goes to (x, y) at size (sx, sy) in colour 0x332299DE. The other two sit half
 * a size smaller above and below it, offset by h, and take a fade from the bar's width. a2 and
 * a3 are the alignment codes for all three. Does nothing before the shared frame is built. The
 * port calls it to draw its own cursor.
 */
extern s32 D_003D2880[];
extern u8 D_001DC30A_sda;
extern f32 D_001DC370_sda;
extern f32 D_001DC374_sda;
extern f32 D_001DC378_sda;
extern f32 D_001DC37C_sda;
extern s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
s32 func_L01_00516470(s32, f32, f32);
s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005169C8(s32, f32);
extern s32 func_0038DBD8(s32, s32, f32);

typedef struct {
    u8 pad0[0x78];
    s32 f78;
    s32 f7C;
    s32 f80;
    u8 pad84[0x29C - 0x84];
    u8 f29C;
    u8 pad29D[3];
    f32 f2A0;
} S_00689F00;

void func_L39_00689F00(S_00689F00 *menu, s32 a1, s32 align_h, s32 align_v, f32 x, f32 y, f32 sx, f32 sy, f32 offset) {
    f32 fade;

    menu->f2A0 = offset;
    if (D_001DC30A_sda == 0) {
        return;
    }
    if (menu->f29C) {
        s32 end_colour;

        func_L01_00516AA0(menu->f78, 1, 1);
        func_L01_00516AA0(menu->f7C, 1, 0);
        func_L01_00516AA0(menu->f80, 1, 0);
        func_L01_00516470(menu->f78, x, y);
        func_L01_00517538(menu->f78, sx, sy);
        func_L01_00516470(menu->f7C, x + D_001DC370_sda, y - menu->f2A0 + D_001DC374_sda);
        func_L01_00516470(menu->f80, x + D_001DC370_sda, y + menu->f2A0 + D_001DC374_sda);
        func_L01_00517538(menu->f7C, 0.5f, 0.5f);
        func_L01_00517538(menu->f80, 0.5f, -0.5f);
        fade = (sx + D_001DC37C_sda) * D_001DC378_sda;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        func_L01_005169C8(menu->f7C, fade);
        func_L01_005169C8(menu->f80, fade);
        end_colour = func_0038DBD8(0x332299DE, 0x2299DE, 0.5f);
        func_L01_005170B8(menu->f7C, end_colour);
        func_L01_005170B8(menu->f78, 0x332299DE);
        func_L01_005170B8(menu->f80, end_colour);
        func_L01_00516C78(menu->f78, align_h, align_v);
        func_L01_00516C78(menu->f7C, align_h, align_v);
        func_L01_00516C78(menu->f80, align_h, align_v);
    } else {
        s32 end_colour;

        func_L01_00516AA0(D_003D2880[0x14], 1, 1);
        func_L01_00516AA0(D_003D2880[0x15], 1, 0);
        func_L01_00516AA0(D_003D2880[0x16], 1, 0);
        func_L01_00516470(D_003D2880[0x14], x, y);
        func_L01_00517538(D_003D2880[0x14], sx, sy);
        func_L01_00516470(D_003D2880[0x15], x + D_001DC370_sda, y - menu->f2A0 + D_001DC374_sda);
        func_L01_00516470(D_003D2880[0x16], x + D_001DC370_sda, y + menu->f2A0 + D_001DC374_sda);
        func_L01_00517538(D_003D2880[0x15], 0.5f, 0.5f);
        func_L01_00517538(D_003D2880[0x16], 0.5f, -0.5f);
        fade = (sx + D_001DC37C_sda) * D_001DC378_sda;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        func_L01_005169C8(D_003D2880[0x15], fade);
        func_L01_005169C8(D_003D2880[0x16], fade);
        end_colour = func_0038DBD8(0x332299DE, 0x2299DE, 0.5f);
        func_L01_005170B8(D_003D2880[0x15], end_colour);
        func_L01_005170B8(D_003D2880[0x14], 0x332299DE);
        func_L01_005170B8(D_003D2880[0x16], end_colour);
        func_L01_00516C78(D_003D2880[0x14], align_h, align_v);
        func_L01_00516C78(D_003D2880[0x15], align_h, align_v);
        func_L01_00516C78(D_003D2880[0x16], align_h, align_v);
    }
}
/* localdecomp:end func_L39_00689F00 */

/* localdecomp:start func_L39_0068A2D0 */
/*
 * mp_menu_highlight_move: Like mp_menu_highlight_set (func_L39_00689F00) but only places the
 * three highlight elements at (x, y) and sets their alignment (a2, a3); it leaves their size
 * and colour alone.
 */
extern s32 D_003D2880[];
extern u8 D_001DC30A_sda;
extern f32 D_001DC370_sda;
extern f32 D_001DC374_sda;
extern s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00516470(s32, f32, f32);

typedef struct {
    u8 pad0[0x78];
    s32 f78;
    s32 f7C;
    s32 f80;
    u8 pad84[0x29C - 0x84];
    u8 f29C;
    u8 pad29D[3];
    f32 f2A0;
} S_0068A2D0;

void func_L39_0068A2D0(S_0068A2D0 *menu, s32 a1, s32 align_h, s32 align_v, f32 x, f32 y) {
    if (D_001DC30A_sda == 0) {
        return;
    }
    if (menu->f29C) {
        func_L01_00516AA0(menu->f78, 1, 1);
        func_L01_00516AA0(menu->f7C, 1, 0);
        func_L01_00516AA0(menu->f80, 1, 0);
        func_L01_00516C78(menu->f78, align_h, align_v);
        func_L01_00516C78(menu->f7C, align_h, align_v);
        func_L01_00516C78(menu->f80, align_h, align_v);
        func_L01_00516470(menu->f78, x, y);
        func_L01_00516470(menu->f7C, x + D_001DC370_sda, y - menu->f2A0 + D_001DC374_sda);
        func_L01_00516470(menu->f80, x + D_001DC370_sda, y + menu->f2A0 + D_001DC374_sda);
    } else {
        func_L01_00516AA0(D_003D2880[0x14], 1, 1);
        func_L01_00516AA0(D_003D2880[0x15], 1, 0);
        func_L01_00516AA0(D_003D2880[0x16], 1, 0);
        func_L01_00516C78(D_003D2880[0x14], align_h, align_v);
        func_L01_00516C78(D_003D2880[0x15], align_h, align_v);
        func_L01_00516C78(D_003D2880[0x16], align_h, align_v);
        func_L01_00516470(D_003D2880[0x14], x, y);
        func_L01_00516470(D_003D2880[0x15], x + D_001DC370_sda, y - menu->f2A0 + D_001DC374_sda);
        func_L01_00516470(D_003D2880[0x16], x + D_001DC370_sda, y + menu->f2A0 + D_001DC374_sda);
    }
}
/* localdecomp:end func_L39_0068A2D0 */

/* localdecomp:start func_L39_0068A4A8 */
/*
 * mp_menu_row_bars_set: Draws a screen's separator lines under its list rows: up to 15 line
 * elements of the group idx (0 to 4 in the shared frame, 0 to 1 in a screen's own table), for
 * count rows starting at (x, y) and spaced dy apart, all in colour a3 with width sx. Elements
 * past count are hidden. The staging room uses it with one line under each player row.
 */
typedef struct {
    s32 v[5];
} S5_0068A4A8;
typedef struct {
    s32 v[2];
} S2_0068A4A8;

typedef struct {
    u8 pad0[0x64];
    s32 f64[30];
    u8 padDC[0x29C - 0xDC];
    u8 f29C;
} S_0068A4A8;

extern s32 D_003D2880[];
extern S5_0068A4A8 D_L39_00247A90;
extern S2_0068A4A8 D_L39_00247AA8 __attribute__((section(".data")));
extern f32 D_001DC31C_sda;
extern s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
s32 func_L01_00516470(s32, f32, f32);
s32 func_L01_00517538(s32, f32, f32);

void func_L39_0068A4A8(S_0068A4A8 *menu, s32 group, s32 rows, s32 colour, f32 x, f32 y, f32 pitch, f32 width) {
    S5_0068A4A8 shared_first = D_L39_00247A90;
    S2_0068A4A8 own_first = D_L39_00247AA8;
    s32 i;
    s32 k;
    f32 row_y = y;

    if (menu->f29C) {
        if (group > 1) {
            group = 1;
        } else if (group < 0) {
            group = 0;
        }
        k = own_first.v[group];
        for (i = 0; i < 15; i++) {
            if (i < rows) {
                func_L01_00516AA0(menu->f64[k + i], 1, 1);
                func_L01_005170B8(menu->f64[k + i], colour);
                func_L01_00516470(menu->f64[k + i], x, row_y);
                func_L01_00517538(menu->f64[k + i], width, D_001DC31C_sda);
            } else {
                func_L01_00516AA0(menu->f64[k + i], 1, 0);
            }
            row_y += pitch;
        }
    } else {
        if (group > 4) {
            group = 4;
        } else if (group < 0) {
            group = 0;
        }
        k = shared_first.v[group];
        for (i = 0; i < 15; i++) {
            if (i < rows) {
                func_L01_00516AA0(D_003D2880[k + i], 1, 1);
                func_L01_005170B8(D_003D2880[k + i], colour);
                func_L01_00516470(D_003D2880[k + i], x, row_y);
                func_L01_00517538(D_003D2880[k + i], width, D_001DC31C_sda);
            } else {
                func_L01_00516AA0(D_003D2880[k + i], 1, 0);
            }
            row_y += pitch;
        }
    }
}
/* localdecomp:end func_L39_0068A4A8 */

/* localdecomp:start func_L39_0068A6D0 */
/*
 * mp_menu_scroll_arrow_set: Shows one of the eight scroll arrows (idx 0 to 7 of the shared
 * frame, or the screen's own at +0xFC) at (x, y) with size (sx, sy) and colour arg2, with the
 * arrow's angle taken from D_001DC314_sda and D_001DC318_sda.
 */
extern s32 D_003D2880[];
extern f32 D_001DC314_sda;
extern f32 D_001DC318_sda;
extern s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
s32 func_L01_00516470(s32, f32, f32);
s32 func_L01_00517538(s32, f32, f32);
s32 func_L01_00516640(s32, f32, f32);

void func_L39_0068A6D0(u8 *menu, s32 arrow, s32 colour, f32 x, f32 y, f32 width, f32 height) {
    s32 p;

    if (arrow > 7) {
        arrow = 7;
    } else if (arrow < 0) {
        arrow = 0;
    }
    p = D_003D2880[arrow + 0x62];
    if (menu[0x29C]) {
        p = *(s32 *)(menu + 0xFC);
    }
    func_L01_00516AA0(p, 1, 1);
    func_L01_005170B8(p, colour);
    func_L01_00516470(p, x, y);
    func_L01_00517538(p, width, height);
    func_L01_00516640(p, D_001DC314_sda, D_001DC318_sda);
}
/* localdecomp:end func_L39_0068A6D0 */

/* localdecomp:start func_L39_0068A7B8 */
/*
 * mp_menu_row_text_set: Shows a pair of text elements (group idx 0 to 3 of the shared frame, or
 * the screen's own two at +0x100) at (x, y), the second dy below. With colour arg2 = 0 it hides
 * them. Each text is scaled by sx.
 */
extern s32 D_003D2880[];
extern f32 D_001DC31C_sda;
extern s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
s32 func_L01_00516470(s32, f32, f32);
s32 func_L01_00517538(s32, f32, f32);

typedef struct {
    u8 pad0[0x100];
    s32 f100[2];
    u8 pad108[0x29C - 0x108];
    u8 f29C;
} S_0068A7B8;

void func_L39_0068A7B8(S_0068A7B8 *menu, s32 group, s32 colour, f32 x, f32 y, f32 pitch, f32 width) {
    s32 i;
    s32 p;
    s32 base;

    if (group >= 4) {
        group = 3;
    } else if (group < 0) {
        group = 0;
    }
    base = 0x6A + group * 2;
    for (i = 0; i < 2; i++) {
        if (menu->f29C) {
            p = menu->f100[i];
        } else {
            p = D_003D2880[base + i];
        }
        if (colour == 0) {
            func_L01_00516AA0(p, 1, 0);
        } else {
            func_L01_00516AA0(p, 1, 1);
            func_L01_005170B8(p, colour);
            func_L01_00516470(p, x, y);
            func_L01_00517538(p, width, D_001DC31C_sda);
            y += pitch;
        }
    }
}
/* localdecomp:end func_L39_0068A7B8 */
