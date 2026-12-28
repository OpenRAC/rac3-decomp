#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_0068DDC8 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern u8 mp_announcements_separator_line[];
extern u8 mp_announcements_tip_tag[];
extern u8 mp_announcements_clan_heading_format[];
extern s32 mp_news_request(struct MpNewsService *, s32);
extern s32 mp_clan_refresh(struct MpClanRecord *, s32);
extern void mp_clan_request_messages(struct MpClanRecord *);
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

/*
 * Asks for news and clan messages and fills the list of announcements. Per-frame refresh of the
 * ANNOUNCEMENTS screen (screen 2). It rebuilds the text lines of its list widget only when the
 * announcement data has changed (two change counters).
 */
void mp_announcements_refresh(struct MpAnnouncementsRefreshMenu *menu) {
    void *lines[140];
    u8 heading[0x50];
    struct MpNewsService *news_record = (struct MpNewsService *)mp_lobby_context[0x54 / 4];
    MpAnnouncementLineList *news_lines = 0;
    struct MpClanRecord *clan;
    MpAnnouncementLineList *clan_lines;
    s32 line_count;
    s32 i;
    s32 shown_count;
    s32 no_clan;
    s32 entry_count;
    u8 *separator = mp_announcements_separator_line;

    if (news_record->unk_2F94 >= 0) {
        news_lines = &((MpAnnouncementsNewsRecord *)news_record)->list[news_record->unk_2F94];
    }
    clan = (struct MpClanRecord *)mp_lobby_context[0x38 / 4];
    clan_lines = 0;
    if (clan->unk_3EC != 0 && clan->list_index >= 0) {
        clan_lines = &((MpAnnouncementsClanRecord *)clan)->list[clan->list_index];
    }
    if (menu->unk_2A8 != 0 && news_record->unk_2F89 == 0 && clan->unk_3F4 == 0) {
        mp_news_request(news_record, 1);
        menu->unk_2A8 = 0;
    }
    if (menu->unk_2B8 != 0 && clan->unk_3F4 == 0 && news_record->unk_2F89 == 0) {
        mp_clan_refresh(clan, 0);
        if (clan->clan >= 0) {
            mp_clan_request_messages(clan);
        }
        menu->unk_2B8 = 0;
    }
    no_clan = 0;
    if (clan->clan < 0) {
        no_clan = 1;
    }
    if ((no_clan || clan->unk_3F4 == 0) && news_record->unk_2F89 == 0) {
        s32 news_serial = news_record->news_serial;
        s32 changed = menu->news_serial != news_serial;
        s32 clan_changed = 0;
        if (!no_clan) {
            s32 clan_serial = clan->change_count;
            clan_changed = menu->change_count != clan_serial;
        }
        changed |= clan_changed;
        if (changed) {
            line_count = 0;
            if (news_lines != 0) {
                menu->news_serial = news_serial;
                entry_count = news_lines->count;
                menu->entry_count_2B0 = entry_count;
                if (entry_count > 0x40) {
                    menu->entry_count_2B0 = 0x40;
                }
                shown_count = 0;
                for (i = 0; i < menu->entry_count_2B0; i++) {
                    u8 *name = news_lines->items[ASIA_OR(i, i >> 1)] + 0x20;
                    if (mp_strncmp(name, mp_announcements_tip_tag, 5) != 0) {
                        lines[line_count++] = name;
                        lines[line_count++] = separator;
                        shown_count++;
                    }
                }
                menu->entry_count_2B0 = shown_count;
            }
            if (clan->clan >= 0 && clan_lines != 0) {
                menu->change_count = clan->change_count;
                entry_count = clan_lines->count;
                menu->entry_count_2BC = entry_count;
                if (entry_count > 6) {
                    menu->entry_count_2BC = 6;
                }
                if (menu->entry_count_2BC > 0) {
                    u8 *name;
                    lines[line_count++] = text_get(0x1608);
                    name = clan->unk_04;
                    lines[line_count++] = separator;
                    if (name != 0) {
                        mp_sprintf(heading, mp_announcements_clan_heading_format, name);
                    }
                    lines[line_count++] = heading;
                    lines[line_count++] = clan_lines->items[0];
                }
            }
            {
                struct MpWidget *o = menu->unk_114;
                o->vtable->set_entries(o, line_count, lines);
            }
            {
                struct MpWidget *o = menu->unk_114;
                o->vtable->notify_state(o, 2, 0);
            }
        }
    }
}
/* localdecomp:end func_L39_0068DDC8 */

/* localdecomp:start func_L39_0068E0E8 */
__asm__(".extern D_L39_0024D760, 16");
extern void mp_session_close_session(s32, s32);

/*
 * From rac4-decomp's func_L00_00708980 Tells the account service that the announcements were read
 * (`mp_session_close_session` with 0 on the state block of the multiplayer state).
 */
void mp_announcements_mark_read(void) {
    mp_session_close_session(mp_lobby_context[0x50 / 4], 0);
}
/* localdecomp:end func_L39_0068E0E8 */

