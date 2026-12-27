#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006B9008 */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 name[0x34];
    /* 0x38 */ f32 x;
    /* 0x3C */ f32 y;
    /* 0x40 */ f32 width;
    /* 0x44 */ f32 height;
} RecentItem;
typedef struct {
    /* 0x00 */ RecentItem base;
    /* 0x48 */ u8 pad48[8];
} RecentRow;
typedef struct {
    /* 0x000 */ RecentItem base;
    /* 0x048 */ u8 initialText;
    /* 0x049 */ u8 pad49[0xC7];
    /* 0x110 */ s32 maxLength;
    /* 0x114 */ u8 entryMode;
    /* 0x115 */ u8 editFlag;
    /* 0x116 */ u8 inputFlag;
    /* 0x117 */ u8 pad117[9];
} RecentLabel;
typedef struct {
    /* 0x00 */ RecentItem base;
    /* 0x48 */ f32 u0;
    /* 0x4C */ f32 u1;
    /* 0x50 */ f32 v0;
    /* 0x54 */ f32 v1;
    /* 0x58 */ s32 imageId;
    /* 0x5C */ s32 color;
} RecentChoice;
typedef struct {
    /* 0x000 */ RecentItem base;
    /* 0x048 */ s32 pageId;
    /* 0x04C */ s32 itemCount;
    /* 0x050 */ void *items[96];
} RecentPage;

extern u8 mp_recent_methods[];
__asm__(".extern D_001DDC54_sda, 4");
extern f32 D_001DDC54_sda;
__asm__(".extern D_001DDC58_sda, 4");
extern f32 D_001DDC58_sda;
__asm__(".extern D_001DDC5C_sda, 4");
extern f32 D_001DDC5C_sda;
__asm__(".extern D_001DDC60_sda, 4");
extern f32 D_001DDC60_sda;
__asm__(".extern D_001DDC64_sda, 4");
extern f32 D_001DDC64_sda;
__asm__(".extern D_001DDC68_sda, 4");
extern f32 D_001DDC68_sda;
__asm__(".extern D_001DDC6C_sda, 4");
extern f32 D_001DDC6C_sda;
__asm__(".extern D_001DDC70_sda, 4");
extern f32 D_001DDC70_sda;
__asm__(".extern D_001DDC74_sda, 4");
extern f32 D_001DDC74_sda;
__asm__(".extern D_001DDC78_sda, 4");
extern f32 D_001DDC78_sda;
__asm__(".extern D_001DDC7C_sda, 4");
extern f32 D_001DDC7C_sda;
__asm__(".extern D_001DDC90_sda, 4");
extern u8 D_001DDC90_sda[] __attribute__((section(".sdata")));
extern void mp_menu_item_init(void *, u8 *, f32, f32, f32, f32);

/* Prepare the base item description. */
static __inline__ void base_006B9008(RecentItem *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init(item, text, x, y, width, height);
}

