#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profiles_screen_layout.h"

/* localdecomp:start func_L39_0068C718 */
/*
 * mp_profiles_screen_layout: Lays out the PROFILES screen (screen 0) when it opens: places the
 * frame panels and the profile name field and, through the separators (`mp_menu_row_bars_set`), the
 * six profile rows (each with its position, size, flags 0x40 and alignment 3, 3, stepped down
 * by a fixed pitch). It shows the cursor hint only when the player is not signed in (`mp_network_state`
 * +0x174 is 0).
 */
typedef struct MpProfilesLayoutWidget MpProfilesLayoutWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setFlags)(MpProfilesLayoutWidget *, s32, s32);
    u8 pad20[0x8];
    void (*setPos)(MpProfilesLayoutWidget *, f32, f32);
    void (*setSize)(MpProfilesLayoutWidget *, f32, f32);
    u8 pad30[0x10];
    void (*f40)(MpProfilesLayoutWidget *, s32);
    u8 pad44[0x4];
    void (*f48)(MpProfilesLayoutWidget *, s32, s32);
    void (*f4C)(MpProfilesLayoutWidget *, s32, s32);
} MpProfilesLayoutWidgetMethods;
struct MpProfilesLayoutWidget {
    u8 pad0[0x60];
    MpProfilesLayoutWidgetMethods *vt;
};
typedef struct {
    f32 a, b, c, d;
    s32 e;
    s32 pad;
} MpProfilesPanelRect;
typedef struct {
    s32 a;
    f32 b, c, d, e;
    s32 f;
} MpProfilesSeparatorParams;
typedef struct {
    f32 x, row_y, w, h;
    s32 pad;
    f32 step;
} MpProfilesRowLayout;

extern MpProfilesPanelRect mp_profiles_first_panel_rect;
extern f32 mp_profiles_name_field_rect[];
extern MpProfilesPanelRect mp_profiles_second_panel_rect;
extern MpProfilesSeparatorParams mp_profiles_separator_params;
extern MpProfilesRowLayout mp_profiles_row_layout;
extern f32 mp_profiles_cursor_hint_position[];
extern s32 mp_network_state[];
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, s32);
extern void mp_menu_row_bars_set(void *, s32, s32, s32, f32, f32, f32, f32);
extern void mp_menu_status_line_place(void);
extern void mp_menu_status_line_hide(void);

void mp_profiles_screen_layout(void *menu)
{
    MpProfilesLayoutWidget **widgets = (MpProfilesLayoutWidget **)((u8 *)menu + 0x110);
    f32 row_y;
    s32 row;
    s32 next;

    mp_menu_scroll_arrow_set(menu, 0, mp_profiles_first_panel_rect.a, mp_profiles_first_panel_rect.b, mp_profiles_first_panel_rect.c, mp_profiles_first_panel_rect.d, mp_profiles_first_panel_rect.e);
    widgets[0]->vt->setPos(widgets[0], mp_profiles_name_field_rect[0], mp_profiles_name_field_rect[1]);
    widgets[0]->vt->setSize(widgets[0], mp_profiles_name_field_rect[2], mp_profiles_name_field_rect[3]);
    widgets[0]->vt->setFlags(widgets[0], 1, 0);
    mp_menu_scroll_arrow_set(menu, 1, mp_profiles_second_panel_rect.a, mp_profiles_second_panel_rect.b, mp_profiles_second_panel_rect.c, mp_profiles_second_panel_rect.d, mp_profiles_second_panel_rect.e);
    ((void (*)(void *, s32, s32, f32, f32, f32, f32, s32))mp_menu_row_bars_set)(menu, 0, mp_profiles_separator_params.a, mp_profiles_separator_params.b, mp_profiles_separator_params.c, mp_profiles_separator_params.d, mp_profiles_separator_params.e, mp_profiles_separator_params.f);
    row_y = mp_profiles_row_layout.row_y;
    row = 0;
    do {
        next = row + 1;
        (*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2)))->vt->setPos((*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2))), mp_profiles_row_layout.x, row_y);
        (*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2)))->vt->setSize((*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2))), mp_profiles_row_layout.w, mp_profiles_row_layout.h);
        (*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2)))->vt->f40((*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2))), 1);
        (*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2)))->vt->f4C((*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2))), 0x40, 1);
        (*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2)))->vt->f48((*(MpProfilesLayoutWidget **)((u8 *)widgets + (next << 2))), 3, 3);
        row_y += mp_profiles_row_layout.step;
        row = next;
    } while (row < 6);
    if (mp_network_state[0x174 / 4] == 0) {
        ((void (*)(void *, f32, f32))mp_menu_status_line_place)(menu, mp_profiles_cursor_hint_position[0], mp_profiles_cursor_hint_position[1]);
    } else {
        ((void (*)(void *))mp_menu_status_line_hide)(menu);
    }
}
/* localdecomp:end func_L39_0068C718 */

