#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006932E8 */
/*
 * mp_clan_screen_init: Constructor of the CLAN MEMBERS and CLAN STATS screen (screen 6, vtable
 * `mp_clan_screen_vtable`). Runs the menu base constructor, sets the vtable and arena and builds its
 * items (the clan's name heading, the member list and stats rows: texts 0xFC6, 0xF8A, 0x1101,
 * 0x1654, 0x1334, 0x1336, 0x1691, 0x1171, 0x1172, 0x1395 and 0x1010) into widgets through
 * mp_menu_build_items.
 */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char label[0x34];
    /* 0x38 */ f32 x;
    /* 0x3C */ f32 y;
    /* 0x40 */ f32 w;
    /* 0x44 */ f32 h;
} MpClanMembersItem;

typedef struct {
    MpClanMembersItem b;
    u8 pad48[8];
} MpClanMembersLabelItem;

typedef struct {
    MpClanMembersItem b;
    s32 f48, f4C, f50, f54, f58, f5C, f60, f64;
    u8 pad68[8];
} MpClanMembersListItem;

typedef struct {
    MpClanMembersItem b;
    char text[0x50];
    u8 pad98[8];
} MpClanMembersTextItem;

typedef struct {
    MpClanMembersItem b;
    char text[0x400];
    u8 pad448[8];
} MpClanMembersLongTextItem;

typedef struct {
    MpClanMembersItem b;
    s32 f48;
    s32 count;
    MpClanMembersItem *items[12];
    u8 pad80[0x150];
} MpClanMembersPageItem;

extern char mp_clan_screen_blank_text[];
extern u8 mp_clan_screen_vtable[];
extern void *mp_menu_init(void *);
extern s32 text_get(s32);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_strncpy(s32, s32, s32);
extern void mp_menu_build_items(void *, void *);


/* The menu items are C++ objects built on the stack; their constructors are inlined here.
 * Base: type 0, then the shared init (`mp_menu_item_init`). */
static __inline__ void base_006932E8(MpClanMembersItem *item, s32 label, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, label, x, y, width, height);
}

/* Initializes a plain label (type 1). */
static __inline__ void plain_006932E8(MpClanMembersLabelItem *item, s32 label, f32 x, f32 y, f32 width, f32 height)
{
    base_006932E8(&item->b, label, x, y, width, height);
    item->b.type = 1;
}

/* Initializes a text item (type 7) with up to 0x4F characters or an empty string. */
static __inline__ void text_006932E8(MpClanMembersTextItem *item, s32 label, f32 x, f32 y, f32 width, f32 height, char *initial_text)
{
    base_006932E8(&item->b, label, x, y, width, height);
    item->b.type = 7;
    if (initial_text != 0) {
        mp_strncpy((s32)item->text, (s32)initial_text, 0x4F);
        item->text[0x4F] = 0;
    } else {
        item->text[0] = 0;
    }
}

/* Initializes a long text item (type 9) with up to 0x3FF characters or an empty string. */
static __inline__ void big_006932E8(MpClanMembersLongTextItem *item, s32 label, f32 x, f32 y, f32 width, f32 height, char *initial_text)
{
    base_006932E8(&item->b, label, x, y, width, height);
    item->b.type = 9;
    if (initial_text == 0) {
        item->text[0] = 0;
    } else {
        mp_strncpy((s32)item->text, (s32)initial_text, 0x3FF);
        item->text[0x3FF] = 0;
    }
}

/* Initializes a scrolling list (type 5) with the requested number of visible rows and the
   initial selection. */
static __inline__ void list_006932E8(MpClanMembersListItem *item, s32 label, f32 x, f32 y, f32 width, f32 height, s32 visible_rows, s32 selected_row)
{
    base_006932E8(&item->b, label, x, y, width, height);
    item->b.type = 5;
    item->f48 = 0;
    item->f4C = 0;
    item->f50 = 0;
    item->f54 = visible_rows;
    item->f58 = 0;
    item->f5C = 0;
    item->f60 = selected_row;
    item->f64 = 0;
}

/* Initializes an empty menu page with unit width and height. */
static __inline__ void page_006932E8(MpClanMembersPageItem *page)
{
    base_006932E8(&page->b, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->f48 = 0x2E;
    page->count = 0;
    page->b.x = 0;
    page->b.y = 0;
    page->b.w = 1.0f;
    page->b.h = 1.0f;
}

void *mp_clan_screen_init(u8 *menu)
{
    MpClanMembersLabelItem title;
    MpClanMembersListItem member_list;
    MpClanMembersTextItem t0;
    MpClanMembersTextItem t1;
    MpClanMembersLabelItem h0;
    MpClanMembersTextItem t2;
    MpClanMembersTextItem t3;
    MpClanMembersTextItem t4;
    MpClanMembersLabelItem h1;
    MpClanMembersLabelItem h2;
    MpClanMembersLabelItem h3;
    MpClanMembersLongTextItem long_text;
    MpClanMembersPageItem page;

    mp_menu_init(menu);
    *(u8 **)(menu + 0x2A4) = menu + 0x3D8;
    *(u8 **)(menu + 0x60) = mp_clan_screen_vtable;

    plain_006932E8(&title, text_get(0xFC6), 0.274f, 0.17499998f, 0.32500002f, 0.05f);

    list_006932E8(&member_list, (s32)mp_clan_screen_blank_text, 0.274f, 0.525f, 0.32500002f, 0.6500001f, 13, -1);

    text_006932E8(&t0, text_get(0xF8A), 0.48550004f, 0.17316666f, 0.405f, 0.05f, mp_clan_screen_blank_text);
    text_006932E8(&t1, text_get(0x1101), 0.48550004f, 0.2195f, 0.405f, 0.05f, mp_clan_screen_blank_text);
    plain_006932E8(&h0, text_get(0x1654), 0.688f, 0.26583335f, 0.405f, 0.05f);
    text_006932E8(&t2, text_get(0x1334), 0.48550004f, 0.31216666f, 0.405f, 0.05f, mp_clan_screen_blank_text);
    text_006932E8(&t3, text_get(0x1336), 0.48550004f, 0.3585f, 0.405f, 0.05f, mp_clan_screen_blank_text);
    text_006932E8(&t4, text_get(0x1691), 0.48550004f, 0.40483335f, 0.405f, 0.05f, mp_clan_screen_blank_text);
    plain_006932E8(&h1, text_get(0x1171), 0.688f, 0.47999996f, 0.405f, 0.05f);
    plain_006932E8(&h2, text_get(0x1172), 0.688f, 0.525f, 0.405f, 0.05f);
    plain_006932E8(&h3, text_get(0x1395), 0.688f, 0.57f, 0.405f, 0.05f);

    big_006932E8(&long_text, (s32)mp_clan_screen_blank_text, 0.688f, 0.734f, 0.405f, 0.20699999f, (char *)text_get(0x1010));

    page_006932E8(&page);
    page.items[0] = &title.b;
    page.items[1] = &member_list.b;
    page.items[3] = &t0.b;
    page.items[4] = &t1.b;
    page.items[2] = &h0.b;
    page.items[5] = &t2.b;
    page.items[6] = &t3.b;
    page.items[7] = &t4.b;
    page.items[8] = &h1.b;
    page.items[9] = &h2.b;
    page.items[10] = &h3.b;
    page.items[11] = &long_text.b;
    page.count = 12;
    mp_menu_build_items(menu, &page);
    return menu;
}
/* localdecomp:end func_L39_006932E8 */

LINKER_REMNANT("asm/levels", func_L39_006938E0);
