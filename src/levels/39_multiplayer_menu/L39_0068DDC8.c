#include "common.h"

/* localdecomp:start func_L39_0068DDC8 */
/*
 * mp_announcements_refresh: Per-frame refresh of the ANNOUNCEMENTS screen (screen 2). It
 * rebuilds the text lines of its list widget (+0x114) only when the announcement data has
 * changed (two change counters, at +0x2AC and +0x2B4). The lines are the announcement entries
 * (skipping those whose text matches D_L39_00247C38, 5 characters), each followed by a
 * separator, then, if the player is in a clan, the clan's message with the heading text 0x1608
 * and the clan name. Up to 64 announcements and 6 clan lines are used. It also acknowledges new
 * announcements (func_L39_006DD860) and clears the clan's news flag (func_L39_006CEA18,
 * func_L39_006D0DD0) once the data is idle.
 */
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

void func_L39_0068DDC8(u8 *menu) {
    void *lines[140];
    u8 heading[0x50];
    u8 *news = (u8 *)D_L39_0024D760[0x54 / 4];
    S_0068DDC8 *news_lines = 0;
    u8 *clan;
    S_0068DDC8 *clan_lines;
    s32 n;
    s32 i;
    s32 kept;
    s32 no_clan;
    s32 cnt;
    u8 *separator = D_L39_00247C30;

    if (*(s32 *)(news + 0x2F94) >= 0) {
        news_lines = &((SS_0068DDC8 *)news)->list[((SS_0068DDC8 *)news)->sel];
    }
    clan = (u8 *)D_L39_0024D760[0x38 / 4];
    clan_lines = 0;
    if (clan[0x3EC] != 0 && *(s32 *)(clan + 0x3F0) >= 0) {
        clan_lines = &((SD_0068DDC8 *)clan)->list[((SD_0068DDC8 *)clan)->sel];
    }
    if (menu[0x2A8] != 0 && news[0x2F89] == 0 && clan[0x3F4] == 0) {
        func_L39_006DD860(news, 1);
        menu[0x2A8] = 0;
    }
    if (menu[0x2B8] != 0 && clan[0x3F4] == 0 && news[0x2F89] == 0) {
        func_L39_006CEA18(clan, 0);
        if (*(s32 *)clan >= 0) {
            func_L39_006D0DD0(clan);
        }
        menu[0x2B8] = 0;
    }
    no_clan = 0;
    if (*(s32 *)clan < 0) {
        no_clan = 1;
    }
    if ((no_clan || clan[0x3F4] == 0) && news[0x2F89] == 0) {
        s32 news_gen = *(s32 *)(news + 0x2F90);
        s32 changed = *(s32 *)(menu + 0x2AC) != news_gen;
        s32 clan_changed = 0;
        if (!no_clan) {
            s32 clan_gen = *(s32 *)(clan + 0x3FC);
            clan_changed = *(s32 *)(menu + 0x2B4) != clan_gen;
        }
        changed |= clan_changed;
        if (changed) {
            n = 0;
            if (news_lines != 0) {
                *(s32 *)(menu + 0x2AC) = news_gen;
                cnt = news_lines->count;
                *(s32 *)(menu + 0x2B0) = cnt;
                if (cnt > 0x40) {
                    *(s32 *)(menu + 0x2B0) = 0x40;
                }
                kept = 0;
                for (i = 0; i < *(s32 *)(menu + 0x2B0); i++) {
                    u8 *name = news_lines->items[i >> 1] + 0x20;
                    if (func_00120B70(name, D_L39_00247C38, 5) != 0) {
                        lines[n++] = name;
                        lines[n++] = separator;
                        kept++;
                    }
                }
                *(s32 *)(menu + 0x2B0) = kept;
            }
            if (*(s32 *)clan >= 0 && clan_lines != 0) {
                *(s32 *)(menu + 0x2B4) = *(s32 *)(clan + 0x3FC);
                cnt = clan_lines->count;
                *(s32 *)(menu + 0x2BC) = cnt;
                if (cnt > 6) {
                    *(s32 *)(menu + 0x2BC) = 6;
                }
                if (*(s32 *)(menu + 0x2BC) > 0) {
                    u8 *name;
                    lines[n++] = func_00381FF0(0x1608);
                    name = clan + 4;
                    lines[n++] = separator;
                    if (name != 0) {
                        func_00120048(heading, D_L39_00247C40, name);
                    }
                    lines[n++] = heading;
                    lines[n++] = clan_lines->items[0];
                }
            }
            {
                u8 *o = *(u8 **)(menu + 0x114);
                (*(void (**)(void *, s32, void **))(*(u8 **)(o + 0x60) + 0x6C))(o, n, lines);
            }
            {
                u8 *o = *(u8 **)(menu + 0x114);
                (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x60) + 0x20))(o, 2, 0);
            }
        }
    }
}
/* localdecomp:end func_L39_0068DDC8 */