/* localdecomp:start func_L39_0068C918 */
/*
 * mp_profiles_screen_refresh: Per-frame refresh of the PROFILES screen (screen 0). It sets the
 * footer text 0x185C when there is no stored login, runs func_L39_00195010 while the account is
 * not signed in, then fills the six rows from the stored profiles (`mp_player_profiles`, 0x1F0 bytes
 * each): an active profile shows its key text and is selectable, an empty one is greyed. If
 * fewer than six exist the next row becomes the new-profile entry (text 0x10C8, grey
 * 0x80CCCCCC). The highlight is placed on the selected row with an end-piece mode that depends
 * on whether it is the first, the last, or in between.
 */
typedef struct MpProfilesRowWidget MpProfilesRowWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setFlags)(MpProfilesRowWidget *, s32, s32);
    u8 pad20[0x4];
    void (*setText)(MpProfilesRowWidget *, void *);
    u8 pad28[0x8];
    void (*getPos)(MpProfilesRowWidget *, f32 *, f32 *);
    u8 pad34[0x1C];
    void (*setColor)(MpProfilesRowWidget *, u32);
} MpProfilesRowWidgetMethods;
struct MpProfilesRowWidget {
    u8 pad0[0x60];
    MpProfilesRowWidgetMethods *vt;
};
typedef struct {
    u8 pad0[0x1D];
    u8 key[0xCF];
    u8 active;
    u8 pad1[0x1F0 - 0xED];
} MpProfileRecord;
typedef struct {
    u8 pad0[0x8];
    s32 state;
    u8 pad1[0x15C - 0xC];
    s32 f15C;
    u8 pad2[0x4];
    s32 f164;
} MpProfilesCardStateView;
typedef struct {
    u8 pad0[0x8];
    f32 w, h, x, y, a, b;
} MpProfilesHighlightLayout;

extern s32 mp_net_signed_in __attribute__((section(".data")));
extern MpProfilesCardStateView mp_memcard_words;
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");
extern MpProfileRecord mp_player_profiles_0068C918[];
extern u8 D_L39_00247B20_0068C918[];
extern MpProfilesHighlightLayout mp_profiles_highlight_layout;
extern char *text_get(s32);
extern void mp_menu_footer_centre_set(void *, char *, u32, f32, f32);
extern void func_L39_00195010(void);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

typedef struct {
    u8 pad0[0x110];
    MpProfilesRowWidget *objs[7];
    u8 pad12C[0x290 - 0x12C];
    s32 selected;
    u8 pad294[0x334 - 0x294];
    s32 profile_count;
} MpProfilesScreen;

