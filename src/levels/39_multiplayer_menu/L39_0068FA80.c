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
    S_0068FA80_Obj *clan_name;
    S_0068FA80_Obj *t130;
    u8 pad134[4];
    S_0068FA80_Obj *t138;
    S_0068FA80_Obj *t13C;
    S_0068FA80_Obj *t140;
    S_0068FA80_Obj *t144;
    S_0068FA80_Obj *t148;
    S_0068FA80_Obj *t14C;
    S_0068FA80_Obj *skill_icons[4];
    u8 pad160[0x150];
    s32 player_count;
    s32 ids[0x40];
    s32 highlighted_id;
    s32 shown_id;
} S_0068FA80_Self;

void func_L39_0068FA80(char *menu) {
    S_0068FA80_Self *state = (S_0068FA80_Self *)menu;
    S_0068FA80_Info info;
    u8 text[0x100];
    S_0068FA80_Ranges ratings;
    char *mp_state;
    s32 row;
    s32 account_id;
    s32 ladder;
    s32 lookup_service;
    s32 clan;
    char *rank_record;
    char *location;
    char *account_info;
    s32 mode;
    s32 icon_count;
    s32 i;
    f32 *rating;
    f32 *deviation;

    if (state->player_count == 0) {
        return;
    }
    row = state->list->vt->getSelected(state->list);
    if (row == -1) {
        return;
    }
    account_id = state->ids[row];
    state->highlighted_id = account_id;
    if (account_id == state->shown_id) {
        return;
    }
    mp_state = (char *)D_L39_0024D760;
    ladder = *(s32 *)(mp_state + 0x44);
    state->shown_id = account_id;
    if (func_L39_006D6E50(ladder, account_id, 0, &info) == 0) {
        return;
    }
    clan = 0;
    if (info.f30 >= 0) {
        clan = func_L39_006D31B8(*(s32 *)(mp_state + 0x38), state->highlighted_id, info.f30);
    }
    if (clan != 0) {
        state->clan_name->vt->setText(state->clan_name, (void *)(clan + 0x20));
    } else {
        state->clan_name->vt->setText(state->clan_name, func_00381FF0(0x12C6));
    }
    state->clan_name->vt->setScale(state->clan_name, 1, 1.0f, 0.0f);

    rank_record = func_L39_006D6CF8(ladder, state->highlighted_id, 1, 0);
    if (rank_record != 0) {
        func_00120048(text, D_L39_00247CD8, *(s32 *)(rank_record + 0x1C));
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

    lookup_service = *(s32 *)(mp_state + 0x48);
    location = func_L39_006D98C8(lookup_service, state->highlighted_id);
    account_info = func_L39_006D9328(lookup_service, state->highlighted_id);
    if (location != 0) {
        if (*(s32 *)(location + 0x40) == 0) {
            mode = 3;
        } else {
            mode = (*(s32 *)(location + 0x40) == 1) ? 2 : 0;
        }
    } else if (account_info != 0) {
        mode = *(s32 *)(account_info + 0x40);
    }
    if (account_info != 0) {
        icon_count = 1;
        ratings = *(S_0068FA80_Ranges *)(account_info + 0x48);
        deviation = ratings.b;
        rating = ratings.a;
        for (i = 3; i >= 0; i--) {
            if (*rating > 0.0f) {
                icon_count = (func_L39_006DF598(*rating, *deviation) < icon_count) ? icon_count : func_L39_006DF598(*rating, *deviation);
            }
            deviation++;
            rating++;
        }
        state->skill_icons[0]->vt->setVisible(state->skill_icons[0], icon_count > 0, 0);
        state->skill_icons[1]->vt->setVisible(state->skill_icons[1], icon_count >= 2, 0);
        state->skill_icons[2]->vt->setVisible(state->skill_icons[2], icon_count >= 3, 0);
        state->skill_icons[3]->vt->setVisible(state->skill_icons[3], icon_count >= 4, 0);
    }

    if (**(s32 **)((char *)D_L39_0024D760 + 0x30) == state->highlighted_id) {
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

/* Constructs a menu item of type 0 with its text and rectangle (func_L39_0068CD28). */
static __inline__ void lab_0068FFD8(H_0068FFD8 *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
}

/* Constructs a list box item (type 5): the number of visible rows, the highlighted row and the
   help text. */
static __inline__ void B_init_0068FFD8(B_0068FFD8 *item, s32 text, void *help, f32 x, f32 y, f32 width, f32 height, s32 visible_rows, s32 selected_row) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->help = help;
    item->h.type = 5;
    item->x48 = 0;
    item->x4C = 0;
    item->x54 = visible_rows;
    item->x58 = 0;
    item->x5C = 0;
    item->x60 = selected_row;
    item->x64 = 0;
}

/* Constructs a plain label item (type 1). */
static __inline__ void A_init_0068FFD8(A_0068FFD8 *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->h.type = 1;
}

/* Constructs an empty text field item (type 8) with its character limit and three flag bytes. */
static __inline__ void T_init_0068FFD8(T_0068FFD8 *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 max_chars, u8 flag0, u8 flag1, u8 flag2) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->h.type = 8;
    item->str[0] = 0;
    item->x114 = flag0;
    item->x110 = max_chars;
    item->x115 = flag1;
    item->x116 = flag2;
}

/* Constructs an image bar item (type 0xC) with its image, color and horizontal range (stored
   twice). */
static __inline__ void C_init_0068FFD8(C_0068FFD8 *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 image_id, s32 color, f32 start, f32 end) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->h.type = 0xC;
    item->x58 = image_id;
    item->x48 = start;
    item->x50 = start;
    item->x4C = end;
    item->x54 = end;
    item->x5C = color;
}

