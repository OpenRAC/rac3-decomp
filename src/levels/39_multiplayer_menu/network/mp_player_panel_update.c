#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* declared by functions of L39_0068F810.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_0068FA80 */
extern u8 mp_ignore_panel_number_format[];
extern s32 mp_ladder_read_stats(s32, s32, s32, void *);
extern s32 mp_clan_find_by_id(s32, s32, s32);
extern char *mp_ladder_get_position(s32, s32, s32, s32);
extern char *mp_player_lookup_find_by_id(s32, s32);
extern char *mp_player_lookup_account_info(s32, s32);
extern s32 mp_skill_icon_count(f32, f32);
extern char *text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);

typedef struct {
    s32 pad0[2];
    s32 unk_08;
    s32 unk_0C;
    s32 pad10;
    s32 unk_14;
    s32 unk_18;
    s32 pad1C[3];
    s32 unk_28;
    s32 unk_2C;
    s32 clan_id;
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
    S_0068FA80_Obj *unk_130;
    u8 pad134[4];
    S_0068FA80_Obj *unk_138;
    S_0068FA80_Obj *unk_13C;
    S_0068FA80_Obj *unk_140;
    S_0068FA80_Obj *unk_144;
    S_0068FA80_Obj *unk_148;
    S_0068FA80_Obj *unk_14C;
    S_0068FA80_Obj *skill_icons[4];
    u8 pad160[0x150];
    s32 player_count;
    s32 ids[0x40];
    s32 highlighted_id;
    s32 shown_id;
} S_0068FA80_Self;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} MpPlayerPanelUpdateLocation;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} MpPlayerPanelUpdateRankRecord;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 mode;
} MpPlayerPanelUpdateAccountInfo;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} MpPlayerPanelUpdateAccountInfoView;





/*
 * Shows the statistics, clan, rank and state of the selected player. Fills the details panel of
 * the highlighted player of the IGNORE LIST screen (the BUDDIES screen has its own copy,
 * `mp_buddies_panel_update`): looks the player up (`mp_ladder_read_stats`), asks for the online
 * status (`mp_clan_find_by_id`) and writes the player's name, clan, ranks and statistics into the
 * text fields, each formatted with `mp_ignore_panel_number_format`. The title and description
 * lines follow from the status: the texts 0xFAE with 0xFAC, 0xFAD, 0xF76, 0xFAF or 0xFB1, and
 * 0x12C6 when the player cannot be found.
 */
void mp_player_panel_update(char *menu) {
    S_0068FA80_Self *state = (S_0068FA80_Self *)menu;
    S_0068FA80_Info info;
    u8 text[0x100];
    S_0068FA80_Ranges ratings;
    struct MpLobbyContext *mp_state;
    s32 row;
    s32 account_id;
    s32 ladder;
    s32 lookup_service;
    s32 clan;
    MpPlayerPanelUpdateRankRecord *rank_record;
    MpPlayerPanelUpdateLocation *location;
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
    mp_state = mp_lobby_context;
    ladder = (s32)mp_state->ladder;
    state->shown_id = account_id;
    if (mp_ladder_read_stats(ladder, account_id, 0, &info) == 0) {
        return;
    }
    clan = 0;
    if (info.clan_id >= 0) {
        clan = mp_clan_find_by_id((s32)mp_state->clan, state->highlighted_id, info.clan_id);
    }
    if (clan != 0) {
        state->clan_name->vt->setText(state->clan_name, (void *)(clan + 0x20));
    } else {
        state->clan_name->vt->setText(state->clan_name, text_get(0x12C6));
    }
    state->clan_name->vt->setScale(state->clan_name, 1, 1.0f, 0.0f);

    rank_record = mp_ladder_get_position(ladder, state->highlighted_id, 1, 0);
    if (rank_record != 0) {
        mp_sprintf(text, mp_ignore_panel_number_format, rank_record->unk_1C);
    } else {
        text[0] = 0;
    }
    mode = 0;
    state->unk_130->vt->setText(state->unk_130, text);
    mp_sprintf(text, mp_ignore_panel_number_format, info.unk_08);
    state->unk_13C->vt->setText(state->unk_13C, text);
    mp_sprintf(text, mp_ignore_panel_number_format, info.unk_0C);
    state->unk_140->vt->setText(state->unk_140, text);
    mp_sprintf(text, mp_ignore_panel_number_format, info.unk_14);
    state->unk_144->vt->setText(state->unk_144, text);
    mp_sprintf(text, mp_ignore_panel_number_format, info.unk_18);
    state->unk_148->vt->setText(state->unk_148, text);
    mp_sprintf(text, mp_ignore_panel_number_format, info.unk_28);
    state->unk_14C->vt->setText(state->unk_14C, text);
    mp_sprintf(text, mp_ignore_panel_number_format, info.unk_2C);
    state->unk_138->vt->setText(state->unk_138, text);

    lookup_service = (s32)mp_state->accounts;
    location = mp_player_lookup_find_by_id(lookup_service, state->highlighted_id);
    account_info = mp_player_lookup_account_info(lookup_service, state->highlighted_id);
    if (location != 0) {
        if (location->unk_40 == 0) {
            mode = 3;
        } else {
            mode = (location->unk_40 == 1) ? 2 : 0;
        }
    } else if (account_info != 0) {
        mode = ((MpPlayerPanelUpdateAccountInfo *)account_info)->mode;
    }
    if (account_info != 0) {
        icon_count = 1;
        ratings = *(S_0068FA80_Ranges *)&((MpPlayerPanelUpdateAccountInfoView *)account_info)->unk_48;
        deviation = ratings.b;
        rating = ratings.a;
        for (i = 3; i >= 0; i--) {
            if (*rating > 0.0f) {
                icon_count = (mp_skill_icon_count(*rating, *deviation) < icon_count) ? icon_count : mp_skill_icon_count(*rating, *deviation);
            }
            deviation++;
            rating++;
        }
        state->skill_icons[0]->vt->setVisible(state->skill_icons[0], icon_count > 0, 0);
        state->skill_icons[1]->vt->setVisible(state->skill_icons[1], icon_count >= 2, 0);
        state->skill_icons[2]->vt->setVisible(state->skill_icons[2], icon_count >= 3, 0);
        state->skill_icons[3]->vt->setVisible(state->skill_icons[3], icon_count >= 4, 0);
    }

    if (*(s32 *)mp_lobby_context->account == state->highlighted_id) {
        state->title->vt->setText(state->title, text_get(0xFAE));
        state->desc->vt->setText(state->desc, text_get(0xFAC));
    } else if (mode == 0) {
        state->title->vt->setText(state->title, text_get(0xFAD));
        state->desc->vt->setText(state->desc, text_get(0xFAD));
    } else if (mode == 1) {
        state->title->vt->setText(state->title, text_get(0xFAE));
        state->desc->vt->setText(state->desc, text_get(0xF76));
    } else if (mode == 2) {
        state->title->vt->setText(state->title, text_get(0xFAE));
        state->desc->vt->setText(state->desc, text_get(0xFAF));
    } else if (mode == 3) {
        state->title->vt->setText(state->title, text_get(0xFAE));
        state->desc->vt->setText(state->desc, text_get(0xFB1));
    }
}
/* localdecomp:end func_L39_0068FA80 */

