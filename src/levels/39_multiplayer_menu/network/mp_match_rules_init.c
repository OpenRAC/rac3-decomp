#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069F650 */
typedef struct {
    s32 type;
    u8 pad4[0x50 - 4];
} MatchRulesBtn;

typedef struct {
    s32 type;
    u8 pad4[0x48 - 4];
    s32 u0;
    f32 u1;
    s32 v0;
    f32 v1;
    s32 imageId;
    s32 color;
} MatchRulesIcon;

typedef struct {
    s32 type;
    u8 pad4[0x38 - 4];
    s32 x;
    s32 y;
    f32 width;
    f32 height;
    s32 pageId;
    s32 itemCount;
    void *items[16];
    u8 pad90[0x1D0 - 0x90];
} MatchRulesPage;

extern u8 mp_match_rules_methods[];
extern u8 mp_match_rules_empty_text[];
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/* btn_init_0069F650: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void btn_init_0069F650(MatchRulesBtn *item, u8 *text, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    item->type = 1;
}

/* lbl_init_0069F650: (item, text, x, y, id) Prepare the item description. */
static __inline__ void lbl_init_0069F650(MatchRulesIcon *item, u8 *text, f32 x, f32 y, s32 id)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, 0.05f, 0.05f);
    item->type = 0xC;
    item->imageId = id;
    item->u0 = 0;
    item->v0 = 0;
    item->u1 = 1.0f;
    item->v1 = 1.0f;
    item->color = 0x706EC8FF;
}

/* list_init_0069F650: (page) Prepare the page description. */
static __inline__ void list_init_0069F650(MatchRulesPage *page)
{
    page->type = 0;
    mp_menu_item_init((u8 *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->x = 0;
    page->y = 0;
    page->width = 1.0f;
    page->height = 1.0f;
}

/* mp_match_rules_init: (screen) Screen 39 (match rules). Build eight rule lines and the
 * corresponding strip of weapon icons. Return the initialized screen. */
void *mp_match_rules_init(u8 *const screen)
{
    MatchRulesBtn lines[8];
    MatchRulesIcon weaponIcons[8];
    MatchRulesPage page;
    u8 *caption;

    mp_menu_init(screen);
    *(void **)(screen + 0x60) = mp_match_rules_methods;
    *(u8 **)(screen + 0x2A4) = screen + 0x2CC;
    caption = mp_match_rules_empty_text;

    btn_init_0069F650(&lines[0], caption, 0.502f, 0.24129999f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[1], caption, 0.502f, 0.2999f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[2], caption, 0.502f, 0.3585f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[3], caption, 0.502f, 0.41709998f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[4], caption, 0.502f, 0.4757f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[5], caption, 0.502f, 0.53429997f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[6], caption, 0.502f, 0.5929f, 0.435f, 0.05f);
    btn_init_0069F650(&lines[7], caption, 0.502f, 0.6515f, 0.435f, 0.05f);

    lbl_init_0069F650(&weaponIcons[0], caption, 0.338875f, 0.7101f, 0xED32);
    lbl_init_0069F650(&weaponIcons[1], caption, 0.44762498f, 0.7101f, 0xED2E);
    lbl_init_0069F650(&weaponIcons[2], caption, 0.55637497f, 0.7101f, 0xED31);
    lbl_init_0069F650(&weaponIcons[3], caption, 0.66512495f, 0.7101f, 0xED2F);
    lbl_init_0069F650(&weaponIcons[4], caption, 0.338875f, 0.7687f, 0xED4F);
    lbl_init_0069F650(&weaponIcons[5], caption, 0.44762498f, 0.7687f, 0xED2D);
    lbl_init_0069F650(&weaponIcons[6], caption, 0.55637497f, 0.7687f, 0xEA77);
    lbl_init_0069F650(&weaponIcons[7], caption, 0.66512495f, 0.7687f, 0xEA69);

    list_init_0069F650(&page);
    page.itemCount = 0x10;
    page.items[0] = &lines[0];
    page.items[1] = &lines[1];
    page.items[2] = &lines[2];
    page.items[5] = &lines[3];
    page.items[4] = &lines[4];
    page.items[3] = &lines[5];
    page.items[6] = &lines[6];
    page.items[7] = &lines[7];
    page.items[8] = &weaponIcons[0];
    page.items[9] = &weaponIcons[1];
    page.items[10] = &weaponIcons[2];
    page.items[11] = &weaponIcons[3];
    page.items[12] = &weaponIcons[4];
    page.items[13] = &weaponIcons[5];
    page.items[14] = &weaponIcons[6];
    page.items[15] = &weaponIcons[7];
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_0069F650 */

LINKER_REMNANT("asm/levels", func_L39_0069FD08);
