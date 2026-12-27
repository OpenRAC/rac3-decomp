#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_0068C4E0.c, which this file was cut from */
void mp_strncpy(s32, s32, s32);

/* localdecomp:start func_L39_0068CDA8 */
extern void mp_menu_item_init(u8 *menu, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_strncpy(s32, s32, s32);
extern u8 mp_rules_screen_vtable[];
extern void *mp_menu_init(void *);
extern void mp_menu_build_items(void *, void *);
extern s32 mp_rules_empty_text[];
__asm__(".extern D_001DC480_sda, 4");
extern f32 D_001DC480_sda;
__asm__(".extern D_001DC484_sda, 4");
extern f32 D_001DC484_sda;
__asm__(".extern D_001DC488_sda, 4");
extern f32 D_001DC488_sda;
__asm__(".extern D_001DC48C_sda, 4");
extern f32 D_001DC48C_sda;
__asm__(".extern D_001DC490_sda, 4");
extern f32 D_001DC490_sda;

typedef struct {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} MpRulesItemHeader;
typedef struct {
    MpRulesItemHeader h;
    char text[0x50];
    u8 pad98[0x8];
} MpRulesTextRowDesc;
typedef struct {
    MpRulesItemHeader h;
    s32 unk_48;
    s32 count;
    void *items[0x60];
} MpRulesItemPage;

/*
 * Constructs a menu item of type 0 with its text and rectangle (`mp_menu_item_init`) and returns
 * it. The rows are filled in when the screen opens.
 */
static __inline__ struct MpMenuItemRecord *item_0068CDA8(struct MpMenuItemRecord *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->item = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    return item;
}

/* Constructs a text row item (type 7) and copies the string into it, at most 0x4F characters (an
   empty string when the pointer is 0); returns the item. */
static __inline__ MpRulesTextRowDesc *text_0068CDA8(MpRulesTextRowDesc *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item_0068CDA8(item, text, x, y, width, height);
    item->h.type = 7;
    if (text != 0) {
        mp_strncpy((s32)item->text, text, 0x4F);
        item->text[0x4F] = 0;
    } else {
        item->text[0] = 0;
    }
    return item;
}

/* Builds the rules screen. */
void *mp_rules_screen_init(struct MpStatsScreen *menu)
{
    MpRulesTextRowDesc row0, row1, row2, row3, row4, row5;
    MpRulesItemPage item_table;
    MpRulesTextRowDesc *row1_item, *row2_item, *row3_item, *row4_item, *row5_item;
    MpRulesItemPage *table;
    f32 x, y, width;

    mp_menu_init(menu);
    x = D_001DC480_sda;
    y = D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.5f * 0.125f;
    width = D_001DC488_sda - (D_001DC490_sda + D_001DC490_sda);
    menu->unk_60 = mp_rules_screen_vtable;
    menu->unk_2A4 = menu->unk_2C4;
    text_0068CDA8(&row0, (s32)mp_rules_empty_text, x, y, width, 0.05f);
    row1_item = text_0068CDA8(&row1, (s32)mp_rules_empty_text, D_001DC480_sda,
                  D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.5f * 0.125f,
                  D_001DC488_sda - (D_001DC490_sda + D_001DC490_sda), 0.05f);
    row2_item = text_0068CDA8(&row2, (s32)mp_rules_empty_text, D_001DC480_sda,
                  D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -1.5f * 0.125f,
                  D_001DC488_sda - (D_001DC490_sda + D_001DC490_sda), 0.05f);
    row3_item = text_0068CDA8(&row3, (s32)mp_rules_empty_text, D_001DC480_sda,
                  D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -0.5f * 0.125f,
                  D_001DC488_sda - (D_001DC490_sda + D_001DC490_sda), 0.05f);
    row4_item = text_0068CDA8(&row4, (s32)mp_rules_empty_text, D_001DC480_sda,
                  D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * 0.5f * 0.125f,
                  D_001DC488_sda - (D_001DC490_sda + D_001DC490_sda), 0.05f);
    row5_item = text_0068CDA8(&row5, (s32)mp_rules_empty_text, D_001DC480_sda,
                  D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * 1.5f * 0.125f,
                  D_001DC488_sda - (D_001DC490_sda + D_001DC490_sda), 0.05f);

    table = &item_table;
    item_0068CDA8(table, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    table->unk_48 = 0x2E;
    item_table.count = 0;
    item_table.h.x = 0;
    item_table.h.y = 0;
    table->h.w = 1.0f;
    table->h.h = 1.0f;
    item_table.items[0] = &row0;
    item_table.items[1] = row1_item;
    item_table.items[2] = row2_item;
    item_table.items[3] = row3_item;
    item_table.items[4] = row4_item;
    item_table.items[5] = row5_item;
    item_table.count = 6;
    mp_menu_build_items(menu, table);
    return menu;
}
/* localdecomp:end func_L39_0068CDA8 */

LINKER_REMNANT("asm/levels", func_L39_0068D1C0);
