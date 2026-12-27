#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0068D808 */
typedef struct {
    s32 type;
    u8 text[0x34];
    f32 color[4];
} MpAnnouncementsInitItemHeader;
typedef struct {
    MpAnnouncementsInitItemHeader base;
    u8 unk_48;
    u8 pad49[3];
    s32 image;
} MpAnnouncementsInitImageItem;
typedef struct {
    MpAnnouncementsInitItemHeader base;
    s32 unk_48;
    s32 unk_4C;
    s32 list_text;
    s32 visible_rows;
    s32 unk_58;
    s32 unk_5C;
    s32 first_row;
    s32 unk_64;
    u8 pad68[8];
} MpAnnouncementsInitListBoxItem;
typedef struct {
    MpAnnouncementsInitItemHeader base;
    s32 unk_48;
    s32 unk_4C;
    void *image_item;
    void *unk_54;
    u8 pad58[0x1D0 - 0x58];
} MpAnnouncementsInitItemTable;
extern u8 mp_announcements_screen_vtable[];
extern u8 mp_announcements_image_item_text[];
extern u8 mp_announcements_list_item_text[];
extern void *mp_menu_init(void *);
extern s32 rand_int_mp(s32, s32);
extern s32 text_get(s32);
extern void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/* Construct a label with its text and colour They become widgets through mp_menu_build_items. */
static __inline__ void label_init_0068D808(MpAnnouncementsInitItemHeader *item, u8 *text, f32 r, f32 g, f32 b, f32 a)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, (s32)text, r, g, b, a);
}

/* Builds the screen of the announcements. */
void *mp_announcements_screen_init(struct MpStatsScreen *menu) {
    MpAnnouncementsInitImageItem image_item;
    MpAnnouncementsInitListBoxItem list_item;
    MpAnnouncementsInitItemTable item_table;
    MpAnnouncementsInitListBoxItem *list;
    MpAnnouncementsInitItemTable *table;
    s32 image;
    s32 list_text;
    s32 visible_rows = 8;
    s32 first_row = -1;

    mp_menu_init(menu);
    menu->unk_60 = mp_announcements_screen_vtable;
    menu->unk_2A4 = menu->unk_778;
    image = rand_int_mp(0x1B, 0x20);
    label_init_0068D808(&image_item.base, mp_announcements_image_item_text, 0.5f, 0.27f, 0.8f, 0.25f);
    image_item.base.type = 4;
    image_item.image = image;
    image_item.unk_48 = 0;
    list_text = text_get(0x1020);
    list = &list_item;
    list_item.base.type = 0;
    mp_menu_item_init((u8 *)list, (s32)mp_announcements_list_item_text, 0.5f, 0.635f, 0.78f, 0.37f);
    list_item.base.type = 5;
    list_item.list_text = list_text;
    list_item.unk_48 = 0;
    list_item.unk_4C = 0;
    list->visible_rows = visible_rows;
    list_item.unk_58 = 0;
    list_item.unk_5C = 0;
    list->first_row = first_row;
    list_item.unk_64 = 0;
    table = &item_table;
    label_init_0068D808(&table->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    table->unk_48 = 0x2E;
    item_table.unk_4C = 0;
    item_table.base.color[0] = 0.0f;
    item_table.base.color[1] = 0.0f;
    table->base.color[2] = 1.0f;
    table->base.color[3] = 1.0f;
    item_table.unk_54 = list;
    item_table.unk_4C = 2;
    item_table.image_item = &image_item;
    mp_menu_build_items(menu, table);
    return menu;
}
/* localdecomp:end func_L39_0068D808 */

LINKER_REMNANT("asm/levels", func_L39_0068D9A8);
