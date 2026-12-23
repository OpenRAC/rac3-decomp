#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006C99F0.c, which this file was cut from */
s32 level_sound_play_now(s32, s32, s32);
extern s32 *mp_lobby_context;
extern u8 *mp_menu_manager;

/* localdecomp:start func_L39_006CA2C0 */
typedef struct TitledListItem {
    s32 type;
    u8 name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 textMode;
    s32 count;
} TitledListItem;

typedef struct TitledListPage {
    TitledListItem base;
    TitledListItem *items[0x60];
} TitledListPage;

__asm__(".extern D_001DE230_sda, 4");
__asm__(".extern D_001DE234_sda, 4");
__asm__(".extern D_001DE238_sda, 4");
__asm__(".extern D_001DE23C_sda, 4");
__asm__(".extern D_001DE240_sda, 4");
extern f32 D_001DE230_sda;
extern f32 D_001DE234_sda;
extern f32 D_001DE238_sda;
extern f32 D_001DE23C_sda;
extern f32 D_001DE240_sda;
extern u8 mp_titled_list_empty_text[];
extern u8 mp_titled_list_methods[];
void *mp_menu_init(void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void mp_menu_build_items(void *, void *);

/* base_init_006CA2C0: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void base_init_006CA2C0(TitledListItem *item, s32 text, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* item_init_006CA2C0: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void item_init_006CA2C0(TitledListItem *item, s32 text, f32 x, f32 y, f32 width, f32 height)
{
    base_init_006CA2C0(item, text, x, y, width, height);
    item->type = 1;
}

/* group_init_006CA2C0: (page) Prepare the page description. */
static __inline__ void group_init_006CA2C0(TitledListPage *page)
{
    base_init_006CA2C0(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->base.textMode = 0x2E;
    page->base.count = 0;
    page->base.x = 0.0f;
    page->base.y = 0.0f;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_titled_list_init: (screen) Screen 37 (Titled List). Build a heading and six visible
 * choices for the generic list dialog. Return the initialized screen. */
u8 *mp_titled_list_init(u8 *screen)
{
    TitledListItem items[7];
    TitledListPage page;
    f32 x, y, width;

    mp_menu_init(screen);
    x = D_001DE230_sda;
    y = D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * -3.0f / 7.0f;
    width = D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda);
    *(u8 **)(screen + 0x60) = mp_titled_list_methods;
    *(u8 **)(screen + 0x2A4) = screen + 0x6B8;
    *(s32 *)(screen + 0x6A8) = 0;
    *(s32 *)(screen + 0x6AC) = 0;
    *(s32 *)(screen + 0x6B0) = 0;

    item_init_006CA2C0(&items[0], (s32)mp_titled_list_empty_text, x, y, width, 0.05f);
    item_init_006CA2C0(&items[1], (s32)mp_titled_list_empty_text, D_001DE230_sda - D_001DE238_sda * 0.5f + D_001DE240_sda,
                       D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * -2.0f / 7.0f,
                       D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda), 0.05f);
    item_init_006CA2C0(&items[2], (s32)mp_titled_list_empty_text, D_001DE230_sda - D_001DE238_sda * 0.5f + D_001DE240_sda,
                       D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * -1.0f / 7.0f,
                       D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda), 0.05f);
    item_init_006CA2C0(&items[3], (s32)mp_titled_list_empty_text, D_001DE230_sda - D_001DE238_sda * 0.5f + D_001DE240_sda,
                       D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * 0.0f / 7.0f,
                       D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda), 0.05f);
    item_init_006CA2C0(&items[4], (s32)mp_titled_list_empty_text, D_001DE230_sda - D_001DE238_sda * 0.5f + D_001DE240_sda,
                       D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * 1.0f / 7.0f,
                       D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda), 0.05f);
    item_init_006CA2C0(&items[5], (s32)mp_titled_list_empty_text, D_001DE230_sda - D_001DE238_sda * 0.5f + D_001DE240_sda,
                       D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * 2.0f / 7.0f,
                       D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda), 0.05f);
    item_init_006CA2C0(&items[6], (s32)mp_titled_list_empty_text, D_001DE230_sda - D_001DE238_sda * 0.5f + D_001DE240_sda,
                       D_001DE234_sda + (D_001DE23C_sda - D_001DE240_sda) * 3.0f / 7.0f,
                       D_001DE238_sda - (D_001DE240_sda + D_001DE240_sda), 0.05f);
    group_init_006CA2C0(&page);
    page.items[0] = &items[0];
    page.items[1] = &items[1];
    page.items[2] = &items[2];
    page.items[3] = &items[3];
    page.items[4] = &items[4];
    page.items[5] = &items[5];
    page.items[6] = &items[6];
    page.base.count = 7;
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_006CA2C0 */

LINKER_REMNANT("asm/levels", func_L39_006CA6C0);
