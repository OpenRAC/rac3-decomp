#include "common.h"

/* localdecomp:start func_L39_00691900 */
/*
 * mp_buddies_panel_update: Fills the details panel of the highlighted buddy on the BUDDIES
 * screen (screen 4, vtable D_L39_0047C820), like mp_player_panel_update (func_L39_0068FA80)
 * does for the IGNORE LIST screen: name, clan, ranks and statistics, and the status title and
 * description lines (texts 0xFAE with 0xFAC, 0xFAD, 0xF76, 0xFAF or 0xFB1, and 0x12C6 when the
 * player is not found).
 */
typedef struct VT_00691900 {
    u8 pad0[0x1C];
    void (*setVisible)(void *, s32, s32);
    u8 pad20[0x24];
    void (*setScale)(void *, s32, f32, f32);
    u8 pad48[0x44];
    s32 (*getSel)(void *);
    u8 pad90[0x28];
    void (*setText)(void *, void *);
} VT_00691900;

typedef struct Obj_00691900 {
    u8 pad[0x60];
    VT_00691900 *vt;
} Obj_00691900;

typedef struct Info_00691900 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad[0x190 - 0x34];
} Info_00691900;

typedef struct Stats_00691900 {
    f32 a[4];
    f32 b[4];
    u8 rest[0x14];
} Stats_00691900;


extern u8 *D_L39_0024D760;
extern char D_L39_00247D70[];
extern s32 func_L39_006D6E50(void *, s32, s32, void *);
extern u8 *func_L39_006D31B8(void *, s32, s32);
extern void *func_00381FF0(s32);
extern u8 *func_L39_006D6CF8(void *, s32, s32, s32);
extern void func_00120048(char *, char *, ...);
extern u8 *func_L39_006D98C8(void *, s32);
extern u8 *func_L39_006D9328(void *, s32);
extern s32 func_L39_006DF598(f32, f32);

typedef struct Self_00691900 {
    u8 pad[0x2B4];
    s32 ids[1];
} Self_00691900;

