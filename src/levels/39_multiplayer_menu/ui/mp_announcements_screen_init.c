#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0068D808 */
/*
 * mp_announcements_screen_init: Constructor of the ANNOUNCEMENTS screen (screen 2, vtable
 * `mp_announcements_screen_vtable`). Runs the menu base constructor, sets the vtable and arena (after the
 * 0x778-byte object) and builds two items: an image (kind 4, image index from
 * `rand_int_mp`(0x1B, 0x20)) and a list box (kind 5, 8 visible rows of the announcement
 * text 0x1020, no clipping). They become widgets through mp_menu_build_items.
 */
typedef struct {
    s32 type;
    u8 text[0x34];
    f32 color[4];
} MpAnnouncementsInitItemHeader;
typedef struct {
    MpAnnouncementsInitItemHeader base;
    u8 f48;
    u8 pad49[3];
    s32 f4C;
} MpAnnouncementsInitImageItem;
typedef struct {
    MpAnnouncementsInitItemHeader base;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
} MpAnnouncementsInitListBoxItem;
typedef struct {
    MpAnnouncementsInitItemHeader base;
    s32 f48;
    s32 f4C;
    void *f50;
    void *f54;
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

/* construct a label with its text and colour */
static __inline__ void label_init_0068D808(MpAnnouncementsInitItemHeader *item, u8 *text, f32 r, f32 g, f32 b, f32 a)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, (s32)text, r, g, b, a);
}

void *mp_announcements_screen_init(u8 *menu) {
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
    *(void **)(menu + 0x60) = mp_announcements_screen_vtable;
    *(void **)(menu + 0x2A4) = menu + 0x778;
    image = rand_int_mp(0x1B, 0x20);
    label_init_0068D808(&image_item.base, mp_announcements_image_item_text, 0.5f, 0.27f, 0.8f, 0.25f);
    image_item.base.type = 4;
    image_item.f4C = image;
    image_item.f48 = 0;
    list_text = text_get(0x1020);
    list = &list_item;
    list_item.base.type = 0;
    mp_menu_item_init((u8 *)list, (s32)mp_announcements_list_item_text, 0.5f, 0.635f, 0.78f, 0.37f);
    list_item.base.type = 5;
    list_item.f50 = list_text;
    list_item.f48 = 0;
    list_item.f4C = 0;
    list->f54 = visible_rows;
    list_item.f58 = 0;
    list_item.f5C = 0;
    list->f60 = first_row;
    list_item.f64 = 0;
    table = &item_table;
    label_init_0068D808(&table->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    table->f48 = 0x2E;
    item_table.f4C = 0;
    item_table.base.color[0] = 0.0f;
    item_table.base.color[1] = 0.0f;
    table->base.color[2] = 1.0f;
    table->base.color[3] = 1.0f;
    item_table.f54 = list;
    item_table.f4C = 2;
    item_table.f50 = &image_item;
    mp_menu_build_items(menu, table);
    return menu;
}
/* localdecomp:end func_L39_0068D808 */

LINKER_REMNANT("asm/levels", func_L39_0068D9A8);
