#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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

/* declared by functions of L39_006AF570.c, which this file was cut from */
typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
} MpLicenseAcceptRecord;
typedef struct {
    u8 pad0[0x30];
    MpLicenseAcceptRecord *f30;
    u8 pad34[0x54 - 0x34];
    void *f54;
} MpLicenseLobby;
extern MpLicenseLobby *mp_lobby_context;

/* localdecomp:start func_L39_006AF5D8 */
typedef struct {
    u8 pad0[0xD8];
    void (*setScroll)(void *, f32, f32);
} LicenseWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    LicenseWidgetMethods *methods;
} LicenseWidget;
extern s32 mp_menu_input(void *, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_license_clear_account(void *);
extern void mp_license_end_session(void *);
extern u8 mp_license_accepted __attribute__((section(".data")));
typedef struct {
    char _p0[0x284];
    s32 nextScreen;
} LicenseMenuStack;
__asm__(".extern D_L39_00247914, 16");
extern LicenseMenuStack *mp_menu_manager;
__asm__(".extern D_001DD524_sda, 4");
extern f32 D_001DD524_sda;

/* mp_license_input: (screen, event) Scroll the agreement, record acceptance and continue to
 * announcements, or decline and end the session. Return 1 for a handled event, 0 otherwise. */
s32 mp_license_input(u8 *screen, s32 event) {
    LicenseWidget *widget;
    f32 scrollLimit;

    if (mp_menu_input(screen, event) != 0) {
        return 1;
    }
    if (event == 8) {
        level_sound_play_now(4, 0, 0);
        mp_lobby_context->f30->f2C = 1;
        mp_license_accepted = 1;
        mp_menu_manager->nextScreen = 2;
        return 1;
    } else if (event == 6) {
        level_sound_play_now(0x17, 0, 0);
        mp_license_clear_account(screen);
        mp_license_end_session(screen);
        mp_menu_manager->nextScreen = 0x2C;
        return 1;
    } else if (event == 1 || event == 14) {
        *(f32 *)(screen + 0x2A8) += 0.03f;
        if (*(f32 *)(screen + 0x2A8) > 0.0f) {
            *(f32 *)(screen + 0x2A8) = 0.0f;
        }
        widget = *(LicenseWidget **)(screen + 0x114);
        widget->methods->setScroll(widget, 0.0f, *(f32 *)(screen + 0x2A8));
        return 1;
    } else if (event == 2 || event == 15) {
        if (*(f32 *)(screen + 0x2A8) < -50.0f) {
            *(f32 *)(screen + 0x2A8) = -50.0f;
        } else {
            scrollLimit = D_001DD524_sda;
            *(f32 *)(screen + 0x2A8) -= 0.03f;
            if (*(f32 *)(screen + 0x2A8) < scrollLimit) {
                *(f32 *)(screen + 0x2A8) = scrollLimit;
            }
            widget = *(LicenseWidget **)(screen + 0x114);
            widget->methods->setScroll(widget, 0.0f, *(f32 *)(screen + 0x2A8));
        }
        return 1;
    } else {
        if (event == 5) {
            return 1;
        }
        return 0;
    }
}
/* localdecomp:end func_L39_006AF5D8 */
