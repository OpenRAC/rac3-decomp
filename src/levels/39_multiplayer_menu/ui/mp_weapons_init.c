#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0069EB18 */
typedef struct {
    s32 type;
    u8 name[0x34];
    f32 x, y, width, height;
} WeaponsItem;

typedef struct {
    WeaponsItem base;
    f32 u0, u1, v0, v1;
    s32 imageId;
    u32 color;
} WeaponsChoice;

typedef struct {
    WeaponsItem base;
    u8 pad48[8];
} WeaponsData;

typedef struct {
    WeaponsItem base;
    s32 pageId;
    s32 itemCount;
    void *items[9];
    u8 pad74[0x1D0 - 0x74];
} WeaponsPage;

__asm__(".extern D_001DCD74_sda, 4");
__asm__(".extern D_001DCD78_sda, 4");
__asm__(".extern D_001DCD7C_sda, 4");
__asm__(".extern D_001DCD80_sda, 4");
__asm__(".extern D_001DCD84_sda, 4");
__asm__(".extern D_001DCD88_sda, 4");
__asm__(".extern D_001DCD8C_sda, 4");
extern f32 D_001DCD74_sda;
extern f32 D_001DCD78_sda;
extern f32 D_001DCD7C_sda;
extern f32 D_001DCD80_sda;
extern f32 D_001DCD84_sda;
extern f32 D_001DCD88_sda;
extern f32 D_001DCD8C_sda;
extern u8 mp_weapons_empty_text[];
extern u8 mp_weapons_methods[];
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

typedef struct {
    u8 pad0[0x60];
    void *methods;
    u8 pad64[0x2A4 - 0x64];
    void *storage;
    u8 pad2A8[0x2B4 - 0x2A8];
    u8 buf[4];
} WeaponsWidget;

/* lab_0069EB18: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_0069EB18(WeaponsItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* I_init_0069EB18: (item, text, x, y, width, height, tex, color) Prepare the image cell
 * description. */
static __inline__ void I_init_0069EB18(WeaponsChoice *item, void *text, f32 x, f32 y, f32 width, f32 height, s32 tex, u32 color) {
    lab_0069EB18(&item->base, text, x, y, width, height);
    item->base.type = 12;
    item->imageId = tex;
    item->u0 = 0.0f;
    item->v0 = 0.0f;
    item->u1 = 1.0f;
    item->v1 = 1.0f;
    item->color = color;
}

/* A_init_0069EB18: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_0069EB18(WeaponsData *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_0069EB18(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* D_init_0069EB18: (page) Prepare the page description. */
static __inline__ void D_init_0069EB18(WeaponsPage *page) {
    lab_0069EB18(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_weapons_init: (storage) Screen 40 (weapon picker). Arrange the eight weapon images in two
 * rows and add the selected weapon's name. Return the initialized screen. */
void *mp_weapons_init(const s32 storage) {
    WeaponsWidget *screen = (WeaponsWidget *)storage;
    WeaponsChoice item0, item1, item2, item3, item4, item5, item6, item7;
    WeaponsData caption;
    WeaponsPage page;

    mp_menu_init(screen);
    screen->storage = screen->buf;
    screen->methods = mp_weapons_methods;

    I_init_0069EB18(&item0, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * -1.5f * 0.25f,
        D_001DCD78_sda + -(D_001DCD80_sda - D_001DCD8C_sda) / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xED32, 0x706EC8FF);
    I_init_0069EB18(&item1, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * -0.5f * 0.25f,
        D_001DCD78_sda + -(D_001DCD80_sda - D_001DCD8C_sda) / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xED2E, 0x706EC8FF);
    I_init_0069EB18(&item2, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * 0.5f * 0.25f,
        D_001DCD78_sda + -(D_001DCD80_sda - D_001DCD8C_sda) / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xED31, 0x706EC8FF);
    I_init_0069EB18(&item3, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * 1.5f * 0.25f,
        D_001DCD78_sda + -(D_001DCD80_sda - D_001DCD8C_sda) / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xED2F, 0x706EC8FF);
    I_init_0069EB18(&item4, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * -1.5f * 0.25f,
        D_001DCD78_sda + (D_001DCD80_sda - D_001DCD8C_sda) * 0.0f / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xED4F, 0x706EC8FF);
    I_init_0069EB18(&item5, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * -0.5f * 0.25f,
        D_001DCD78_sda + (D_001DCD80_sda - D_001DCD8C_sda) * 0.0f / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xED2D, 0x706EC8FF);
    I_init_0069EB18(&item6, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * 0.5f * 0.25f,
        D_001DCD78_sda + (D_001DCD80_sda - D_001DCD8C_sda) * 0.0f / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xEA77, 0x706EC8FF);
    I_init_0069EB18(&item7, mp_weapons_empty_text,
        D_001DCD74_sda + (D_001DCD7C_sda - D_001DCD8C_sda - D_001DCD8C_sda) * 1.5f * 0.25f,
        D_001DCD78_sda + (D_001DCD80_sda - D_001DCD8C_sda) * 0.0f / 3.0f, D_001DCD84_sda, D_001DCD88_sda, 0xEA69, 0x706EC8FF);
    A_init_0069EB18(&caption, mp_weapons_empty_text, D_001DCD74_sda,
        D_001DCD78_sda + (D_001DCD80_sda - D_001DCD8C_sda) / 3.0f, D_001DCD7C_sda - D_001DCD8C_sda * 2.0f, 0.05f);
    D_init_0069EB18(&page);
    page.itemCount = 9;
    page.items[0] = &item0;
    page.items[1] = &item1;
    page.items[2] = &item2;
    page.items[3] = &item3;
    page.items[4] = &item4;
    page.items[5] = &item5;
    page.items[6] = &item6;
    page.items[7] = &item7;
    page.items[8] = &caption;
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_0069EB18 */

LINKER_REMNANT("asm/levels", func_L39_0069F0F8);
