#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00691900 */
/*
 * mp_buddies_panel_update: Fills the details panel of the highlighted buddy on the BUDDIES
 * screen (screen 4, vtable `mp_buddies_screen_vtable`), like mp_player_panel_update (`mp_player_panel_update`)
 * does for the IGNORE LIST screen: name, clan, ranks and statistics, and the status title and
 * description lines (texts 0xFAE with 0xFAC, 0xFAD, 0xF76, 0xFAF or 0xFB1, and 0x12C6 when the
 * player is not found).
 */
typedef struct MpBuddiesPanelWidgetVtable {
    u8 pad0[0x1C];
    void (*setVisible)(void *, s32, s32);
    u8 pad20[0x24];
    void (*setScale)(void *, s32, f32, f32);
    u8 pad48[0x44];
    s32 (*getSel)(void *);
    u8 pad90[0x28];
    void (*setText)(void *, void *);
} MpBuddiesPanelWidgetVtable;

typedef struct MpBuddiesPanelWidget {
    u8 pad[0x60];
    MpBuddiesPanelWidgetVtable *vt;
} MpBuddiesPanelWidget;

typedef struct MpBuddiesPanelCareer {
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
} MpBuddiesPanelCareer;

typedef struct MpBuddiesPanelRatings {
    f32 a[4];
    f32 b[4];
    u8 rest[0x14];
} MpBuddiesPanelRatings;


extern u8 *mp_lobby_context;
extern char mp_buddies_panel_number_format[];
extern s32 mp_ladder_read_stats(void *, s32, s32, void *);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern void *text_get(s32);
extern u8 *mp_ladder_get_position(void *, s32, s32, s32);
extern void mp_sprintf(char *, char *, ...);
extern u8 *mp_player_lookup_find_by_id(void *, s32);
extern u8 *mp_player_lookup_account_info(void *, s32);
extern s32 mp_skill_icon_count(f32, f32);

typedef struct MpBuddiesPanelScreen {
    u8 pad[0x2B4];
    s32 ids[1];
} MpBuddiesPanelScreen;