void func_L39_00691900(u8 *menu) {
    Info_00691900 info;
    char text[0x100];
    Stats_00691900 ratings;
    Obj_00691900 *unused_widget;
    u8 *mp_state;
    void *ladder;
    void *lookup_service;
    u8 *record;
    u8 *location;
    u8 *account_info;
    s32 row;
    s32 account_id;
    s32 mode;
    s32 icon_count;
    s32 i;
    f32 *rating;
    f32 *deviation;

    if (*(s32 *)(menu + 0x2B0) == 0) {
        return;
    }

    row = (*(Obj_00691900 **)(menu + 0x110))->vt->getSel(*(Obj_00691900 **)(menu + 0x110));
    if (row == -1) {
        return;
    }
    account_id = ((Self_00691900 *)menu)->ids[row];
    *(s32 *)(menu + 0x27C0) = account_id;
    if (account_id == *(s32 *)(menu + 0x27C4)) {
        return;
    }
    mp_state = D_L39_0024D760;
    ladder = *(void **)(mp_state + 0x44);
    *(s32 *)(menu + 0x27C4) = account_id;
    if (!func_L39_006D6E50(ladder, account_id, 0, &info)) {
        return;
    }
    record = 0;
    if (info.f30 >= 0) {
        record = func_L39_006D31B8(*(void **)(mp_state + 0x38), *(s32 *)(menu + 0x27C0), info.f30);
    }
    if (record) {
                (*(Obj_00691900 **)(menu + 0x12C))->vt->setText(*(Obj_00691900 **)(menu + 0x12C), record + 0x20);
    } else {
                (*(Obj_00691900 **)(menu + 0x12C))->vt->setText(*(Obj_00691900 **)(menu + 0x12C), func_00381FF0(0x12C6));
    }
        (*(Obj_00691900 **)(menu + 0x12C))->vt->setScale(*(Obj_00691900 **)(menu + 0x12C), 1, 1.0f, 0.0f);

    record = func_L39_006D6CF8(ladder, *(s32 *)(menu + 0x27C0), 1, 0);
    if (record) {
        func_00120048(text, D_L39_00247D70, *(s32 *)(record + 0x1C));
    } else {
        text[0] = 0;
    }
    mode = 0;
        (*(Obj_00691900 **)(menu + 0x130))->vt->setText(*(Obj_00691900 **)(menu + 0x130), text);
    func_00120048(text, D_L39_00247D70, info.f8);
        (*(Obj_00691900 **)(menu + 0x13C))->vt->setText(*(Obj_00691900 **)(menu + 0x13C), text);
    func_00120048(text, D_L39_00247D70, info.fC);
        (*(Obj_00691900 **)(menu + 0x140))->vt->setText(*(Obj_00691900 **)(menu + 0x140), text);
    func_00120048(text, D_L39_00247D70, info.f14);
        (*(Obj_00691900 **)(menu + 0x144))->vt->setText(*(Obj_00691900 **)(menu + 0x144), text);
    func_00120048(text, D_L39_00247D70, info.f18);
        (*(Obj_00691900 **)(menu + 0x148))->vt->setText(*(Obj_00691900 **)(menu + 0x148), text);
    func_00120048(text, D_L39_00247D70, info.f28);
        (*(Obj_00691900 **)(menu + 0x14C))->vt->setText(*(Obj_00691900 **)(menu + 0x14C), text);
    func_00120048(text, D_L39_00247D70, info.f2C);
        (*(Obj_00691900 **)(menu + 0x138))->vt->setText(*(Obj_00691900 **)(menu + 0x138), text);

    lookup_service = *(void **)(mp_state + 0x48);
    location = func_L39_006D98C8(lookup_service, *(s32 *)(menu + 0x27C0));
    account_info = func_L39_006D9328(lookup_service, *(s32 *)(menu + 0x27C0));
    if (location) {
        if (*(s32 *)(location + 0x40) == 0) {
            mode = 3;
        } else if (*(s32 *)(location + 0x40) == 1) {
            mode = 2;
        } else {
            mode = 0;
        }
    } else if (account_info) {
        mode = *(s32 *)(account_info + 0x40);
    }
    if (account_info) {
        ratings = *(Stats_00691900 *)(account_info + 0x48);
        icon_count = 1;
        deviation = ratings.b;
        rating = ratings.a;
        for (i = 3; i >= 0; i--) {
            if (0.0f < *rating) {
                icon_count = (func_L39_006DF598(*rating, *deviation) < icon_count) ? icon_count : func_L39_006DF598(*rating, *deviation);
            }
            deviation++;
            rating++;
        }
        (*(Obj_00691900 **)(menu + 0x150))->vt->setVisible(*(Obj_00691900 **)(menu + 0x150), icon_count > 0, 0);
                (*(Obj_00691900 **)(menu + 0x154))->vt->setVisible(*(Obj_00691900 **)(menu + 0x154), icon_count >= 2, 0);
                (*(Obj_00691900 **)(menu + 0x158))->vt->setVisible(*(Obj_00691900 **)(menu + 0x158), icon_count >= 3, 0);
                (*(Obj_00691900 **)(menu + 0x15C))->vt->setVisible(*(Obj_00691900 **)(menu + 0x15C), icon_count >= 4, 0);
    }

    if (**(s32 **)(D_L39_0024D760 + 0x30) == *(s32 *)(menu + 0x27C0)) {
                (*(Obj_00691900 **)(menu + 0x124))->vt->setText(*(Obj_00691900 **)(menu + 0x124), func_00381FF0(0xFAE));
                (*(Obj_00691900 **)(menu + 0x128))->vt->setText(*(Obj_00691900 **)(menu + 0x128), func_00381FF0(0xFAC));
    } else if (mode == 0) {
                (*(Obj_00691900 **)(menu + 0x124))->vt->setText(*(Obj_00691900 **)(menu + 0x124), func_00381FF0(0xFAD));
                (*(Obj_00691900 **)(menu + 0x128))->vt->setText(*(Obj_00691900 **)(menu + 0x128), func_00381FF0(0xFAD));
    } else if (mode == 1) {
                (*(Obj_00691900 **)(menu + 0x124))->vt->setText(*(Obj_00691900 **)(menu + 0x124), func_00381FF0(0xFAE));
                (*(Obj_00691900 **)(menu + 0x128))->vt->setText(*(Obj_00691900 **)(menu + 0x128), func_00381FF0(0xF76));
    } else if (mode == 2) {
                (*(Obj_00691900 **)(menu + 0x124))->vt->setText(*(Obj_00691900 **)(menu + 0x124), func_00381FF0(0xFAE));
                (*(Obj_00691900 **)(menu + 0x128))->vt->setText(*(Obj_00691900 **)(menu + 0x128), func_00381FF0(0xFAF));
    } else if (mode == 3) {
                (*(Obj_00691900 **)(menu + 0x124))->vt->setText(*(Obj_00691900 **)(menu + 0x124), func_00381FF0(0xFAE));
                (*(Obj_00691900 **)(menu + 0x128))->vt->setText(*(Obj_00691900 **)(menu + 0x128), func_00381FF0(0xFB1));
    }
}
/* localdecomp:end func_L39_00691900 */

LINKER_REMNANT("asm/levels", func_L39_00691E48);

