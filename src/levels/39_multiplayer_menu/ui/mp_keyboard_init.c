#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006A9160 */
typedef struct {
    s32 type;
    char text[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} KeyboardItem;

typedef struct {
    KeyboardItem base;
    u8 pad48[8];
} KeyboardData;

typedef struct {
    KeyboardItem base;
    char name[0x50];
} KeyboardLabel;

typedef struct {
    KeyboardItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} KeyboardPage;

extern u8 D_L39_00248978[];
extern u8 mp_keyboard_methods[];
extern void *mp_menu_init(void *);
extern s32 text_get(s32);
extern void mp_menu_item_init(u8 *, void *, f32, f32, f32, f32);
extern void mp_strncpy(void *, void *, s32);
extern void mp_menu_build_items(void *, void *);

/* lab_006A9160: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006A9160(KeyboardItem *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* A_init_006A9160: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_006A9160(KeyboardData *item, void *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A9160(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* N_init_006A9160: (item, text, x, y, width, height) Prepare the text display description. */
static __inline__ void N_init_006A9160(KeyboardLabel *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A9160(&item->base, text, x, y, width, height);
    item->base.type = 7;
    if (text != 0) {
        mp_strncpy(item->name, text, 0x4F);
        item->name[0x4F] = 0;
    } else {
        item->name[0] = 0;
    }
}

/* D_init_006A9160: (page) Prepare the page description. */
static __inline__ void D_init_006A9160(KeyboardPage *page) {
    lab_006A9160(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_keyboard_init: (screen) Screen 19 (keyboard). Build the title, edit display and 52 key
 * widgets and invalidate auxiliary element ids. Return the initialized screen. */
void *mp_keyboard_init(u8 *screen)
{
    KeyboardData title;
    KeyboardLabel header;
    KeyboardData lines[52];
    KeyboardPage page;

    mp_menu_init(screen);
    *(s32 *)(screen + 0x2AC) = 0;
    *(s32 *)(screen + 0x2B0) = 0;
    *(s32 *)(screen + 0x2B4) = 0;
    *(u8 **)(screen + 0x60) = mp_keyboard_methods;
    *(u8 **)(screen + 0x2A4) = screen + 0x3C0;

    A_init_006A9160(&title, (void *)text_get(0xFDF), 0.5f, 0.45f, 1.0f, 1.0f);
    N_init_006A9160(&header, (char *)D_L39_00248978, 0.2f, 0.55f, 1.0f, 1.0f);
    A_init_006A9160(&lines[0], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[1], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[2], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[3], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[4], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[5], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[6], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[7], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[8], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[9], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[10], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[11], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[12], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[13], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[14], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[15], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[16], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[17], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[18], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[19], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[20], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[21], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[22], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[23], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[24], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[25], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[26], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[27], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[28], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[29], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[30], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[31], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[32], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[33], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[34], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[35], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[36], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[37], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[38], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[39], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[40], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[41], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[42], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[43], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[44], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[45], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[46], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[47], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[48], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[49], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[50], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    A_init_006A9160(&lines[51], D_L39_00248978, 0.0f, 0.0f, 1.0f, 1.0f);
    D_init_006A9160(&page);
    page.itemCount = 0x36;
    page.items[0] = &title;
    page.items[1] = &header;
    page.items[2] = &lines[0];
    page.items[3] = &lines[1];
    page.items[4] = &lines[2];
    page.items[5] = &lines[3];
    page.items[6] = &lines[4];
    page.items[7] = &lines[5];
    page.items[8] = &lines[6];
    page.items[9] = &lines[7];
    page.items[10] = &lines[8];
    page.items[11] = &lines[9];
    page.items[12] = &lines[10];
    page.items[13] = &lines[11];
    page.items[14] = &lines[12];
    page.items[15] = &lines[13];
    page.items[16] = &lines[14];
    page.items[17] = &lines[15];
    page.items[18] = &lines[16];
    page.items[19] = &lines[17];
    page.items[20] = &lines[18];
    page.items[21] = &lines[19];
    page.items[22] = &lines[20];
    page.items[23] = &lines[21];
    page.items[24] = &lines[22];
    page.items[25] = &lines[23];
    page.items[26] = &lines[24];
    page.items[27] = &lines[25];
    page.items[28] = &lines[26];
    page.items[29] = &lines[27];
    page.items[30] = &lines[28];
    page.items[31] = &lines[29];
    page.items[32] = &lines[30];
    page.items[33] = &lines[31];
    page.items[34] = &lines[32];
    page.items[35] = &lines[33];
    page.items[36] = &lines[34];
    page.items[37] = &lines[35];
    page.items[38] = &lines[36];
    page.items[39] = &lines[37];
    page.items[40] = &lines[38];
    page.items[41] = &lines[39];
    page.items[42] = &lines[40];
    page.items[43] = &lines[41];
    page.items[44] = &lines[42];
    page.items[45] = &lines[43];
    page.items[46] = &lines[44];
    page.items[50] = &lines[45];
    page.items[49] = &lines[46];
    page.items[48] = &lines[47];
    page.items[47] = &lines[48];
    page.items[51] = &lines[49];
    page.items[52] = &lines[50];
    page.items[53] = &lines[51];

    *(s32 *)(screen + 0x394) = 0xC8;
    *(s32 *)(screen + 0x39C) = -1;
    *(s32 *)(screen + 0x3A0) = -1;
    *(s32 *)(screen + 0x3A4) = -1;
    *(s32 *)(screen + 0x3A8) = -1;
    *(s32 *)(screen + 0x3AC) = -1;
    *(s32 *)(screen + 0x390) = 0;
    *(s32 *)(screen + 0x3B4) = -1;
    *(s32 *)(screen + 0x3B0) = -1;
    *(s32 *)(screen + 0x3B8) = -1;
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_006A9160 */
