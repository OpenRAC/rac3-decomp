#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_0068DDC8 */
/*
 * mp_announcements_refresh: Per-frame refresh of the ANNOUNCEMENTS screen (screen 2). It
 * rebuilds the text lines of its list widget (+0x114) only when the announcement data has
 * changed (two change counters, at +0x2AC and +0x2B4). The lines are the announcement entries
 * (skipping those whose text matches `mp_announcements_tip_tag`, 5 characters), each followed by a
 * separator, then, if the player is in a clan, the clan's message with the heading text 0x1608
 * and the clan name. Up to 64 announcements and 6 clan lines are used. It also acknowledges new
 * announcements (`mp_news_request`) and clears the clan's news flag (`mp_clan_refresh`,
 * `mp_clan_request_messages`) once the data is idle.
 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern u8 mp_announcements_separator_line[];
extern u8 mp_announcements_tip_tag[];
extern u8 mp_announcements_clan_heading_format[];
extern s32 mp_news_request(u8 *, s32);
extern s32 mp_clan_refresh(u8 *, s32);
extern void mp_clan_request_messages(u8 *);
extern s32 mp_strncmp(u8 *, u8 *, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern u8 *text_get(s32);

typedef struct {
    s32 pad0;
    s32 count;
    u8 **items;
} MpAnnouncementLineList;

typedef struct {
    u8 pad0[0x2F94];
    s32 sel;
    u8 pad2F98[4];
    MpAnnouncementLineList list[1];
} MpAnnouncementsNewsRecord;

typedef struct {
    u8 pad0[0x3F0];
    s32 sel;
    u8 pad3F4[0x10];
    MpAnnouncementLineList list[1];
} MpAnnouncementsClanRecord;

void mp_announcements_refresh(u8 *menu) {
    void *lines[140];
    u8 heading[0x50];
    u8 *news_record = (u8 *)mp_lobby_context[0x54 / 4];
    MpAnnouncementLineList *news_lines = 0;
    u8 *clan;
    MpAnnouncementLineList *clan_lines;
    s32 line_count;
    s32 i;
    s32 shown_count;
    s32 no_clan;
    s32 entry_count;
    u8 *separator = mp_announcements_separator_line;

    if (*(s32 *)(news_record + 0x2F94) >= 0) {
        news_lines = &((MpAnnouncementsNewsRecord *)news_record)->list[((MpAnnouncementsNewsRecord *)news_record)->sel];
    }
    clan = (u8 *)mp_lobby_context[0x38 / 4];
    clan_lines = 0;
    if (clan[0x3EC] != 0 && *(s32 *)(clan + 0x3F0) >= 0) {
        clan_lines = &((MpAnnouncementsClanRecord *)clan)->list[((MpAnnouncementsClanRecord *)clan)->sel];
    }
    if (menu[0x2A8] != 0 && news_record[0x2F89] == 0 && clan[0x3F4] == 0) {
        mp_news_request(news_record, 1);
        menu[0x2A8] = 0;
    }
    if (menu[0x2B8] != 0 && clan[0x3F4] == 0 && news_record[0x2F89] == 0) {
        mp_clan_refresh(clan, 0);
        if (*(s32 *)clan >= 0) {
            mp_clan_request_messages(clan);
        }
        menu[0x2B8] = 0;
    }
    no_clan = 0;
    if (*(s32 *)clan < 0) {
        no_clan = 1;
    }
    if ((no_clan || clan[0x3F4] == 0) && news_record[0x2F89] == 0) {
        s32 news_serial = *(s32 *)(news_record + 0x2F90);
        s32 changed = *(s32 *)(menu + 0x2AC) != news_serial;
        s32 clan_changed = 0;
        if (!no_clan) {
            s32 clan_serial = *(s32 *)(clan + 0x3FC);
            clan_changed = *(s32 *)(menu + 0x2B4) != clan_serial;
        }
        changed |= clan_changed;
        if (changed) {
            line_count = 0;
            if (news_lines != 0) {
                *(s32 *)(menu + 0x2AC) = news_serial;
                entry_count = news_lines->count;
                *(s32 *)(menu + 0x2B0) = entry_count;
                if (entry_count > 0x40) {
                    *(s32 *)(menu + 0x2B0) = 0x40;
                }
                shown_count = 0;
                for (i = 0; i < *(s32 *)(menu + 0x2B0); i++) {
                    u8 *name = news_lines->items[i >> 1] + 0x20;
                    if (mp_strncmp(name, mp_announcements_tip_tag, 5) != 0) {
                        lines[line_count++] = name;
                        lines[line_count++] = separator;
                        shown_count++;
                    }
                }
                *(s32 *)(menu + 0x2B0) = shown_count;
            }
            if (*(s32 *)clan >= 0 && clan_lines != 0) {
                *(s32 *)(menu + 0x2B4) = *(s32 *)(clan + 0x3FC);
                entry_count = clan_lines->count;
                *(s32 *)(menu + 0x2BC) = entry_count;
                if (entry_count > 6) {
                    *(s32 *)(menu + 0x2BC) = 6;
                }
                if (*(s32 *)(menu + 0x2BC) > 0) {
                    u8 *name;
                    lines[line_count++] = text_get(0x1608);
                    name = clan + 4;
                    lines[line_count++] = separator;
                    if (name != 0) {
                        mp_sprintf(heading, mp_announcements_clan_heading_format, name);
                    }
                    lines[line_count++] = heading;
                    lines[line_count++] = clan_lines->items[0];
                }
            }
            {
                u8 *o = *(u8 **)(menu + 0x114);
                (*(void (**)(void *, s32, void **))(*(u8 **)(o + 0x60) + 0x6C))(o, line_count, lines);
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
 * Tells the account service that the announcements were read (`mp_session_close_session` with 0 on the
 * state block at +0x50 of the multiplayer state).
 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern void mp_session_close_session(s32, s32);

/* from rac4-decomp's func_L00_00708980 */
void mp_announcements_mark_read(void) {
    mp_session_close_session(mp_lobby_context[0x50 / 4], 0);
}
/* localdecomp:end func_L39_0068E0E8 */