LINKER_REMNANT("asm/levels", func_L39_0068FFC8);

/* localdecomp:start func_L39_0068FFD8 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} MpBuddiesInitItemHeader;

typedef struct {
    MpBuddiesInitItemHeader h;
    s32 unk_48;
    s32 unk_4C;
    void *help;
    s32 visible_rows;
    s32 unk_58;
    s32 unk_5C;
    s32 selected_row;
    s32 unk_64;
    u8 pad68[8];
} MpBuddiesInitListBoxItem;

typedef struct {
    MpBuddiesInitItemHeader h;
    u8 pad48[8];
} MpBuddiesInitLabelItem;

typedef struct {
    MpBuddiesInitItemHeader h;
    char str[0xC8];
    s32 max_chars;
    u8 flag;
    u8 flag2;
    u8 flag3;
    u8 pad117[9];
} MpBuddiesInitTextFieldItem;

typedef struct {
    MpBuddiesInitItemHeader h;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    s32 image_id;
    s32 color;
} MpBuddiesInitImageBarItem;

typedef struct {
    MpBuddiesInitItemHeader h;
    s32 unk_48;
    s32 unk_4C;
    void *items[20];
    u8 pad[0x1D0 - 0xA0];
} MpBuddiesInitItemTable;

extern u8 mp_buddies_screen_vtable[];
extern u8 mp_buddies_empty_string[];
__asm__(".extern D_L39_00247D38, 4");
extern f32 mp_buddies_label_top_y;
__asm__(".extern D_L39_00247D34, 4");
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/*
 * Constructs a menu item of type 0 with its text and rectangle (`mp_menu_item_init`). Same layout
 * as the IGNORE LIST screen: a list box of buddies (text 0x101A), four labels, eleven detail text
 * fields and four image bars, built into widgets through mp_menu_build_items.
 */
static __inline__ void lab_0068FFD8(MpBuddiesInitItemHeader *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* Constructs a list box item (type 5): the number of visible rows, the highlighted row and the
   help text. */
static __inline__ void B_init_0068FFD8(MpBuddiesInitListBoxItem *item, s32 text, void *help, f32 x, f32 y, f32 width, f32 height, s32 visible_rows, s32 selected_row) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->help = help;
    item->h.type = 5;
    item->unk_48 = 0;
    item->unk_4C = 0;
    item->visible_rows = visible_rows;
    item->unk_58 = 0;
    item->unk_5C = 0;
    item->selected_row = selected_row;
    item->unk_64 = 0;
}

