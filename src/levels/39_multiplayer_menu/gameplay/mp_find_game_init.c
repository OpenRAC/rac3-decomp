#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct { char pad[0x70]; char *f70; } T;

LINKER_REMNANT("asm/levels", func_L39_006A0E68);

/* localdecomp:start func_L39_006A0E80 */
typedef struct { s32 type; u8 pad04[0x34]; f32 x, y, width, height; } FindGameItem;
typedef struct {
    FindGameItem base;
    s32 pageId, itemCount;
    void *items[13];
    u8 pad84[0x14C];
} FindGamePage;
typedef struct {
    FindGameItem base;
    s32 choiceCount;
    void *choices;
    s32 selection;
    u8 pad54[0x1C];
} FindGameChoice;
typedef struct { FindGameItem base; u8 pad48[8]; } FindGameSmall;
typedef struct { FindGameItem base; char text[80]; u8 pad98[8]; } FindGameLabel;
typedef struct {
    FindGameItem base;
    s32 listMode, firstRow;
    char *rowText;
    s32 visibleRows;
    s32 rowCount, scroll;
    s32 selection;
    s32 rowOffset;
    u8 pad68[8];
} FindGameChoice7;
typedef struct {
    FindGameItem base;
    f32 u0, u1, v0, v1;
    s32 imageId;
    u32 color;
} FindGameChoice8;
extern u8 mp_find_game_methods[];
/* The option list and five captions share the same empty string. The
 * one-byte hint lets Ps2EeAs expand the caption addresses relative to $gp
 * while the list uses a full address, as in `mp_ignore_list_screen_init`. */