void mp_buddies_panel_update(u8 *menu) {
    MpBuddiesPanelCareer info;
    char text[0x100];
    MpBuddiesPanelRatings ratings;
    MpBuddiesPanelWidget *unused_widget;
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

    row = (*(MpBuddiesPanelWidget **)(menu + 0x110))->vt->getSel(*(MpBuddiesPanelWidget **)(menu + 0x110));
    if (row == -1) {
        return;
    }
    account_id = ((MpBuddiesPanelScreen *)menu)->ids[row];
    *(s32 *)(menu + 0x27C0) = account_id;
    if (account_id == *(s32 *)(menu + 0x27C4)) {
        return;
    }
    mp_state = mp_lobby_context;
    ladder = *(void **)(mp_state + 0x44);
    *(s32 *)(menu + 0x27C4) = account_id;
    if (!mp_ladder_read_stats(ladder, account_id, 0, &info)) {
        return;
    }
    record = 0;
    if (info.f30 >= 0) {
        record = mp_clan_find_by_id(*(void **)(mp_state + 0x38), *(s32 *)(menu + 0x27C0), info.f30);
    }
    if (record) {
                (*(MpBuddiesPanelWidget **)(menu + 0x12C))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x12C), record + 0x20);
    } else {
                (*(MpBuddiesPanelWidget **)(menu + 0x12C))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x12C), text_get(0x12C6));
    }
        (*(MpBuddiesPanelWidget **)(menu + 0x12C))->vt->setScale(*(MpBuddiesPanelWidget **)(menu + 0x12C), 1, 1.0f, 0.0f);

    record = mp_ladder_get_position(ladder, *(s32 *)(menu + 0x27C0), 1, 0);
    if (record) {
        mp_sprintf(text, mp_buddies_panel_number_format, *(s32 *)(record + 0x1C));
    } else {
        text[0] = 0;
    }
    mode = 0;
        (*(MpBuddiesPanelWidget **)(menu + 0x130))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x130), text);
    mp_sprintf(text, mp_buddies_panel_number_format, info.f8);
        (*(MpBuddiesPanelWidget **)(menu + 0x13C))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x13C), text);
    mp_sprintf(text, mp_buddies_panel_number_format, info.fC);
        (*(MpBuddiesPanelWidget **)(menu + 0x140))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x140), text);
    mp_sprintf(text, mp_buddies_panel_number_format, info.f14);
        (*(MpBuddiesPanelWidget **)(menu + 0x144))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x144), text);
    mp_sprintf(text, mp_buddies_panel_number_format, info.f18);
        (*(MpBuddiesPanelWidget **)(menu + 0x148))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x148), text);
    mp_sprintf(text, mp_buddies_panel_number_format, info.f28);
        (*(MpBuddiesPanelWidget **)(menu + 0x14C))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x14C), text);
    mp_sprintf(text, mp_buddies_panel_number_format, info.f2C);
        (*(MpBuddiesPanelWidget **)(menu + 0x138))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x138), text);

    lookup_service = *(void **)(mp_state + 0x48);
    location = mp_player_lookup_find_by_id(lookup_service, *(s32 *)(menu + 0x27C0));
    account_info = mp_player_lookup_account_info(lookup_service, *(s32 *)(menu + 0x27C0));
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
        ratings = *(MpBuddiesPanelRatings *)(account_info + 0x48);
        icon_count = 1;
        deviation = ratings.b;
        rating = ratings.a;
        for (i = 3; i >= 0; i--) {
            if (0.0f < *rating) {
                icon_count = (mp_skill_icon_count(*rating, *deviation) < icon_count) ? icon_count : mp_skill_icon_count(*rating, *deviation);
            }
            deviation++;
            rating++;
        }
        (*(MpBuddiesPanelWidget **)(menu + 0x150))->vt->setVisible(*(MpBuddiesPanelWidget **)(menu + 0x150), icon_count > 0, 0);
                (*(MpBuddiesPanelWidget **)(menu + 0x154))->vt->setVisible(*(MpBuddiesPanelWidget **)(menu + 0x154), icon_count >= 2, 0);
                (*(MpBuddiesPanelWidget **)(menu + 0x158))->vt->setVisible(*(MpBuddiesPanelWidget **)(menu + 0x158), icon_count >= 3, 0);
                (*(MpBuddiesPanelWidget **)(menu + 0x15C))->vt->setVisible(*(MpBuddiesPanelWidget **)(menu + 0x15C), icon_count >= 4, 0);
    }

    if (**(s32 **)(mp_lobby_context + 0x30) == *(s32 *)(menu + 0x27C0)) {
                (*(MpBuddiesPanelWidget **)(menu + 0x124))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x124), text_get(0xFAE));
                (*(MpBuddiesPanelWidget **)(menu + 0x128))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x128), text_get(0xFAC));
    } else if (mode == 0) {
                (*(MpBuddiesPanelWidget **)(menu + 0x124))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x124), text_get(0xFAD));
                (*(MpBuddiesPanelWidget **)(menu + 0x128))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x128), text_get(0xFAD));
    } else if (mode == 1) {
                (*(MpBuddiesPanelWidget **)(menu + 0x124))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x124), text_get(0xFAE));
                (*(MpBuddiesPanelWidget **)(menu + 0x128))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x128), text_get(0xF76));
    } else if (mode == 2) {
                (*(MpBuddiesPanelWidget **)(menu + 0x124))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x124), text_get(0xFAE));
                (*(MpBuddiesPanelWidget **)(menu + 0x128))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x128), text_get(0xFAF));
    } else if (mode == 3) {
                (*(MpBuddiesPanelWidget **)(menu + 0x124))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x124), text_get(0xFAE));
                (*(MpBuddiesPanelWidget **)(menu + 0x128))->vt->setText(*(MpBuddiesPanelWidget **)(menu + 0x128), text_get(0xFB1));
    }
}
/* localdecomp:end func_L39_00691900 */

LINKER_REMNANT("asm/levels", func_L39_00691E48);

