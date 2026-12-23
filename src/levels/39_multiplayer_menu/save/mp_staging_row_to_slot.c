#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/save/mp_staging_row_to_slot.h"

/* localdecomp:start func_L39_006C46F0 */
typedef struct {
    u8 name[8][16];
    u8 pad[0x60];
    s16 clients[8];
} StagingClientsData;
extern StagingClientsData *mp_match_settings_ptr;
extern s32 mp_strcmp(s32, s32);

/* mp_staging_row_to_slot: (screen, row) Return the occupied match slot with the row's displayed
 * name, or -1 if none matches. */
s32 mp_staging_row_to_slot(u8 *screen, s32 row) {
    u8 *name;
    s32 i;
    row += 15;
    screen += row * 4;
    name = *(u8 **)(screen + 0x110) + 0x14;
    for (i = 0; i < 8; i++) {
        StagingClientsData *settings = mp_match_settings_ptr;
        if (settings == 0) continue;
        if (settings->clients[i] == -1) continue;
        if (mp_strcmp((s32)name, (s32)settings->name[i]) == 0) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_006C46F0 */

/* localdecomp:start func_L39_006C4788 */
extern s32 net_client_index[];

/* mp_staging_local_row: (screen, localIndex) Return the compacted row for this console's nth
 * player or -1 if absent. */
s32 mp_staging_local_row(s32 screen, s32 localIndex) {
    s32 row;
    s32 i;
    if (mp_match_settings_ptr == 0) {
        return -1;
    }
    row = -1;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->clients[i] != -1) {
            row++;
        }
        if (mp_match_settings_ptr->clients[i] == net_client_index[0]) {
            if (localIndex == 0) {
                return row;
            }
            localIndex--;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_006C4788 */

LINKER_REMNANT("asm/levels", func_L39_006C47F8);

/* localdecomp:start func_L39_006C4818 */
typedef struct {
    s32 type;
    u8 pad4[0x44];
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} StatsLabel;
typedef struct {
    s32 type;
    u8 pad4[0x44];
    u8 str[0x50];
    u8 pad98[8];
} StatsLabel3;
typedef struct {
    s32 type;
    u8 pad4[0x44];
    s32 listMode;
    s32 firstRow;
    u8 *rowText;
    s32 visibleRows;
    s32 rowCount;
    s32 scroll;
    s32 selection;
    s32 rowOffset;
    u8 pad68[8];
} StatsChoice;
typedef struct {
    s32 type;
    u8 pad4[0x34];
    s32 x;
    s32 y;
    f32 width;
    f32 height;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} StatsPage;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
} StatsWidgetMethods;
extern void mp_menu_init(u8 *);
extern void mp_menu_item_init(void *, u8 *, f32, f32, f32, f32);
extern u8 *text_get(s32);
extern void mp_strncpy(u8 *, u8 *, s32);
extern void mp_menu_build_items(u8 *, StatsPage *);
extern u8 mp_stats_methods[];
extern u8 mp_stats_blank_cell[];
__asm__(".extern D_001DE008_sda, 4");
extern s32 mp_stats_tab_labels[] __attribute__((section(".sdata")));
__asm__(".extern D_001DDF18_sda, 4");
extern f32 D_001DDF18_sda;
__asm__(".extern D_001DDF1C_sda, 4");
extern f32 D_001DDF1C_sda;
__asm__(".extern D_001DDF20_sda, 4");
extern f32 D_001DDF20_sda;
__asm__(".extern D_001DDF24_sda, 4");
extern f32 D_001DDF24_sda;
__asm__(".extern D_001DDF28_sda, 4");
extern f32 D_001DDF28_sda;
__asm__(".extern D_001DDF2C_sda, 4");
extern f32 D_001DDF2C_sda;
__asm__(".extern D_001DDF30_sda, 4");
extern f32 D_001DDF30_sda;
__asm__(".extern D_001DDF34_sda, 4");
extern f32 D_001DDF34_sda;
__asm__(".extern D_001DDFC8_sda, 4");
extern f32 D_001DDFC8_sda;


/* base_006C4818: (item, text, x, y, width, height) Prepare the item description. */
static __inline__ void base_006C4818(void *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    *(s32 *)item = 0;
    mp_menu_item_init(item, text, x, y, width, height);
}

/* plain_006C4818: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void plain_006C4818(StatsLabel *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    base_006C4818(item, text, x, y, width, height);
    item->type = 1;
}

/* label_006C4818: (item, text, x, y, width, height, content) Prepare the text display
 * description. */
static __inline__ void label_006C4818(StatsLabel3 *item, u8 *text, f32 x, f32 y, f32 width, f32 height, u8 *content) {
    base_006C4818(item, text, x, y, width, height);
    item->type = 7;
    if (content != 0) {
        mp_strncpy(item->str, content, 0x4F);
        item->str[0x4F] = 0;
    } else {
        item->str[0] = 0;
    }
}

/* box_006C4818: (item, text, x, y, width, height, selection) Prepare the image panel
 * description. */
static __inline__ void box_006C4818(StatsLabel *item, u8 *text, f32 x, f32 y, f32 width, f32 height, s32 selection) {
    base_006C4818(item, text, x, y, width, height);
    item->type = 4;
    item->imageIndex = selection;
    item->textMode = 0;
}

/* list_006C4818: (item, text, x, y, width, height, content, rows, selection) Prepare the
 * scrolling list description. */
static __inline__ void list_006C4818(StatsChoice *item, u8 *text, f32 x, f32 y, f32 width, f32 height, u8 *content, s32 rows, s32 selection) {
    base_006C4818(item, text, x, y, width, height);
    item->type = 5;
    item->listMode = 0;
    item->firstRow = 0;
    item->rowText = content;
    item->visibleRows = rows;
    item->rowCount = 0;
    item->scroll = 0;
    item->selection = selection;
    item->rowOffset = 0;
}

/* page_006C4818: (page) Prepare the page description. */
static __inline__ void page_006C4818(StatsPage *page) {
    base_006C4818(page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->x = 0;
    page->y = 0;
    page->width = 1.0f;
    page->height = 1.0f;
}

/* mp_stats_init: (storage) Screen 35 (Stats). Build leaderboard panels, category choices and
 * result rows. Return the initialized screen. */
u8 *mp_stats_init(s32 storage) {
    u8 *screen = (u8 *)storage;
    StatsLabel categories[8];
    StatsChoice statList;
    StatsLabel3 title;
    StatsLabel box0;
    StatsLabel box1;
    StatsLabel3 captions[5];
    StatsLabel names[10];
    StatsLabel values[10];
    StatsPage page;
    f32 x;
    f32 y;
    f32 step;
    s32 rows = 0xD;

    mp_menu_init(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0xD54;
    *(u8 **)(screen + 0x60) = mp_stats_methods;
    x = 0.292f;
    step = 0.05f;
    plain_006C4818(&categories[0], text_get(0x18B7), x, 0.19f, 0.4f, 0.05f);
    y = 0.264f;
    plain_006C4818(&categories[1], text_get(mp_stats_tab_labels[0]), x, y, 0.4f, 0.05f);
    y += step;
    plain_006C4818(&categories[2], text_get(mp_stats_tab_labels[1]), x, y, 0.4f, 0.05f);
    y += step;
    plain_006C4818(&categories[3], text_get(mp_stats_tab_labels[2]), x, y, 0.4f, 0.05f);
    y += step;
    plain_006C4818(&categories[4], text_get(mp_stats_tab_labels[3]), x, y, 0.4f, 0.05f);
    y += step;
    plain_006C4818(&categories[5], text_get(mp_stats_tab_labels[4]), x, y, 0.4f, 0.05f);
    y += step;
    plain_006C4818(&categories[6], text_get(mp_stats_tab_labels[5]), x, y, 0.4f, 0.05f);
    y += step;
    plain_006C4818(&categories[7], text_get(mp_stats_tab_labels[6]), x, y, 0.4f, 0.05f);
    y += step;
    list_006C4818(&statList, mp_stats_blank_cell, 0.37f, 0.67f, 0.31f, 1.0f, mp_stats_blank_cell, rows, -1);
    label_006C4818(&title, mp_stats_blank_cell, 0.3f, 0.18f, 0.4f, 0.05f, mp_stats_blank_cell);
    box_006C4818(&box0, mp_stats_blank_cell, D_001DDF18_sda, D_001DDF1C_sda, D_001DDF20_sda, D_001DDF24_sda, 6);
    box_006C4818(&box1, mp_stats_blank_cell, D_001DDF28_sda, D_001DDF2C_sda, D_001DDF30_sda, D_001DDF34_sda, 0x49);
    label_006C4818(&captions[0], mp_stats_blank_cell, 0.71f, 0.18f, 0.2f, 0.05f, text_get(0xF89));
    label_006C4818(&captions[1], mp_stats_blank_cell, 0.893f, 0.18f, 0.2f, 0.05f, text_get(0x133F));
    label_006C4818(&captions[2], mp_stats_blank_cell, 0.71f, 0.23f, 0.2f, 0.05f, mp_stats_blank_cell);
    label_006C4818(&captions[3], mp_stats_blank_cell, 0.515f, 0.77f, 0.2f, 0.05f, mp_stats_blank_cell);
    label_006C4818(&captions[4], mp_stats_blank_cell, 0.515f, 0.82f, 0.2f, 0.05f, mp_stats_blank_cell);
    x = 0.523f;
    y = 0.28f;
    step = D_001DDFC8_sda;
    plain_006C4818(&names[0], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[1], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[2], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[3], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[4], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[5], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[6], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[7], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[8], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&names[9], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    x = 0.89f;
    y = 0.28f;
    step = D_001DDFC8_sda;
    plain_006C4818(&values[0], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[1], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[2], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[3], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[4], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[5], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[6], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[7], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[8], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    plain_006C4818(&values[9], mp_stats_blank_cell, x, y, 0.2f, 0.05f);
    y += step;
    page_006C4818(&page);
    page.itemCount = 0x25;
    page.items[0] = &categories[1];
    page.items[1] = &categories[2];
    page.items[2] = &categories[3];
    page.items[3] = &categories[4];
    page.items[4] = &categories[5];
    page.items[5] = &categories[6];
    page.items[6] = &categories[7];
    page.items[7] = &statList;
    page.items[11] = &title;
    page.items[8] = &captions[0];
    page.items[9] = &captions[1];
    page.items[12] = &captions[2];
    page.items[14] = &captions[4];
    page.items[13] = &captions[3];
    page.items[10] = &categories[0];
    page.items[15] = &names[0];
    page.items[16] = &names[1];
    page.items[17] = &names[2];
    page.items[18] = &names[3];
    page.items[19] = &names[4];
    page.items[20] = &names[5];
    page.items[21] = &names[6];
    page.items[22] = &names[7];
    page.items[23] = &names[8];
    page.items[24] = &names[9];
    page.items[25] = &values[0];
    page.items[26] = &values[1];
    page.items[27] = &values[2];
    page.items[28] = &values[3];
    page.items[29] = &values[4];
    page.items[30] = &values[5];
    page.items[31] = &values[6];
    page.items[32] = &values[7];
    page.items[33] = &values[8];
    page.items[34] = &values[9];
    page.items[35] = &box0;
    page.items[36] = &box1;
    mp_menu_build_items(screen, &page);
    *(s32 *)(screen + 0x2A8) = 0;
    screen[0x2B4] = 0;
    {
        u8 *item = *(u8 **)(screen + 0x128);
        (*(StatsWidgetMethods **)(item + 0x60))->setState(item, 0, 0);
    }
    *(s32 *)(screen + 0xD50) = 5;
    *(s32 *)(screen + 0xBA8) = 1;
    *(s32 *)(screen + 0xBAC) = 0x7FFFFFFF;
    screen[0xB61] = 0;
    screen[0xB60] = 0;
    screen[0xBB0] = 0;
    *(s32 *)(screen + 0xB68) = 0;
    *(s32 *)(screen + 0xB64) = 0;
    return screen;
}
/* localdecomp:end func_L39_006C4818 */

LINKER_REMNANT("asm/levels", func_L39_006C5510);
