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

/* localdecomp:start func_L39_006AF318 */
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
    u8 pad20[0x40 - 0x20];
    void (*setFont)(void *, s32);
    u8 pad44[0xB8 - 0x44];
    void (*setEditText)(void *, s32);
    u8 padBC[0xC0 - 0xBC];
    void (*setContent)(void *, u8 *);
} LicenseWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    LicenseWidgetMethods *methods;
} LicenseWidget;
typedef struct {
    u8 pad0[0x54];
    void *policy;
} LicensePolicyData;
__asm__(".extern D_L39_0024D760, 16");
extern LicensePolicyData *mp_lobby_context;
extern s32 text_get(s32);
extern void func_L01_0040FDE0(s32);
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern u8 *mp_news_get_licence(void *, s32);
extern s32 mp_strlen(u8 *);

/* mp_license_open: (screen) Screen 20 (license agreement). Fetch the license from the lobby and
 * position the text at the top. */
void mp_license_open(u8 *screen) {
    LicenseWidget *widget;
    u8 *text;
    s32 len;
    s32 i;

    func_L01_0040FDE0(0);
    mp_menu_slot_push(0x350000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xFFA));
    mp_menu_set_footer_left(screen, text_get(0x1399));
    mp_menu_footer_centre_set(screen, text_get(0x1924), 0x706EC8FF, 0.7f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0x139A));
    mp_menu_status_line_hide(screen);
    mp_menu_scroll_arrow_set(screen, 0, 0.5f, 0.235f, 0.82f, 0.185f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.5f, 0.6f, 0.82f, 0.52f, 0x332299DE);
    mp_menu_row_text_set(screen, 0, 0x331465B7, 0.5f, 0.36000004f, 0.48f, 0.78f);
    mp_menu_enter(screen);
    widget = *(LicenseWidget **)(screen + 0x114);
    widget->methods->setEditText(*(LicenseWidget **)(screen + 0x114), text_get(0x117C));
    (*(LicenseWidget **)(screen + 0x114))->methods->setState(*(LicenseWidget **)(screen + 0x114), 2, 0);
    (*(LicenseWidget **)(screen + 0x114))->methods->setFont(*(LicenseWidget **)(screen + 0x114), 1);
    text = mp_news_get_licence(mp_lobby_context->policy, 0);
    if (text != 0) {
        len = mp_strlen(text);
        for (i = 0; i < len; i++) {
            if (text[i + 1] == '\n') {
                text[i] = ' ';
                text[i + 1] = 1;
                i++;
            }
        }
        (*(LicenseWidget **)(screen + 0x114))->methods->setContent(*(LicenseWidget **)(screen + 0x114), text);
    }
    *(s32 *)(screen + 0x2A8) = 0;
}
/* localdecomp:end func_L39_006AF318 */