/* Constructs a plain label item (type 1). */
static __inline__ void A_init_0068FFD8(MpBuddiesInitLabelItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->h.type = 1;
}

/* Constructs an empty text field item (type 8) with its character limit and three flag bytes. */
static __inline__ void T_init_0068FFD8(MpBuddiesInitTextFieldItem *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 max_chars, u8 flag0, u8 flag1, u8 flag2) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->h.type = 8;
    item->str[0] = 0;
    item->flag = flag0;
    item->max_chars = max_chars;
    item->flag2 = flag1;
    item->flag3 = flag2;
}

/* Constructs an image bar item (type 0xC) with its image, color and horizontal range (stored
   twice). */
static __inline__ void C_init_0068FFD8(MpBuddiesInitImageBarItem *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 image_id, s32 color, f32 start, f32 end) {
    lab_0068FFD8(&item->h, text, x, y, width, height);
    item->h.type = 0xC;
    item->image_id = image_id;
    item->unk_48 = start;
    item->unk_50 = start;
    item->unk_4C = end;
    item->unk_54 = end;
    item->color = color;
}

/* Constructs the item table: an item of type 0 marked 0x2E, with no entries yet. */
static __inline__ void D_init_0068FFD8(MpBuddiesInitItemTable *item) {
    lab_0068FFD8(&item->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->unk_48 = 0x2E;
    item->unk_4C = 0;
    item->h.x = 0;
    item->h.y = 0;
    item->h.w = 1.0f;
    item->h.h = 1.0f;
}

/* Builds the buddies screen. */
void *mp_buddies_screen_init(const s32 menu_address) {
    struct MpStatsScreen *menu = menu_address;
    MpBuddiesInitListBoxItem list_item;
    MpBuddiesInitLabelItem label0;
    MpBuddiesInitLabelItem label1;
    MpBuddiesInitLabelItem label2;
    MpBuddiesInitLabelItem label3;
    MpBuddiesInitTextFieldItem text0;
    MpBuddiesInitTextFieldItem text1;
    MpBuddiesInitTextFieldItem text2;
    MpBuddiesInitTextFieldItem text3;
    MpBuddiesInitImageBarItem bar0;
    MpBuddiesInitImageBarItem bar1;
    MpBuddiesInitImageBarItem bar2;
    MpBuddiesInitImageBarItem bar3;
    MpBuddiesInitTextFieldItem text4;
    MpBuddiesInitTextFieldItem text5;
    MpBuddiesInitTextFieldItem text6;
    MpBuddiesInitTextFieldItem text7;
    MpBuddiesInitTextFieldItem text8;
    MpBuddiesInitTextFieldItem text9;
    MpBuddiesInitTextFieldItem text10;
    MpBuddiesInitItemTable item_table;
    f32 field_y;
    f32 label_y;
    f32 text_x = 0.475f;
    f32 text_width = 0.41f;
    f32 bar_height = 0.04f;
    f32 zero = 0.0f;

    mp_menu_init(menu);
    menu->unk_60 = mp_buddies_screen_vtable;
    menu->unk_2A4 = (u8 *)menu + 0x27C8;
    B_init_0068FFD8(&list_item, (s32)mp_buddies_empty_string, text_get(0x101A), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    label_y = mp_buddies_label_top_y;
    A_init_0068FFD8(&label0, (s32)text_get(0xF8E), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068FFD8(&label1, (s32)text_get(0x10ED), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068FFD8(&label2, (s32)text_get(0xFC2), 0.687f, label_y, 1.0f, 1.0f);
    A_init_0068FFD8(&label3, (s32)text_get(0xFC1), 0.27f, 0.185f, 1.0f, 1.0f);
    field_y = 0.182f;
    T_init_0068FFD8(&text0, (s32)text_get(0xF8A), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text1, (s32)text_get(0x10FC), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text2, (s32)text_get(0x1322), 0.48f, field_y, 0.39f, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text3, (s32)text_get(0x1101), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    C_init_0068FFD8(&bar0, (s32)mp_buddies_empty_string, 0.877f, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar1, (s32)mp_buddies_empty_string, 0.877f - bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar2, (s32)mp_buddies_empty_string, 0.877f - 2 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068FFD8(&bar3, (s32)mp_buddies_empty_string, 0.877f - 3 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    T_init_0068FFD8(&text4, (s32)text_get(0x160B), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text5, (s32)text_get(0x12A4), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text6, (s32)text_get(0x1334), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text7, (s32)text_get(0x1335), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text8, (s32)text_get(0x1336), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text9, (s32)text_get(0x1337), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068FFD8(&text10, (s32)text_get(0x133E), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    D_init_0068FFD8(&item_table);
    item_table.unk_4C = 20;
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
    mp_menu_build_items(menu, &item_table);
    return menu;
}
/* localdecomp:end func_L39_0068FFD8 */

LINKER_REMNANT("asm/levels", func_L39_00690860);