/* Constructs the item table: an item of type 0 marked 0x2E, with no entries yet. */
static __inline__ void D_init_0068FFD8(D_0068FFD8 *item) {
    lab_0068FFD8(&item->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->x48 = 0x2E;
    item->x4C = 0;
    item->h.x = 0;
    item->h.y = 0;
    item->h.w = 1.0f;
    item->h.h = 1.0f;
}

void *func_L39_0068FFD8(const s32 menu_address) {
    u8 *menu = (u8 *)menu_address;
    B_0068FFD8 list_item;
    A_0068FFD8 label0;
    A_0068FFD8 label1;
    A_0068FFD8 label2;
    A_0068FFD8 label3;
    T_0068FFD8 text0;
    T_0068FFD8 text1;
    T_0068FFD8 text2;
    T_0068FFD8 text3;
    C_0068FFD8 bar0;
    C_0068FFD8 bar1;
    C_0068FFD8 bar2;
    C_0068FFD8 bar3;
    T_0068FFD8 text4;
    T_0068FFD8 text5;
    T_0068FFD8 text6;
    T_0068FFD8 text7;
    T_0068FFD8 text8;
    T_0068FFD8 text9;
    T_0068FFD8 text10;
    D_0068FFD8 item_table;
    f32 field_y;
    f32 label_y;
    f32 text_x = 0.475f;
    f32 text_width = 0.41f;
    f32 bar_height = 0.04f;
    f32 zero = 0.0f;

    func_L39_00688388(menu);
    *(u8 **)(menu + 0x60) = D_L39_0047C820;
    *(u8 **)(menu + 0x2A4) = menu + 0x27C8;
    B_init_0068FFD8(&list_item, (s32)D_L39_00247D38, func_00381FF0(0x101A), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    label_y = D_L39_00247D34;
    A_init_0068FFD8(&label0, (s32)func_00381FF0(0xF8E), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068FFD8(&label1, (s32)func_00381FF0(0x10ED), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068FFD8(&label2, (s32)func_00381FF0(0xFC2), 0.687f, label_y, 1.0f, 1.0f);
    A_init_0068FFD8(&label3, (s32)func_00381FF0(0xFC1), 0.27f, 0.185f, 1.0f, 1.0f);
    field_y = 0.182f;
    T_init_0068FFD8(&text0, (s32)func_00381FF0(0xF8A), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text1, (s32)func_00381FF0(0x10FC), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text2, (s32)func_00381FF0(0x1322), 0.48f, field_y, 0.39f, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text3, (s32)func_00381FF0(0x1101), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    C_init_0068FFD8(&bar0, (s32)D_L39_00247D38, 0.877f, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar1, (s32)D_L39_00247D38, 0.877f - bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar2, (s32)D_L39_00247D38, 0.877f - 2 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar3, (s32)D_L39_00247D38, 0.877f - 3 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    T_init_0068FFD8(&text4, (s32)func_00381FF0(0x160B), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text5, (s32)func_00381FF0(0x12A4), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text6, (s32)func_00381FF0(0x1334), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text7, (s32)func_00381FF0(0x1335), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text8, (s32)func_00381FF0(0x1336), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text9, (s32)func_00381FF0(0x1337), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text10, (s32)func_00381FF0(0x133E), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    D_init_0068FFD8(&item_table);
    item_table.x4C = 20;
    item_table.items[0] = &list_item;
    item_table.items[1] = &label0;
    item_table.items[2] = &label1;
    item_table.items[3] = &label2;
    item_table.items[4] = &label3;
    item_table.items[5] = &text0;
    item_table.items[6] = &text1;
    item_table.items[7] = &text2;
    item_table.items[8] = &text3;
    item_table.items[9] = &text4;
    item_table.items[10] = &text5;
    item_table.items[11] = &text6;
    item_table.items[12] = &text7;
    item_table.items[13] = &text8;
    item_table.items[14] = &text9;
    item_table.items[15] = &text10;
    item_table.items[16] = &bar0;
    item_table.items[17] = &bar1;
    item_table.items[18] = &bar2;
    item_table.items[19] = &bar3;
    func_L39_00689670(menu, &item_table);
    return menu;
}
/* localdecomp:end func_L39_0068FFD8 */

LINKER_REMNANT("asm/levels", func_L39_00690860);
