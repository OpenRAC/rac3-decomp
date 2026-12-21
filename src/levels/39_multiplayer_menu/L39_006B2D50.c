#include "common.h"

/* localdecomp:start func_L39_006B2D50 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
} PasswordItem;

typedef struct {
    PasswordItem base;
    u8 pad48[8];
} PasswordData;

typedef struct {
    PasswordItem base;
    char str[0x50];
    u8 pad98[8];
} PasswordLabel;

typedef struct {
    PasswordItem base;
    char initialText[0xC8];
    s32 maxLength;
    u8 entryMode;
    u8 editFlag;
    u8 inputFlag;
    u8 pad117[9];
} PasswordLabel4;

typedef struct {
    PasswordItem base;
    s32 pageId;
    s32 itemCount;
    void *items[4];
    u8 pad60[0x1D0 - 0x60];
} PasswordPage;

extern u8 D_L39_0047E310[];
extern char D_L39_00248F00[];
extern char D_L39_00248F08[];
extern void *func_L39_00688388(void *);
extern void *func_00381FF0(s32);
extern void func_L39_0068CD28(u8 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void func_00120D28(char *, char *, s32);
extern void func_L39_00689670(void *, void *);

/* lab_006B2D50: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006B2D50(PasswordItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
}

/* A_init_006B2D50: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006B2D50(PasswordData *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006B2D50(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* L_init_006B2D50: (item, text, x, y, width, height, content) Prepare the text display
 * description. */
static __inline__ void L_init_006B2D50(PasswordLabel *item, void *text, f32 x, f32 y, f32 width, f32 height, char *content) {
    lab_006B2D50(&item->base, text, x, y, width, height);
    item->base.type = 7;
    if (content != 0) {
        func_00120D28(item->str, content, 0x4F);
        item->str[0x4F] = 0;
    } else {
        item->str[0] = 0;
    }
}

/* T_init_006B2D50: (item, text, x, y, width, height, initialText, limit, entryMode, editFlag,
 * inputFlag) Prepare the edit field description. */
static __inline__ void T_init_006B2D50(PasswordLabel4 *item, void *text, f32 x, f32 y, f32 width, f32 height, char *initialText, s32 limit, u8 entryMode, u8 editFlag, u8 inputFlag) {
    lab_006B2D50(&item->base, text, x, y, width, height);
    item->base.type = 8;
    if (initialText == 0) {
        item->initialText[0] = 0;
    } else {
        func_00120D28(item->initialText, initialText, 0xC7);
        item->initialText[0xC7] = 0;
    }
    item->entryMode = entryMode;
    item->maxLength = limit;
    item->editFlag = editFlag;
    item->inputFlag = inputFlag;
}

/* D_init_006B2D50: (page) Prepare the page description. */
static __inline__ void D_init_006B2D50(PasswordPage *page) {
    lab_006B2D50(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_password_init: (storage) Screen 26 (password popup). Build a title, password entry and two
 * actions. Return the initialized screen. */
void *func_L39_006B2D50(s32 storage) {
    u8 *screen = (u8 *)storage;
    PasswordLabel title;
    PasswordLabel4 entry;
    PasswordData accept, cancel;
    PasswordPage page;

    func_L39_00688388(screen);
    *(u8 **)(screen + 0x60) = D_L39_0047E310;
    *(u8 **)(screen + 0x2A4) = screen + 0x2B0;

    L_init_006B2D50(&title, D_L39_00248F00, 0.5f, 0.3f, 0.475f, 0.485f, func_00381FF0(0x1183));
    T_init_006B2D50(&entry, func_00381FF0(0xF5D), 0.502f, 0.705f, 0.475f, 0.485f, D_L39_00248F08, 0xE, 0, 0, 0);
    A_init_006B2D50(&accept, func_00381FF0(0x102D), 0.2f, 0.25f, 1.0f, 1.0f);
    A_init_006B2D50(&cancel, func_00381FF0(0x102E), 0.2f, 0.3f, 1.0f, 1.0f);
    D_init_006B2D50(&page);
    page.items[0] = &title;
    page.items[1] = &entry;
    page.items[2] = &accept;
    page.items[3] = &cancel;
    page.itemCount = 4;
    func_L39_00689670(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_006B2D50 */

LINKER_REMNANT("asm/levels", func_L39_006B2FC0);