/* Prepare the label description. */
static __inline__ void row_006B9008(RecentRow *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    base_006B9008(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* Prepare the edit field description. */
static __inline__ void big_006B9008(RecentLabel *item, u8 *text, f32 x, f32 y, f32 width, f32 height, s32 mode, s32 editFlag, s32 maxLength) {
    base_006B9008(&item->base, text, x, y, width, height);
    item->base.type = 8;
    item->initialText = 0;
    item->entryMode = mode;
    item->maxLength = maxLength;
    item->editFlag = editFlag;
    item->inputFlag = 0;
}

/* Prepare the item description. */
static __inline__ void quad_006B9008(RecentChoice *item, f32 x, f32 y, f32 width, f32 height) {
    base_006B9008(&item->base, D_001DDC90_sda, x, y, width, height);
    item->base.type = 0xC;
    item->imageId = 0xED26;
    item->u0 = 0.0f;
    item->v0 = 0.0f;
    item->u1 = 1.0f;
    item->v1 = 1.0f;
    item->color = 0x706EC8FF;
}

/* Prepare the page description. */
static __inline__ void root_006B9008(RecentPage *page) {
    base_006B9008(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0.0f;
    page->base.y = 0.0f;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/*
 * Screen 30 (Recent Players). Build eleven player rows, the details panel and four skill markers.
 * Return the initialized screen.
 */
void *mp_recent_init(const s32 storage) {
    struct MpStatsScreen *screen = storage;
    extern void mp_menu_init(void *);
    extern u8 *text_get(s32);
    extern void mp_menu_build_items(void *, void *);
    RecentRow names[12];
    RecentLabel details[11];
    RecentChoice stars[4];
    RecentPage root;
    register void *index __asm__("$20"); /* FAKEMATCH: holds &quad[1]; see the asm after quad[1] */
    u8 *emptyText; /* FAKEMATCH: second name for D_001DDC90_sda (rows 1, 2, 5, 7, 10); frees a callee-saved reg so big[7] is local-allocated (30 -> 11) */

    mp_menu_init(screen);
    screen->unk_60 = mp_recent_methods;
    screen->unk_2A4 = &screen->unk_2B4;
    emptyText = D_001DDC90_sda;
    row_006B9008(&names[0], text_get(0x10ED), D_001DDC54_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -5.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[1], emptyText, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -4.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[2], emptyText, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -3.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[3], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -2.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[4], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -1.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[5], emptyText, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -0.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[6], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 0.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[7], emptyText, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 1.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[8], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 2.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[9], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 3.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[10], emptyText, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 4.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&names[11], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 5.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    big_006B9008(&details[0], text_get(0xF8A), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -5.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[1], text_get(0x10FC), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -4.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[2], text_get(0x1322), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -3.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[3], text_get(0x1101), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -2.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[4], text_get(0x160B), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[5], text_get(0x12A4), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 0.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[6], text_get(0x1334), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 1.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[7], text_get(0x1335), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 2.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[8], text_get(0x1336), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 3.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[9], text_get(0x1337), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 4.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&details[10], text_get(0x133E), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 5.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    quad_006B9008(&stars[0],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 0.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    quad_006B9008(&stars[1],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 1.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    /* FAKEMATCH: empty asm ties quad[1]'s address pseudo to $20 (matching constraint gives local-alloc a copy
     * suggestion, so big[7] gets $s3 and quad[1] $s4 as in retail); the "m" input keeps it after quad[1]'s last
     * store so sched1 does not hoist it (11 -> MATCH) */
    __asm__("" : "=r"(index) : "0"(&stars[1]), "m"(stars[1].color));
    quad_006B9008(&stars[2],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 2.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    quad_006B9008(&stars[3],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 3.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    root_006B9008(&root);
    root.itemCount = 27;
    root.items[0] = &names[0];
    root.items[1] = &names[1];
    root.items[2] = &names[2];
    root.items[3] = &names[3];
    root.items[4] = &names[4];
    root.items[5] = &names[5];
    root.items[6] = &names[6];
    root.items[7] = &names[7];
    root.items[8] = &names[8];
    root.items[9] = &names[9];
    root.items[10] = &names[10];
    root.items[11] = &names[11];
    root.items[12] = &details[0];
    root.items[13] = &details[1];
    root.items[14] = &details[2];
    root.items[15] = &details[3];
    root.items[16] = &details[4];
    root.items[17] = &details[5];
    root.items[18] = &details[6];
    root.items[19] = &details[7];
    root.items[20] = &details[8];
    root.items[21] = &details[9];
    root.items[22] = &details[10];
    root.items[23] = &stars[0];
    root.items[24] = index; /* FAKEMATCH: &quad[1] through the $20 pin */
    root.items[25] = &stars[2];
    root.items[26] = &stars[3];
    mp_menu_build_items(screen, &root);
    return screen;
}
/* localdecomp:end func_L39_006B9008 */

LINKER_REMNANT("asm/levels", func_L39_006B9F50);
