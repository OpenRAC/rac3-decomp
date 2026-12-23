#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} VT_006AEF20;
typedef struct {
    u8 pad0[0x60];
    VT_006AEF20 *vt;
} OBJ_006AEF20;

/* localdecomp:start func_L39_006AF168 */
typedef struct {
    s32 type;
    u8 text[0x34];
    f32 bounds[4];
} LicenseItem;
typedef struct {
    LicenseItem base;
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} LicenseLabel;
typedef struct {
    LicenseItem base;
    u8 text[0x400];
} LicenseLabel5;
typedef struct {
    LicenseItem base;
    s32 pageId;
    s32 itemCount;
    void *heading;
    void *body;
    u8 pad58[0x1D0 - 0x58];
} LicensePage;
extern u8 mp_license_methods[];
extern u8 D_L39_00248C28[];
extern u8 D_L39_00248C30[];
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);
extern u8 *text_get(s32);
extern void mp_strncpy(void *, void *, s32);

/* construct a label with its text and colour */
/* label_init_006AF168: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void label_init_006AF168(LicenseItem *item, u8 *text, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, (s32)text, x, y, width, height);
}

/* mp_license_init: (screen) Screen 20 (license agreement). Build a heading and a scrollable
 * text panel for the license. Return the initialized screen. */
void *mp_license_init(u8 *screen) {
    LicenseLabel heading;
    LicenseLabel5 body;
    LicensePage page;
    LicensePage *description;
    u8 *caption;
    s32 style = 0x21;

    mp_menu_init(screen);
    *(void **)(screen + 0x60) = mp_license_methods;
    *(void **)(screen + 0x2A4) = screen + 0x2AC;
    label_init_006AF168(&heading.base, D_L39_00248C28, 0.5f, 0.235f, 0.8f, 0.165f);
    heading.imageIndex = style;
    heading.base.type = 4;
    heading.textMode = 0;
    caption = text_get(0x117C);
    body.base.type = 0;
    mp_menu_item_init((u8 *)&body, (s32)D_L39_00248C30, 0.5f, 0.6f, 0.78f, 0.44f);
    body.base.type = 9;
    if (caption == 0) {
        body.text[0] = 0;
    } else {
        mp_strncpy(body.text, caption, 0x3FF);
        body.text[0x3FF] = 0;
    }
    description = &page;
    label_init_006AF168(&description->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    description->pageId = 0x2E;
    page.itemCount = 0;
    page.base.bounds[0] = 0.0f;
    page.base.bounds[1] = 0.0f;
    description->base.bounds[2] = 1.0f;
    description->base.bounds[3] = 1.0f;
    page.body = &body;
    page.itemCount = 2;
    page.heading = &heading;
    mp_menu_build_items(screen, description);
    return screen;
}
/* localdecomp:end func_L39_006AF168 */

LINKER_REMNANT("asm/levels", func_L39_006AF2E8);
