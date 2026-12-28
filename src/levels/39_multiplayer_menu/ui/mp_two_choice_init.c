#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0069E5C0 */
extern u8 D_L39_0047D310[];
extern u8 D_L39_002483F0[];
extern f32 D_001DCCB8_sda;
extern f32 D_001DCCBC_sda;
extern f32 D_001DCCC0_sda;
extern f32 D_001DCCC4_sda;
extern f32 D_001DCCC8_sda;
__asm__(".extern D_001DCCB8_sda, 4");
__asm__(".extern D_001DCCBC_sda, 4");
__asm__(".extern D_001DCCC0_sda, 4");
__asm__(".extern D_001DCCC4_sda, 4");
__asm__(".extern D_001DCCC8_sda, 4");
void *func_L39_00688388(void *);
void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void func_L39_00689670(void *, void *);

typedef struct TwoChoiceItem {
    s32 type;
    u8 name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 pageId;
    s32 itemCount;
} TwoChoiceItem;

typedef struct TwoChoicePage {
    TwoChoiceItem header;
    TwoChoiceItem *first;
    TwoChoiceItem *second;
    u8 pad[0x178];
} TwoChoicePage;

/* Prepare the item description. */
static __inline__ void H_0069E5C0(struct MpMenuItemRecord *item, s32 text, f32 x, f32 y, f32 width, f32 height)
{
    item->item = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
}

/*
 * Screen 41 (two-choice popup). Build two centered actions whose captions are supplied by the
 * caller. Return the initialized screen.
 */
void *func_L39_0069E5C0(struct MpStatsScreen *screen) {
    TwoChoiceItem top;
    TwoChoiceItem bottom;
    TwoChoicePage page;
    TwoChoiceItem *second;
    TwoChoicePage *description;
    f32 half;

    func_L39_00688388(screen);
    {
        f32 x;
        f32 y;
        f32 width;
        screen->unk_60 = D_L39_0047D310;
        screen->unk_2A4 = &screen->unk_2B0;
        H_0069E5C0(&top, (s32)D_L39_002483F0, D_001DCCB8_sda, D_001DCCBC_sda + (D_001DCCC4_sda - D_001DCCC8_sda) * -0.5f * 0.5f, D_001DCCC0_sda - (D_001DCCC8_sda + D_001DCCC8_sda), 0.05f);
    }
    top.type = 1;
    second = &bottom;
    H_0069E5C0(second, (s32)D_L39_002483F0, D_001DCCB8_sda,
                      D_001DCCBC_sda + (D_001DCCC4_sda - D_001DCCC8_sda) * 0.5f * 0.5f,
                      D_001DCCC0_sda - (D_001DCCC8_sda + D_001DCCC8_sda), 0.05f);
    bottom.type = 1;
    description = &page;
    H_0069E5C0(&description->header, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    description->header.pageId = 0x2E;
    page.header.itemCount = 0;
    page.header.x = 0;
    page.header.y = 0;
    description->header.width = 1.0f;
    description->header.height = 1.0f;
    page.second = second;
    page.header.itemCount = 2;
    page.first = &top;
    func_L39_00689670(screen, description);
    return screen;
}
/* localdecomp:end func_L39_0069E5C0 */
