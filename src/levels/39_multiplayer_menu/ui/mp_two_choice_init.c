#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069E5C0 */
extern u8 mp_two_choice_methods[];
extern u8 mp_two_choice_empty_text[];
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
void *mp_menu_init(void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void mp_menu_build_items(void *, void *);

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

/* H_0069E5C0: (item, text, x, y, width, height) Prepare the item description. */
static __inline__ void H_0069E5C0(void *item, s32 text, f32 x, f32 y, f32 width, f32 height)
{
    *(s32 *)item = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* mp_two_choice_init: (screen) Screen 41 (two-choice popup). Build two centered actions whose
 * captions are supplied by the caller. Return the initialized screen. */
void *mp_two_choice_init(u8 *screen) {
    TwoChoiceItem top;
    TwoChoiceItem bottom;
    TwoChoicePage page;
    TwoChoiceItem *second;
    TwoChoicePage *description;
    f32 half = 0.5f;

    mp_menu_init(screen);
    {
        f32 x = D_001DCCB8_sda;
        f32 y = D_001DCCBC_sda + (D_001DCCC4_sda - D_001DCCC8_sda) * -0.5f * half;
        f32 width = D_001DCCC0_sda - (D_001DCCC8_sda + D_001DCCC8_sda);
        *(void **)(screen + 0x60) = mp_two_choice_methods;
        *(void **)(screen + 0x2A4) = screen + 0x2B0;
        H_0069E5C0(&top, (s32)mp_two_choice_empty_text, x, y, width, 0.05f);
    }
    top.type = 1;
    second = &bottom;
    H_0069E5C0(second, (s32)mp_two_choice_empty_text, D_001DCCB8_sda,
                      D_001DCCBC_sda + (D_001DCCC4_sda - D_001DCCC8_sda) * half * half,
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
    mp_menu_build_items(screen, description);
    return screen;
}
/* localdecomp:end func_L39_0069E5C0 */
