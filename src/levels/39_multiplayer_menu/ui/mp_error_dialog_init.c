#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006A05F8 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
} ErrorDialogItem;

typedef struct {
    ErrorDialogItem base;
    u8 pad48[8];
} ErrorDialogData;

typedef struct {
    ErrorDialogItem base;
    u8 textMode;
    u8 pad49[0x407];
} ErrorDialogLabel;

typedef struct {
    ErrorDialogItem base;
    s32 pageId;
    s32 itemCount;
    void *items[8];
    u8 pad70[0x1D0 - 0x70];
} ErrorDialogPage;

extern int mp_error_dialog_methods[];
extern char mp_error_dialog_empty_text[];
extern void *mp_menu_init(void *);
extern void *text_get(s32);
extern void mp_menu_item_init(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/* lab_006A05F8: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006A05F8(ErrorDialogItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* A_init_006A05F8: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006A05F8(ErrorDialogData *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A05F8(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* L_init_006A05F8: (item, text, x, y, width, height) Prepare the text panel description. */
static __inline__ void L_init_006A05F8(ErrorDialogLabel *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A05F8(&item->base, text, x, y, width, height);
    item->base.type = 9;
    item->textMode = 0;
}

/* D_init_006A05F8: (page) Prepare the page description. */
static __inline__ void D_init_006A05F8(ErrorDialogPage *page) {
    lab_006A05F8(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_error_dialog_init: (storage) Screen 14 (error dialog). Build the title, message and button
 * row and invalidate the seven element ids. Return the initialized screen. */
void *mp_error_dialog_init(s32 storage) {
    u8 *screen = (u8 *)storage;
    ErrorDialogData title;
    ErrorDialogLabel list;
    ErrorDialogData yes, no, ok, cancel, retry, lastButton;
    ErrorDialogPage page;

    mp_menu_init(screen);
    *(u8 **)(screen + 0x2A4) = screen + 0x2D0;
    *(int **)(screen + 0x60) = mp_error_dialog_methods;

    A_init_006A05F8(&title, text_get(0xFDE), 0.5f, 0.41f, 1.0f, 1.0f);
    L_init_006A05F8(&list, mp_error_dialog_empty_text, 0.5f, 0.49f, 0.44f, 0.2f);
    A_init_006A05F8(&yes, text_get(0x102B), 0.4f, 0.6f, 0.6f, 0.05f);
    A_init_006A05F8(&no, text_get(0x102C), 0.6f, 0.6f, 0.6f, 0.05f);
    A_init_006A05F8(&ok, text_get(0x102D), 0.5f, 0.6f, 0.6f, 0.05f);
    A_init_006A05F8(&cancel, text_get(0x102E), 0.6f, 0.6f, 0.6f, 0.05f);
    A_init_006A05F8(&retry, text_get(0x102F), 0.36f, 0.6f, 0.6f, 0.05f);
    A_init_006A05F8(&lastButton, text_get(0xF5F), 0.6f, 0.6f, 0.6f, 0.05f);
    D_init_006A05F8(&page);
    *(s32 *)(screen + 0x2A8) = 0;
    page.itemCount = 8;
    page.items[0] = &title;
    page.items[1] = &list;
    page.items[2] = &yes;
    page.items[3] = &no;
    page.items[4] = &ok;
    page.items[5] = &cancel;
    page.items[6] = &retry;
    page.items[7] = &lastButton;
    mp_menu_build_items(screen, &page);
    *(s32 *)(screen + 0x2B0) = -1;
    *(s32 *)(screen + 0x2B4) = -1;
    *(s32 *)(screen + 0x2B8) = -1;
    *(s32 *)(screen + 0x2BC) = -1;
    *(s32 *)(screen + 0x2C4) = -1;
    *(s32 *)(screen + 0x2C8) = -1;
    *(s32 *)(screen + 0x2C0) = -1;
    *(u8 *)(screen + 0x2CC) = 0;
    return screen;
}
/* localdecomp:end func_L39_006A05F8 */

LINKER_REMNANT("asm/levels", func_L39_006A0948);