/* localdecomp:start func_L39_0068E0E8 */
/*
 * Tells the account service that the announcements were read (func_L39_006DCAD0 with 0 on the
 * state block at +0x50 of the multiplayer state).
 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern void func_L39_006DCAD0(s32, s32);

/* from rac4-decomp's func_L00_00708980 */
void func_L39_0068E0E8(void) {
    func_L39_006DCAD0(D_L39_0024D760[0x50 / 4], 0);
}
/* localdecomp:end func_L39_0068E0E8 */

/* localdecomp:start func_L39_0068E110 */
/*
 * Clears the news record (func_L39_006DE180) and releases the lobby connection state
 * (func_L01_003A4720) of the multiplayer state record. Called when leaving the ANNOUNCEMENTS
 * screen.
 */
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
/*
 * mp_ignore_list_screen_init: Constructor of the IGNORE LIST screen (screen 3, vtable
 * D_L39_0047C720). Runs the menu base constructor, sets the vtable and arena (after the 0x3BC-
 * byte object) and builds twenty items: the list box of ignored names (11 visible rows, help
 * text 0x1328), four labels (texts 0xF90, 0x10ED, 0xFC1 and 0xFC2), eleven text fields for the
 * selected player's details (texts 0xF8A, 0x10FC, 0x1322, 0x1101, 0x160B, 0x12A4 and 0x1334 to
 * 0x133E) and four image bars. They become widgets through mp_menu_build_items.
 */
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

void *func_L39_0068E160(const s32 menu_addr) {
    u8 *menu = (u8 *)menu_addr;
    B_0068E160 list_item;
    A_0068E160 label0;
    A_0068E160 lab1;
    A_0068E160 lab2;
    A_0068E160 lab3;
    T_0068E160 text0;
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
    D_0068E160 item_table;
    f32 y;
    f32 label_y;
    f32 text_x = 0.475f;
    f32 text_width = 0.41f;
    f32 bar_height = 0.04f;
    f32 zero = 0.0f;

    func_L39_00688388(menu);
    *(u8 **)(menu + 0x60) = D_L39_0047C720;
    *(u8 **)(menu + 0x2A4) = menu + 0x3BC;
    B_init_0068E160(&list_item, (s32)D_L39_00247CA0, func_00381FF0(0x1328), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    label_y = D_L39_00247C9C;
    A_init_0068E160(&label0, (s32)func_00381FF0(0xF90), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068E160(&lab1, (s32)func_00381FF0(0x10ED), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068E160(&lab2, (s32)func_00381FF0(0xFC1), 0.687f, label_y, 1.0f, 1.0f);
    A_init_0068E160(&lab3, (s32)func_00381FF0(0xFC2), 0.27f, 0.185f, 1.0f, 1.0f);
    y = 0.182f;
    T_init_0068E160(&text0, (s32)func_00381FF0(0xF8A), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt1, (s32)func_00381FF0(0x10FC), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt2, (s32)func_00381FF0(0x1322), 0.48f, y, 0.39f, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt3, (s32)func_00381FF0(0x1101), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    C_init_0068E160(&bar0, (s32)D_L39_00247CA0, 0.877f, y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar1, (s32)D_L39_00247CA0, 0.877f - bar_height, y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar2, (s32)D_L39_00247CA0, 0.877f - 2 * bar_height, y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar3, (s32)D_L39_00247CA0, 0.877f - 3 * bar_height, y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    T_init_0068E160(&txt4, (s32)func_00381FF0(0x160B), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt5, (s32)func_00381FF0(0x12A4), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt6, (s32)func_00381FF0(0x1334), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt7, (s32)func_00381FF0(0x1335), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt8, (s32)func_00381FF0(0x1336), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt9, (s32)func_00381FF0(0x1337), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    y += 0.047f;
    T_init_0068E160(&txt10, (s32)func_00381FF0(0x133E), text_x, y, text_width, 1.0f, 0x20, 0, 0, 0);
    D_init_0068E160(&item_table);
    item_table.x4C = 20;
    item_table.items[0] = &list_item;
    item_table.items[1] = &label0;
    item_table.items[2] = &lab1;
    item_table.items[3] = &lab2;
    item_table.items[4] = &lab3;
    item_table.items[5] = &text0;
    item_table.items[6] = &txt1;
    item_table.items[7] = &txt2;
    item_table.items[8] = &txt3;
    item_table.items[9] = &txt4;
    item_table.items[10] = &txt5;
    item_table.items[11] = &txt6;
    item_table.items[12] = &txt7;
    item_table.items[13] = &txt8;
    item_table.items[14] = &txt9;
    item_table.items[15] = &txt10;
    item_table.items[16] = &bar0;
    item_table.items[17] = &bar1;
    item_table.items[18] = &bar2;
    item_table.items[19] = &bar3;
    func_L39_00689670(menu, &item_table);
    return menu;
}
/* localdecomp:end func_L39_0068E160 */

LINKER_REMNANT("asm/levels", func_L39_0068E9E8);

/* localdecomp:start func_L39_0068E9F0 */
/*
 * mp_ignore_list_screen_destroy: Destructor of the IGNORE LIST screen (screen 3, vtable
 * D_L39_0047C720): sets its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047C720[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0068E9F0(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047C720;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_0068E9F0 */
