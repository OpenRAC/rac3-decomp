#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_00695368.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L39_00695530 */
typedef struct MpClanJoinLabelItem {
    s32 type;
    u8 name[0x34];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    u8 unk_48;
    s32 unk_4C;
} MpClanJoinLabelItem;
typedef struct MpClanJoinListItem {
    s32 type;
    u8 name[0x34];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 label_text;
    s32 unk_54;
    s32 unk_58;
    s32 unk_5C;
    s32 unk_60;
    s32 unk_64;
    u8 pad68[8];
} MpClanJoinListItem;
typedef struct MpClanJoinNoteItem {
    s32 type;
    u8 name[0x34];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    u8 unk_48;
    u8 pad49[0x450 - 0x49];
} MpClanJoinNoteItem;
typedef struct MpClanJoinPageItem {
    s32 type;
    u8 name[0x34];
    s32 unk_38;
    s32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    void *items[0x60];
} MpClanJoinPageItem;
extern u8 mp_clan_join_empty_text[];
extern u8 mp_clan_join_screen_vtable[];
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

/* construct a label with its text and colour */
static __inline__ void label_init_00695530(struct MpMenuItemRecord *l, s32 text, f32 r, f32 g, f32 b, f32 a)
{
    l->item = 0;
    mp_menu_item_init((u8 *)l, text, r, g, b, a);
}

/* Builds the screen with the clan invitations. */
void *mp_clan_join_screen_init(struct MpStatsScreen *menu) {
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
    menu->unk_2A4 = menu->unk_408;
    menu->unk_60 = mp_clan_join_screen_vtable;
    label_init_00695530(&intro_label, (s32)empty_text, 0.688f, 0.418f, 0.42499998f, 0.53400004f);
    intro_label.type = 4;
    intro_label.unk_48 = 0;
    intro_label.unk_4C = n5;
    label_text = text_get(0xFC9);
    title_ptr = &title;
    label_init_00695530(title_ptr, label_text, 0.274f, 0.1777f, 0.32500002f, 0.05f);
    title.type = 1;
    label_text = text_get(0x101D);
    list_ptr = &invitation_list;
    label_init_00695530(list_ptr, (s32)empty_text, 0.274f, 0.4447f, 0.32500002f, 0.48060006f);
    invitation_list.type = n5;
    invitation_list.label_text = label_text;
    invitation_list.unk_48 = 0;
    invitation_list.unk_4C = 0;
    list_ptr->unk_54 = n7;
    invitation_list.unk_58 = 0;
    invitation_list.unk_5C = 0;
    list_ptr->unk_60 = m1;
    invitation_list.unk_64 = 0;
    note_ptr = &note;
    label_init_00695530(note_ptr, (s32)empty_text, 0.501f, 0.783f, 0.8f, 0.135f);
    note.type = 9;
    note.unk_48 = 0;
    page_ptr = &page;
    label_init_00695530(page_ptr, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page_ptr->unk_48 = 0x2E;
    page.unk_4C = 0;
    page.unk_38 = 0;
    page.unk_3C = 0;
    page_ptr->unk_40 = 1.0f;
    page_ptr->unk_44 = 1.0f;
    page.unk_4C = 4;
    page.items[1] = title_ptr;
    page.items[2] = list_ptr;
    page.items[3] = note_ptr;
    page.items[0] = &intro_label;
    mp_menu_build_items(menu, page_ptr);
    return menu;
}
/* localdecomp:end func_L39_00695530 */
