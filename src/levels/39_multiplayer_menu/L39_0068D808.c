#include "common.h"

/* localdecomp:start func_L39_0068D808 */
/*
 * mp_announcements_screen_init: Constructor of the ANNOUNCEMENTS screen (screen 2, vtable
 * D_L39_0047C620). Runs the menu base constructor, sets the vtable and arena (after the
 * 0x778-byte object) and builds two items: an image (kind 4, image index from
 * func_L39_005B43C8(0x1B, 0x20)) and a list box (kind 5, 8 visible rows of the announcement
 * text 0x1020, no clipping). They become widgets through mp_menu_build_items.
 */
typedef struct {
    s32 type;
    u8 text[0x34];
    f32 color[4];
} Label_0068D808;
typedef struct {
    Label_0068D808 base;
    u8 f48;
    u8 pad49[3];
    s32 f4C;
} S1_0068D808;
typedef struct {
    Label_0068D808 base;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
} S2_0068D808;
typedef struct {
    Label_0068D808 base;
    s32 f48;
    s32 f4C;
    void *f50;
    void *f54;
    u8 pad58[0x1D0 - 0x58];
} S3_0068D808;
extern u8 D_L39_0047C620[];
extern u8 D_L39_00247C20[];
extern u8 D_L39_00247C28[];
extern void *func_L39_00688388(void *);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_00381FF0(s32);
extern void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_L39_00689670(void *, void *);

/* construct a label with its text and colour */
static __inline__ void label_init_0068D808(Label_0068D808 *item, u8 *text, f32 r, f32 g, f32 b, f32 a)
{
    item->type = 0;
    func_L39_0068CD28((u8 *)item, (s32)text, r, g, b, a);
}

void *func_L39_0068D808(u8 *menu) {
    S1_0068D808 image_item;
    S2_0068D808 list_item;
    S3_0068D808 item_table;
    S2_0068D808 *list;
    S3_0068D808 *table;
    s32 image;
    s32 list_text;
    s32 visible_rows = 8;
    s32 first_row = -1;

    func_L39_00688388(menu);
    *(void **)(menu + 0x60) = D_L39_0047C620;
    *(void **)(menu + 0x2A4) = menu + 0x778;
    image = func_L39_005B43C8(0x1B, 0x20);
    label_init_0068D808(&image_item.base, D_L39_00247C20, 0.5f, 0.27f, 0.8f, 0.25f);
    image_item.base.type = 4;
    image_item.f4C = image;
    image_item.f48 = 0;
    list_text = func_00381FF0(0x1020);
    list = &list_item;
    list_item.base.type = 0;
    func_L39_0068CD28((u8 *)list, (s32)D_L39_00247C28, 0.5f, 0.635f, 0.78f, 0.37f);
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
    func_L39_00689670(menu, table);
    return menu;
}
/* localdecomp:end func_L39_0068D808 */

LINKER_REMNANT("asm/levels", func_L39_0068D9A8);