__asm__(".extern D_L39_002485E0, 1");
extern char mp_find_game_empty_text[];
extern char mp_find_game_capacity_2_text[];
extern char mp_find_game_capacity_3_text[];
extern char mp_find_game_capacity_4_text[];
extern char mp_find_game_capacity_5_text[];
extern char mp_find_game_capacity_6_text[];
extern char mp_find_game_capacity_7_text[];
extern char mp_find_game_capacity_8_text[];
extern void *mp_menu_init(void *);
extern void *mp_game_settings_create(void *);
extern char *text_get(s32);
extern void mp_strncpy(void *, void *, s32);
extern void mp_menu_item_init(void *, char *, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

/* base_006A0E80: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void base_006A0E80(FindGameItem *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init(item, text, x, y, width, height);
}

/* select_006A0E80: (item, text, y, count, options) Prepare the choice list description and
 * return its address. */
static __inline__ FindGameChoice *select_006A0E80(FindGameChoice *item, char *text, f32 y, s32 count, void *options) {
    base_006A0E80(&item->base, text, 0.10500002f, y, 0.39f, 0.05f);
    item->base.type = 3;
    item->choiceCount = count;
    item->choices = options;
    item->selection = 0;
    return item;
}

/* small_006A0E80: (item, text, x, y, width, height) Prepare the label description and return
 * its address. */
static __inline__ FindGameSmall *small_006A0E80(FindGameSmall *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    base_006A0E80(&item->base, text, x, y, width, height);
    item->base.type = 1;
    return item;
}

/* text_006A0E80: (item, label, x, y, width, height, value) Prepare the text display description
 * and return its address. */
static __inline__ FindGameLabel *text_006A0E80(FindGameLabel *item, char *label, f32 x, f32 y, f32 width, f32 height, char *value) {
    base_006A0E80(&item->base, label, x, y, width, height);
    item->base.type = 7;
    if (value) {
        mp_strncpy(item->text, value, 79);
        item->text[79] = 0;
    } else item->text[0] = 0;
    return item;
}

/* spin_006A0E80: (item, text, label, x, y, width, height, limit, selection) Prepare the
 * scrolling list description. */
static __inline__ void spin_006A0E80(FindGameChoice7 *item, char *text, char *label, f32 x, f32 y, f32 width, f32 height, s32 limit, s32 selection) {
    base_006A0E80(&item->base, text, x, y, width, height);
    item->rowText = label;
    item->base.type = 5;
    item->listMode = 0;
    item->firstRow = 0;
    item->visibleRows = limit;
    item->rowCount = 0;
    item->scroll = 0;
    item->selection = selection;
    item->rowOffset = 0;
}

/* cell_006A0E80: (item, text, x, y, width, height, id, color, lo, hi) Prepare the image cell
 * description. */
static __inline__ void cell_006A0E80(FindGameChoice8 *item, char *text, f32 x, f32 y, f32 width, f32 height, s32 id, u32 color, f32 lo, f32 hi) {
    base_006A0E80(&item->base, text, x, y, width, height);
    item->base.type = 12;
    item->imageId = id;
    item->u0 = lo;
    item->v0 = lo;
    item->u1 = hi;
    item->v1 = hi;
    item->color = color;
}

/* root_006A0E80: (item) Prepare the item description. */
static __inline__ void root_006A0E80(FindGamePage *item) {
    base_006A0E80(&item->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->pageId = 46;
    item->itemCount = 0;
    item->base.x = 0.0f;
    item->base.y = 0.0f;
    item->base.width = 1.0f;
    item->base.height = 1.0f;
}

/* The option lists are initialised with string lookups before the widgets.
 * The menu constructor copies the completed widget tree from this frame. */
/* mp_find_game_init: (screen) Screen 15 (Find Game). Build the search fields, four skill
 * markers and the game list. Keep three sets of filters. Return the initialized screen. */
void *mp_find_game_init(u8 *screen) {
    mp_menu_init(screen);
    *(void **)(screen + 0x60) = mp_find_game_methods;
    mp_game_settings_create(screen + 0x10C4);
    mp_game_settings_create(screen + 0x1298);
    mp_game_settings_create(screen + 0x146C);
    *(void **)(screen + 0x2A4) = screen + 0x1644;
    {
        char *mapNames[11] = { text_get(0xFBF), text_get(0xBB1), text_get(0xBB2), text_get(0xDA),
                        text_get(0xBB4), text_get(0xD8), text_get(0xD4), text_get(0x18C4),
                        text_get(0x18C5), text_get(0x18C6), text_get(0x18C7) };
        char *modeNames[4] = { text_get(0xFBF), text_get(0x1024), text_get(0x10E2), text_get(0x1026) };
        char *ruleNames[2] = { text_get(0x116C), text_get(0xF67) };
        char *cityLabel[1] = { mp_find_game_empty_text };
        char *capacities[8] = { text_get(0xFBF), mp_find_game_capacity_2_text, mp_find_game_capacity_3_text, mp_find_game_capacity_4_text, mp_find_game_capacity_5_text,
                       mp_find_game_capacity_6_text, mp_find_game_capacity_7_text, mp_find_game_capacity_8_text };
        FindGameChoice rules;
        FindGameChoice map;
        FindGameChoice mode;
        FindGameLabel skill;
        FindGameChoice capacity;
        FindGameChoice city;
        FindGameSmall search;
        FindGameSmall heading;
        FindGameChoice7 games;
        FindGameChoice8 starOne;
        FindGameChoice8 starTwo;
        FindGameChoice8 starThree;
        FindGameChoice8 starFour;
        FindGamePage root;

        select_006A0E80(&rules, text_get(0xFEA), 0.20383331f, 2, ruleNames);
        select_006A0E80(&map, text_get(0xFBA), 0.3055f, 11, mapNames);
        select_006A0E80(&mode, text_get(0xFBB), 0.40716666f, 4, modeNames);
        text_006A0E80(&skill, text_get(0x160B), 0.10500002f, 0.50883335f, 0.39f, 0.05f,
                      text_get(0xFBF));
        select_006A0E80(&capacity, text_get(0xFB8), 0.6105f, 8, capacities);
        select_006A0E80(&city, text_get(0x116C), 0.71216667f, 1, cityLabel);
        small_006A0E80(&search, text_get(0x10E9), 0.3f, 0.82f, 0.39f, 0.05f);
        small_006A0E80(&heading, text_get(0x10EA), 0.715f, 0.19f, 1.0f, 1.0f);
        spin_006A0E80(&games, mp_find_game_empty_text, text_get(0x1016), 0.716f, 0.52f, 0.36f, 0.6f, 12, -1);
        cell_006A0E80(&starOne, mp_find_game_empty_text, 0.48f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&starTwo, mp_find_game_empty_text, 0.445f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&starThree, mp_find_game_empty_text, 0.405f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&starFour, mp_find_game_empty_text, 0.37f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        root_006A0E80(&root);
        root.itemCount = 13;
        root.items[0] = &rules;
        root.items[1] = &map;
        root.items[2] = &mode;
        root.items[3] = &skill;
        root.items[4] = &capacity;
        root.items[5] = &city;
        root.items[6] = &search;
        root.items[7] = &heading;
        root.items[8] = &games;
        root.items[9] = &starOne;
        root.items[10] = &starTwo;
        root.items[11] = &starThree;
        root.items[12] = &starFour;
        mp_menu_build_items(screen, &root);
    }
    screen[0x2A8] = 0;
    *(s32 *)(screen + 0x2B0) = 0;
    *(s32 *)(screen + 0x2B4) = 0;
    *(s32 *)(screen + 0x1640) = 0;
    return screen;
}
/* localdecomp:end func_L39_006A0E80 */

LINKER_REMNANT("asm/levels", func_L39_006A1728);

/* localdecomp:start func_L39_006A1730 */
void mp_menu_destroy(void *, s32);
void mp_game_settings_dispose(void *, s32);
extern u8 mp_find_game_methods[];

/* mp_find_game_destroy: (screen, flags) Release all three filter sets in reverse order and
 * forward the destruction flags. */
void mp_find_game_destroy(void *screen, s32 flags) {
    *(void **)((u8 *)screen + 0x60) = mp_find_game_methods;
    mp_game_settings_dispose(screen + 0x146C, 2);
    mp_game_settings_dispose(screen + 0x1298, 2);
    mp_game_settings_dispose(screen + 0x10C4, 2);
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006A1730 */