/* localdecomp:start func_L39_00691E60 */
/*
 * mp_challenges_screen_init: Constructor of the CHALLENGES screen (screen 5, vtable
 * D_L39_0047C968). Runs the menu base constructor, sets the vtable and arena and builds its
 * items (panels and the text rows for the challenge lists: texts 0x1001 to 0x1003, 0x1021 to
 * 0x1023, 0xFCA and 0xFDA) into widgets through mp_menu_build_items.
 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} H_00691E60;

typedef struct {
    H_00691E60 h;
    s32 x48;
    s32 x4C;
    void *help;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    u8 pad68[8];
} B_00691E60;

typedef struct {
    H_00691E60 h;
    char str[0xC8];
    s32 x110;
    u8 x114;
    u8 x115;
    u8 x116;
    u8 pad117[9];
} T_00691E60;

typedef struct {
    H_00691E60 h;
    u8 pad48[8];
} A_00691E60;


typedef struct {
    H_00691E60 h;
    s32 x48;
    s32 x4C;
    void *items[5];
    u8 pad64[0x1D0 - 0x64];
} D_00691E60;

extern u8 D_L39_0047C968[];
extern char D_00247DD0[];
extern void *func_L39_00688388(void *);
extern void *func_00381FF0(s32);
extern void func_L39_0068CD28(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_00120D28(char *, char *, s32);
extern void func_L39_00689670(void *, void *);

/* Constructs a menu item of type 0 with its text and rectangle (func_L39_0068CD28). */
static __inline__ void lab_00691E60(H_00691E60 *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
}

/* Constructs a list box item (type 5) with its help text and number of visible rows, with no row
   highlighted. */
static __inline__ void B_init_00691E60(B_00691E60 *item, void *text, void *help, f32 x, f32 y, f32 width, f32 height, s32 visible_rows) {
    lab_00691E60(&item->h, text, x, y, width, height);
    item->help = help;
    item->h.type = 5;
    item->x48 = 0;
    item->x4C = 0;
    item->x54 = visible_rows;
    item->x58 = 0;
    item->x5C = 0;
    item->x60 = -1;
    item->x64 = 0;
}

/* Constructs a text field item (type 8) with its starting text (at most 0xC7 characters, empty
   when src is 0), character limit and three flag bytes. */
static __inline__ void T_init_00691E60(T_00691E60 *item, void *text, f32 x, f32 y, f32 width, f32 height, char *initial_text, s32 max_chars, u8 flag0, u8 flag1, u8 flag2) {
    lab_00691E60(&item->h, text, x, y, width, height);
    item->h.type = 8;
    if (initial_text == 0) {
        item->str[0] = 0;
    } else {
        func_00120D28(item->str, initial_text, 0xC7);
        item->str[0xC7] = 0;
    }
    item->x114 = flag0;
    item->x110 = max_chars;
    item->x115 = flag1;
    item->x116 = flag2;
}

/* Constructs a plain label item (type 1). */
static __inline__ void A_init_00691E60(A_00691E60 *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_00691E60(&item->h, text, x, y, width, height);
    item->h.type = 1;
}

/* Constructs the item table: an item of type 0 marked 0x2E, with no entries yet. */
static __inline__ void D_init_00691E60(D_00691E60 *item) {
    lab_00691E60(&item->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->x48 = 0x2E;
    item->x4C = 0;
    item->h.x = 0;
    item->h.y = 0;
    item->h.w = 1.0f;
    item->h.h = 1.0f;
}

void *func_L39_00691E60(s32 menu_address) {
    u8 *menu = (u8 *)menu_address;
    B_00691E60 list_a;
    B_00691E60 list_b;
    B_00691E60 list_c;
    T_00691E60 name_field;
    A_00691E60 send_label;
    D_00691E60 item_table;

    func_L39_00688388(menu);
    *(u8 **)(menu + 0x60) = D_L39_0047C968;
    *(u8 **)(menu + 0x2A4) = menu + 0x169C;

    B_init_00691E60(&list_a, func_00381FF0(0x1001), func_00381FF0(0x1021), 0.155f, 0.2f, 0.76f, 0.2f, 5);
    B_init_00691E60(&list_b, func_00381FF0(0x1002), func_00381FF0(0x1022), 0.09f, 0.4f, 0.825f, 0.2f, 5);
    B_init_00691E60(&list_c, func_00381FF0(0x1003), func_00381FF0(0x1023), 0.14f, 0.6f, 0.775f, 0.2f, 5);
    T_init_00691E60(&name_field, func_00381FF0(0xFCA), 0.2f, 0.8f, 0.6f, 1.0f, D_00247DD0, 16, 0, 0, 0);
    A_init_00691E60(&send_label, func_00381FF0(0xFDA), 0.5f, 0.85f, 1.0f, 1.0f);
    D_init_00691E60(&item_table);
    item_table.items[0] = &list_a;
    item_table.items[1] = &list_b;
    item_table.items[2] = &list_c;
    item_table.items[3] = &name_field;
    item_table.items[4] = &send_label;
    item_table.x4C = 5;
    func_L39_00689670(menu, &item_table);
    return menu;
}
/* localdecomp:end func_L39_00691E60 */

LINKER_REMNANT("asm/levels", func_L39_006921B0);