/* localdecomp:start func_L39_00691E60 */
/*
 * mp_challenges_screen_init: Constructor of the CHALLENGES screen (screen 5, vtable
 * `mp_challenges_screen_vtable`). Runs the menu base constructor, sets the vtable and arena and builds its
 * items (panels and the text rows for the challenge lists: texts 0x1001 to 0x1003, 0x1021 to
 * 0x1023, 0xFCA and 0xFDA) into widgets through mp_menu_build_items.
 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} MpChallengesInitItemHeader;

typedef struct {
    MpChallengesInitItemHeader h;
    s32 x48;
    s32 x4C;
    void *help;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    u8 pad68[8];
} MpChallengesInitListBoxItem;

typedef struct {
    MpChallengesInitItemHeader h;
    char str[0xC8];
    s32 x110;
    u8 x114;
    u8 x115;
    u8 x116;
    u8 pad117[9];
} MpChallengesInitTextFieldItem;

typedef struct {
    MpChallengesInitItemHeader h;
    u8 pad48[8];
} MpChallengesInitLabelItem;


typedef struct {
    MpChallengesInitItemHeader h;
    s32 x48;
    s32 x4C;
    void *items[5];
    u8 pad64[0x1D0 - 0x64];
} MpChallengesInitItemTable;

extern u8 mp_challenges_screen_vtable[];
extern char mp_challenges_default_name_text[];
extern void *mp_menu_init(void *);
extern void *text_get(s32);
extern void mp_menu_item_init(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_strncpy(char *, char *, s32);
extern void mp_menu_build_items(void *, void *);

/* Constructs a menu item of type 0 with its text and rectangle (`mp_menu_item_init`). */
static __inline__ void lab_00691E60(MpChallengesInitItemHeader *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* Constructs a list box item (type 5) with its help text and number of visible rows, with no row
   highlighted. */
static __inline__ void B_init_00691E60(MpChallengesInitListBoxItem *item, void *text, void *help, f32 x, f32 y, f32 width, f32 height, s32 visible_rows) {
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
static __inline__ void T_init_00691E60(MpChallengesInitTextFieldItem *item, void *text, f32 x, f32 y, f32 width, f32 height, char *initial_text, s32 max_chars, u8 flag0, u8 flag1, u8 flag2) {
    lab_00691E60(&item->h, text, x, y, width, height);
    item->h.type = 8;
    if (initial_text == 0) {
        item->str[0] = 0;
    } else {
        mp_strncpy(item->str, initial_text, 0xC7);
        item->str[0xC7] = 0;
    }
    item->x114 = flag0;
    item->x110 = max_chars;
    item->x115 = flag1;
    item->x116 = flag2;
}

/* Constructs a plain label item (type 1). */
static __inline__ void A_init_00691E60(MpChallengesInitLabelItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_00691E60(&item->h, text, x, y, width, height);
    item->h.type = 1;
}

/* Constructs the item table: an item of type 0 marked 0x2E, with no entries yet. */
static __inline__ void D_init_00691E60(MpChallengesInitItemTable *item) {
    lab_00691E60(&item->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->x48 = 0x2E;
    item->x4C = 0;
    item->h.x = 0;
    item->h.y = 0;
    item->h.w = 1.0f;
    item->h.h = 1.0f;
}

void *mp_challenges_screen_init(s32 menu_address) {
    u8 *menu = (u8 *)menu_address;
    MpChallengesInitListBoxItem list_a;
    MpChallengesInitListBoxItem list_b;
    MpChallengesInitListBoxItem list_c;
    MpChallengesInitTextFieldItem name_field;
    MpChallengesInitLabelItem send_label;
    MpChallengesInitItemTable item_table;

    mp_menu_init(menu);
    *(u8 **)(menu + 0x60) = mp_challenges_screen_vtable;
    *(u8 **)(menu + 0x2A4) = menu + 0x169C;

    B_init_00691E60(&list_a, text_get(0x1001), text_get(0x1021), 0.155f, 0.2f, 0.76f, 0.2f, 5);
    B_init_00691E60(&list_b, text_get(0x1002), text_get(0x1022), 0.09f, 0.4f, 0.825f, 0.2f, 5);
    B_init_00691E60(&list_c, text_get(0x1003), text_get(0x1023), 0.14f, 0.6f, 0.775f, 0.2f, 5);
    T_init_00691E60(&name_field, text_get(0xFCA), 0.2f, 0.8f, 0.6f, 1.0f, mp_challenges_default_name_text, 16, 0, 0, 0);
    A_init_00691E60(&send_label, text_get(0xFDA), 0.5f, 0.85f, 1.0f, 1.0f);
    D_init_00691E60(&item_table);
    item_table.items[0] = &list_a;
    item_table.items[1] = &list_b;
    item_table.items[2] = &list_c;
    item_table.items[3] = &name_field;
    item_table.items[4] = &send_label;
    item_table.x4C = 5;
    mp_menu_build_items(menu, &item_table);
    return menu;
}
/* localdecomp:end func_L39_00691E60 */

LINKER_REMNANT("asm/levels", func_L39_006921B0);
