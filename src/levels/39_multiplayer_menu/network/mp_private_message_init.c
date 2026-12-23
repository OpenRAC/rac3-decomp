#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B63B8 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} PrivateMessageItem;
typedef struct {
    PrivateMessageItem base;
    u8 pad50[0x450 - 0x50];
} PrivateMessageData;
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
    s32 pageId;
    s32 itemCount;
    void *items[6];
    u8 pad68[0x1D0 - 0x68];
} PrivateMessagePage;
extern char mp_private_message_empty_text[];
extern int mp_private_message_methods[];
extern void *text_get(s32);
extern void *mp_menu_init(void *);
void mp_menu_item_init(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void mp_menu_build_items(void *, void *);

/* lab_006B63B8: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006B63B8(PrivateMessageItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* A_init_006B63B8: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006B63B8(PrivateMessageItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006B63B8(item, text, x, y, width, height);
    item->type = 1;
}

/* B_init_006B63B8: (item) Prepare the text panel description. */
static __inline__ void B_init_006B63B8(PrivateMessageData *item) {
    lab_006B63B8(&item->base, mp_private_message_empty_text, 0.5f, 0.52f, 0.42f, 0.3f);
    item->base.type = 9;
    item->base.textMode = 0;
}

/* Z_init_006B63B8: (page) Prepare the page description. */
static __inline__ void Z_init_006B63B8(PrivateMessagePage *page) {
    lab_006B63B8((PrivateMessageItem *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->x = 0;
    page->y = 0;
    page->width = 1.0f;
    page->height = 1.0f;
}

/* mp_private_message_init: (storage) Screen 28 (Private Message). Create the heading, message
 * panel and four alternative actions. Return the initialized screen. */
void *mp_private_message_init(s32 storage) {
    u8 *screen = (u8 *)storage;
    PrivateMessageItem title;
    PrivateMessageData message;
    PrivateMessageItem compose;
    PrivateMessageItem accept;
    PrivateMessageItem alternate;
    PrivateMessageItem lastAction;
    PrivateMessagePage page;

    mp_menu_init(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x320;
    *(int **)(screen + 0x60) = mp_private_message_methods;

    A_init_006B63B8(&title, text_get(0xFE0), 0.5f, 0.33f, 1.0f, 1.0f);
    B_init_006B63B8(&message);
    A_init_006B63B8(&compose, text_get(0xFE3), 0.4f, 0.68f, 1.0f, 1.0f);
    A_init_006B63B8(&accept, text_get(0x1030), 0.6f, 0.68f, 1.0f, 1.0f);
    A_init_006B63B8(&alternate, text_get(0xFFD), 0.4f, 0.68f, 1.0f, 1.0f);
    A_init_006B63B8(&lastAction, text_get(0x1185), 0.6f, 0.68f, 1.0f, 1.0f);
    Z_init_006B63B8(&page);
    page.items[0] = &title;
    page.items[1] = &message;
    page.items[2] = &compose;
    page.items[3] = &accept;
    page.items[4] = &alternate;
    page.items[5] = &lastAction;
    page.itemCount = 6;
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_006B63B8 */

LINKER_REMNANT("asm/levels", func_L39_006B6648);