/* localdecomp:start func_L39_0068E110 */
/*
 * Clears the news record (`mp_news_chat_mode_one`) and releases the lobby connection state
 * (func_L01_003A4720) of the multiplayer state record. Called when leaving the ANNOUNCEMENTS
 * screen.
 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern s32 mp_news_chat_mode_one(s32);
extern s32 func_L01_003A4720(s32);

void mp_announcements_news_release(void) {
    mp_news_chat_mode_one(mp_lobby_context[0x54 / 4]);
    func_L01_003A4720(mp_lobby_context[0x30 / 4]);
}
/* localdecomp:end func_L39_0068E110 */

LINKER_REMNANT("asm/levels", func_L39_0068E148);

/* localdecomp:start func_L39_0068E160 */
/*
 * mp_ignore_list_screen_init: Constructor of the IGNORE LIST screen (screen 3, vtable
 * `mp_ignore_list_screen_vtable`). Runs the menu base constructor, sets the vtable and arena (after the 0x3BC-
 * byte object) and builds twenty items: the list box of ignored names (11 visible rows, help
 * text 0x1328), four labels (texts 0xF90, 0x10ED, 0xFC1 and 0xFC2), eleven text fields for the
 * selected player's details (texts 0xF8A, 0x10FC, 0x1322, 0x1101, 0x160B, 0x12A4 and 0x1334 to
 * 0x133E) and four image bars. They become widgets through mp_menu_build_items.
 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} MpIgnoreInitItemHeader;

typedef struct {
    MpIgnoreInitItemHeader h;
    s32 x48;
    s32 x4C;
    void *help;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    u8 pad68[8];
} MpIgnoreInitListBoxItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    u8 pad48[8];
} MpIgnoreInitLabelItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    char str[0xC8];
    s32 x110;
    u8 x114;
    u8 x115;
    u8 x116;
    u8 pad117[9];
} MpIgnoreInitTextFieldItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    f32 x48;
    f32 x4C;
    f32 x50;
    f32 x54;
    s32 x58;
    s32 x5C;
} MpIgnoreInitImageBarItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    s32 x48;
    s32 x4C;
    void *items[20];
    u8 pad[0x1D0 - 0xA0];
} MpIgnoreInitItemTable;

extern u8 mp_ignore_list_screen_vtable[];
extern u8 mp_ignore_list_empty_string[];
__asm__(".extern D_L39_00247CA0, 4");
extern f32 mp_ignore_list_label_y;
__asm__(".extern D_L39_00247C9C, 4");
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/* Constructs a menu item of type 0 with its text and rectangle (`mp_menu_item_init`). */
static __inline__ void lab_0068E160(MpIgnoreInitItemHeader *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* Constructs a list box item (type 5): the number of visible rows, the highlighted row and the
   help text. */
static __inline__ void B_init_0068E160(MpIgnoreInitListBoxItem *item, s32 text, void *help, f32 x, f32 y, f32 width, f32 height, s32 visible_rows, s32 selected_row) {
    lab_0068E160(&item->h, text, x, y, width, height);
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
static __inline__ void A_init_0068E160(MpIgnoreInitLabelItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_0068E160(&item->h, text, x, y, width, height);
    item->h.type = 1;
}

/* Constructs an empty text field item (type 8) with its character limit and three flag bytes. */
static __inline__ void T_init_0068E160(MpIgnoreInitTextFieldItem *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 max_chars, u8 flag0, u8 flag1, u8 flag2) {
    lab_0068E160(&item->h, text, x, y, width, height);
    item->h.type = 8;
    item->str[0] = 0;
    item->x114 = flag0;
    item->x110 = max_chars;
    item->x115 = flag1;
    item->x116 = flag2;
}

/* Constructs an image bar item (type 0xC) with its image, color and horizontal range (stored
   twice). */
static __inline__ void C_init_0068E160(MpIgnoreInitImageBarItem *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 image_id, s32 color, f32 start, f32 end) {
    lab_0068E160(&item->h, text, x, y, width, height);
    item->h.type = 0xC;
    item->x58 = image_id;
    item->x48 = start;
    item->x50 = start;
    item->x4C = end;
    item->x54 = end;
    item->x5C = color;
}

/* Constructs the item table: an item of type 0 marked 0x2E, with no entries yet. */
static __inline__ void D_init_0068E160(MpIgnoreInitItemTable *item) {
    lab_0068E160(&item->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->x48 = 0x2E;
    item->x4C = 0;
    item->h.x = 0;
    item->h.y = 0;
    item->h.w = 1.0f;
    item->h.h = 1.0f;
}

void *mp_ignore_list_screen_init(const s32 menu_address) {
    u8 *menu = (u8 *)menu_address;
    MpIgnoreInitListBoxItem list_item;
    MpIgnoreInitLabelItem label0;
    MpIgnoreInitLabelItem label1;
    MpIgnoreInitLabelItem label2;
    MpIgnoreInitLabelItem label3;
    MpIgnoreInitTextFieldItem text0;
    MpIgnoreInitTextFieldItem text1;
    MpIgnoreInitTextFieldItem text2;
    MpIgnoreInitTextFieldItem text3;
    MpIgnoreInitImageBarItem bar0;
    MpIgnoreInitImageBarItem bar1;
    MpIgnoreInitImageBarItem bar2;
    MpIgnoreInitImageBarItem bar3;
    MpIgnoreInitTextFieldItem text4;
    MpIgnoreInitTextFieldItem text5;
    MpIgnoreInitTextFieldItem text6;
    MpIgnoreInitTextFieldItem text7;
    MpIgnoreInitTextFieldItem text8;
    MpIgnoreInitTextFieldItem text9;
    MpIgnoreInitTextFieldItem text10;
    MpIgnoreInitItemTable item_table;
    f32 field_y;
    f32 label_y;
    f32 text_x = 0.475f;
    f32 text_width = 0.41f;
    f32 bar_height = 0.04f;
    f32 zero = 0.0f;

    mp_menu_init(menu);
    *(u8 **)(menu + 0x60) = mp_ignore_list_screen_vtable;
    *(u8 **)(menu + 0x2A4) = menu + 0x3BC;
    B_init_0068E160(&list_item, (s32)mp_ignore_list_empty_string, text_get(0x1328), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    label_y = mp_ignore_list_label_y;
    A_init_0068E160(&label0, (s32)text_get(0xF90), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068E160(&label1, (s32)text_get(0x10ED), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068E160(&label2, (s32)text_get(0xFC1), 0.687f, label_y, 1.0f, 1.0f);
    A_init_0068E160(&label3, (s32)text_get(0xFC2), 0.27f, 0.185f, 1.0f, 1.0f);
    field_y = 0.182f;
    T_init_0068E160(&text0, (s32)text_get(0xF8A), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text1, (s32)text_get(0x10FC), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text2, (s32)text_get(0x1322), 0.48f, field_y, 0.39f, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text3, (s32)text_get(0x1101), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    C_init_0068E160(&bar0, (s32)mp_ignore_list_empty_string, 0.877f, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar1, (s32)mp_ignore_list_empty_string, 0.877f - bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar2, (s32)mp_ignore_list_empty_string, 0.877f - 2 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    C_init_0068E160(&bar3, (s32)mp_ignore_list_empty_string, 0.877f - 3 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, zero, 1.0f);
    T_init_0068E160(&text4, (s32)text_get(0x160B), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text5, (s32)text_get(0x12A4), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text6, (s32)text_get(0x1334), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text7, (s32)text_get(0x1335), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text8, (s32)text_get(0x1336), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text9, (s32)text_get(0x1337), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    field_y += 0.047f;
    T_init_0068E160(&text10, (s32)text_get(0x133E), text_x, field_y, text_width, 1.0f, 0x20, 0, 0, 0);
    D_init_0068E160(&item_table);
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
    mp_menu_build_items(menu, &item_table);
    return menu;
}
/* localdecomp:end func_L39_0068E160 */

LINKER_REMNANT("asm/levels", func_L39_0068E9E8);

/* localdecomp:start func_L39_0068E9F0 */
/*
 * mp_ignore_list_screen_destroy: Destructor of the IGNORE LIST screen (screen 3, vtable
 * `mp_ignore_list_screen_vtable`): sets its vtable and runs the menu base destructor.
 */
extern u8 mp_ignore_list_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_ignore_list_screen_destroy(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = mp_ignore_list_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068E9F0 */