void mp_profiles_screen_refresh(MpProfilesScreen *menu)
{
    u8 name[0x20];
    f32 x, y;
    s32 row;
    s32 selected;
    s32 mode;

    if (mp_net_signed_in == 0) {
        mp_menu_footer_centre_set(menu, text_get(0x185C), 0x706EC8FF, 1.0f, 1.0f);
    }
    if (mp_memcard_words.state != 2 || (mp_memcard_words.f15C < 3 && mp_memcard_words.f164 < 0 && card_dialog_state_mp != 1)) {
        func_L39_00195010();
    }
    menu->profile_count = 0;
    for (row = 0; row < 6; row++) {
        if ((&mp_player_profiles_0068C918[row])->active == 1) {
            menu->objs[row + 1]->vt->setFlags(menu->objs[row + 1], 3, 0);
            mp_sprintf(name, D_L39_00247B20_0068C918, mp_player_profiles_0068C918[row].key);
            menu->objs[row + 1]->vt->setText(menu->objs[row + 1], name);
            (menu->profile_count)++;
        } else {
            menu->objs[row + 1]->vt->setFlags(menu->objs[row + 1], 0, 0);
        }
    }
    if (menu->profile_count < 6) {
        menu->objs[menu->profile_count + 1]->vt->setText(menu->objs[menu->profile_count + 1], text_get(0x10C8));
        menu->objs[menu->profile_count + 1]->vt->setFlags(menu->objs[menu->profile_count + 1], 3, 0);
        menu->objs[menu->profile_count + 1]->vt->setColor(menu->objs[menu->profile_count + 1], 0x80CCCCCC);
    }
    mode = 0;
    selected = menu->selected;
    if (menu->profile_count > 0) {
        if (selected == 0) {
            mode = 2;
        } else if (menu->profile_count == selected || selected == 5) {
            mode = 1;
        } else {
            mode = 3;
        }
    }
    menu->objs[selected]->vt->getPos(menu->objs[selected], &x, &y);
    mp_menu_highlight_set(menu, mode, 3, 3, x + mp_profiles_highlight_layout.x, y + mp_profiles_highlight_layout.y,
                      mp_profiles_highlight_layout.w, mp_profiles_highlight_layout.h, mp_profiles_highlight_layout.a, mp_profiles_highlight_layout.b);
}
/* localdecomp:end func_L39_0068C918 */

/* localdecomp:start func_L39_0068CBE8 */
/*
 * mp_profiles_delete: Deletes profile arg1 on the PROFILES screen (screen 0): marks it
 * inactive, compacts the list of six by moving the later profiles up, raises the save flag
 * (D_001D82EC_sda) and, on the PROFILES screen, moves its state machine to 6. Returns 1.
 */
typedef struct {
    u8 pad0[0xEC];
    u8 active;
    u8 pad1[0x1F0 - 0xED];
} S_0068CBE8;

extern S_0068CBE8 mp_player_profiles[];
extern u8 D_001D82EC_sda;
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_001DC3F4_sda;

s32 mp_profiles_delete(void *menu, s32 profile)
{
    s32 i;
    s32 next;
    S_0068CBE8 *slot;
    S_0068CBE8 *next_slot;

    (profile + mp_player_profiles)->active = 0;
    for (i = 0; i < 5; i = next) {
        next = i + 1;
        slot = &mp_player_profiles[i];
        if (slot->active == 0) {
            *slot = (mp_player_profiles + 1)[i];
            next_slot = &mp_player_profiles[next];
            next_slot->active = 0;
        }
    }
    D_001D82EC_sda = 1;
    if (card_dialog_state_mp == 1) {
        D_001DC3F4_sda = 6;
    }
    return 1;
}
/* localdecomp:end func_L39_0068CBE8 */

/* localdecomp:start func_L39_0068CD28 */
/*
 * mp_item_desc_init: Fills the header of a screen item description (the first 0x48 bytes every
 * item kind starts with): the name text (at most 0x33 characters at +4, or empty) and four
 * floats, the item's rectangle (x, y, width, height at +0x38 to +0x44). mp_menu_build_items
 * reads these.
 */
void mp_strncpy(s32, s32, s32);

void mp_menu_item_init(u8 *item, s32 text, f32 x, f32 y, f32 width, f32 height)
{
    if (text != 0) {
        mp_strncpy(item + 4, text, 0x33);
        *(s8 *)(item + 0x37) = 0;
    } else {
        *(s8 *)(item + 4) = 0;
    }
    *(f32 *)(item + 0x38) = x;
    *(f32 *)(item + 0x3C) = y;
    *(f32 *)(item + 0x40) = width;
    *(f32 *)(item + 0x44) = height;
}
/* localdecomp:end func_L39_0068CD28 */