/* localdecomp:start func_L39_0068E110 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 mp_news_chat_mode_one(s32);
extern s32 mecha_tyhrranoid_remove_quiet(s32);

/*
 * Drops the news and the chat mode that the announcements screen used. Clears the news record
 * (`mp_news_chat_mode_one`) and releases the lobby connection state
 * (`mecha_tyhrranoid_remove_quiet`) of the multiplayer state record. Called when leaving the
 * ANNOUNCEMENTS screen.
 */
void mp_announcements_news_release(void) {
    mp_news_chat_mode_one(mp_lobby_context[0x54 / 4]);
    mecha_tyhrranoid_remove_quiet(mp_lobby_context[0x30 / 4]);
}
/* localdecomp:end func_L39_0068E110 */

LINKER_REMNANT("asm/levels", func_L39_0068E148);

/* localdecomp:start func_L39_0068E160 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, w, h;
} MpIgnoreInitItemHeader;

typedef struct {
    MpIgnoreInitItemHeader h;
    s32 unk_48;
    s32 unk_4C;
    void *help;
    s32 visible_rows;
    s32 unk_58;
    s32 unk_5C;
    s32 selected_row;
    s32 unk_64;
    u8 pad68[8];
} MpIgnoreInitListBoxItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    u8 pad48[8];
} MpIgnoreInitLabelItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    char str[0xC8];
    s32 max_chars;
    u8 flag;
    u8 flag2;
    u8 flag3;
    u8 pad117[9];
} MpIgnoreInitTextFieldItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    s32 image_id;
    s32 color;
} MpIgnoreInitImageBarItem;

typedef struct {
    MpIgnoreInitItemHeader h;
    s32 unk_48;
    s32 unk_4C;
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

/*
 * Constructs a menu item of type 0 with its text and rectangle (`mp_menu_item_init`). They become
 * widgets through mp_menu_build_items.
 */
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
    item->unk_48 = 0;
    item->unk_4C = 0;
    item->visible_rows = visible_rows;
    item->unk_58 = 0;
    item->unk_5C = 0;
    item->selected_row = selected_row;
    item->unk_64 = 0;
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
    item->flag = flag0;
    item->max_chars = max_chars;
    item->flag2 = flag1;
    item->flag3 = flag2;
}

/* Constructs an image bar item (type 0xC) with its image, color and horizontal range (stored
   twice). */
static __inline__ void C_init_0068E160(MpIgnoreInitImageBarItem *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 image_id, s32 color, f32 start, f32 end) {
    lab_0068E160(&item->h, text, x, y, width, height);
    item->h.type = 0xC;
    item->image_id = image_id;
    item->unk_48 = start;
    item->unk_50 = start;
    item->unk_4C = end;
    item->unk_54 = end;
    item->color = color;
}

/* Constructs the item table: an item of type 0 marked 0x2E, with no entries yet. */
static __inline__ void D_init_0068E160(MpIgnoreInitItemTable *item) {
    lab_0068E160(&item->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->unk_48 = 0x2E;
    item->unk_4C = 0;
    item->h.x = 0;
    item->h.y = 0;
    item->h.w = 1.0f;
    item->h.h = 1.0f;
}

/* Builds the ignore list. */
void *mp_ignore_list_screen_init(const s32 menu_address) {
    struct MpStatsScreen *menu = menu_address;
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
#ifdef VERSION_KR
    f32 bar_height;
#else
    f32 bar_height = 0.04f;
    f32 zero = 0.0f;
#endif

    mp_menu_init(menu);
    menu->unk_60 = mp_ignore_list_screen_vtable;
    menu->unk_2A4 = menu->unk_3BC;
    B_init_0068E160(&list_item, (s32)mp_ignore_list_empty_string, text_get(0x1328), 0.275f, 0.535f, 0.345f, 0.618f, 0xB, -1);
    label_y = mp_ignore_list_label_y;
    A_init_0068E160(&label0, (s32)text_get(0xF90), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
    A_init_0068E160(&label1, (s32)text_get(0x10ED), 0.687f, label_y, 1.0f, 1.0f);
    label_y += 0.05f;
#ifdef VERSION_KR
    bar_height = 0.04f;
#endif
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
    C_init_0068E160(&bar0, (s32)mp_ignore_list_empty_string, 0.877f, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, BY_VERSION(zero, zero, 0.0f), 1.0f);
    C_init_0068E160(&bar1, (s32)mp_ignore_list_empty_string, 0.877f - bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, BY_VERSION(zero, zero, 0.0f), 1.0f);
    C_init_0068E160(&bar2, (s32)mp_ignore_list_empty_string, 0.877f - 2 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, BY_VERSION(zero, zero, 0.0f), 1.0f);
    C_init_0068E160(&bar3, (s32)mp_ignore_list_empty_string, 0.877f - 3 * bar_height, field_y, 0.03f, bar_height, 0xED26, 0x706EC8FF, BY_VERSION(zero, zero, 0.0f), 1.0f);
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
/* localdecomp:end func_L39_0068E160 */

LINKER_REMNANT("asm/levels", func_L39_0068E9E8);

/* localdecomp:start func_L39_0068E9F0 */
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_ignore_list_screen_destroy(struct MpErrorDialogScreen2 *menu, s32 flags)
{
    menu->unk_60 = mp_ignore_list_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068E9F0 */
