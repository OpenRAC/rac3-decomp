#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_00695368.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L39_00695530 */
/*
 * mp_clan_join_screen_init: Constructor of the CLAN screen (screen 8, vtable `mp_clan_join_screen_vtable`),
 * the page where a player without a clan starts. Runs the menu base constructor, sets the
 * vtable and arena and builds its items (texts 0xFC9 and 0x101D and the buttons) into widgets
 * through mp_menu_build_items.
 */
typedef struct MpClanJoinLabelItem {
    s32 type;
    u8 name[0x34];
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u8 f48;
    s32 f4C;
} MpClanJoinLabelItem;
typedef struct MpClanJoinListItem {
    s32 type;
    u8 name[0x34];
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
} MpClanJoinListItem;
typedef struct MpClanJoinNoteItem {
    s32 type;
    u8 name[0x34];
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u8 f48;
    u8 pad49[0x450 - 0x49];
} MpClanJoinNoteItem;
typedef struct MpClanJoinPageItem {
    s32 type;
    u8 name[0x34];
    s32 f38;
    s32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    void *items[0x60];
} MpClanJoinPageItem;
extern u8 mp_clan_join_empty_text[];
extern u8 mp_clan_join_screen_vtable[];
extern s32 text_get(s32);
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

/* construct a label with its text and colour */
static __inline__ void label_init_00695530(void *l, s32 text, f32 r, f32 g, f32 b, f32 a)
{
    *(s32 *)l = 0;
    mp_menu_item_init((u8 *)l, text, r, g, b, a);
}

void *mp_clan_join_screen_init(u8 *menu) {
    MpClanJoinLabelItem intro_label;
    MpClanJoinLabelItem title;
    MpClanJoinListItem invitation_list;
    MpClanJoinNoteItem note;
    MpClanJoinPageItem page;
    s32 label_text;
    u8 *empty_text;
    s32 n5 = 5;
    s32 n7 = 7;
    s32 m1 = -1;
    MpClanJoinLabelItem *title_ptr;
    MpClanJoinListItem *list_ptr;
    MpClanJoinNoteItem *note_ptr;
    MpClanJoinPageItem *page_ptr;

    mp_menu_init(menu);
    empty_text = mp_clan_join_empty_text;
    *(u8 **)(menu + 0x2A4) = menu + 0x408;
    *(u8 **)(menu + 0x60) = mp_clan_join_screen_vtable;
    label_init_00695530(&intro_label, (s32)empty_text, 0.688f, 0.418f, 0.42499998f, 0.53400004f);
    intro_label.type = 4;
    intro_label.f48 = 0;
    intro_label.f4C = n5;
    label_text = text_get(0xFC9);
    title_ptr = &title;
    label_init_00695530(title_ptr, label_text, 0.274f, 0.1777f, 0.32500002f, 0.05f);
    title.type = 1;
    label_text = text_get(0x101D);
    list_ptr = &invitation_list;
    label_init_00695530(list_ptr, (s32)empty_text, 0.274f, 0.4447f, 0.32500002f, 0.48060006f);
    invitation_list.type = n5;
    invitation_list.f50 = label_text;
    invitation_list.f48 = 0;
    invitation_list.f4C = 0;
    list_ptr->f54 = n7;
    invitation_list.f58 = 0;
    invitation_list.f5C = 0;
    list_ptr->f60 = m1;
    invitation_list.f64 = 0;
    note_ptr = &note;
    label_init_00695530(note_ptr, (s32)empty_text, 0.501f, 0.783f, 0.8f, 0.135f);
    note.type = 9;
    note.f48 = 0;
    page_ptr = &page;
    label_init_00695530(page_ptr, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page_ptr->f48 = 0x2E;
    page.f4C = 0;
    page.f38 = 0;
    page.f3C = 0;
    page_ptr->f40 = 1.0f;
    page_ptr->f44 = 1.0f;
    page.f4C = 4;
    page.items[1] = title_ptr;
    page.items[2] = list_ptr;
    page.items[3] = note_ptr;
    page.items[0] = &intro_label;
    mp_menu_build_items(menu, page_ptr);
    return menu;
}
/* localdecomp:end func_L39_00695530 */
