#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"


/* declared by functions of L39_006AF570.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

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
__asm__(".extern D_L39_00247914, 16");
extern struct MpMenuManager *mp_menu_manager;
__asm__(".extern D_001DD524_sda, 4");
extern f32 D_001DD524_sda;

/* mp_license_input: (screen, event) Scroll the agreement, record acceptance and continue to
 * announcements, or decline and end the session. Return 1 for a handled event, 0 otherwise. */
s32 mp_license_input(struct MpMainMenuInputItem *screen, s32 event) {
    LicenseWidget *widget;
    f32 scrollLimit;

    if (mp_menu_input(screen, event) != 0) {
        return 1;
    }
    if (event == 8) {
        level_sound_play_now(4, 0, 0);
        mp_lobby_context->account->unk_2C = 1;
        mp_license_accepted = 1;
        mp_menu_manager->goto_id = 2;
        return 1;
    } else if (event == 6) {
        level_sound_play_now(0x17, 0, 0);
        mp_license_clear_account(screen);
        mp_license_end_session(screen);
        mp_menu_manager->goto_id = 0x2C;
        return 1;
    } else if (event == 1 || event == 14) {
        screen->unk_2A8 += 0.03f;
        if (screen->unk_2A8 > 0.0f) {
            screen->unk_2A8 = 0.0f;
        }
        widget = screen->widget;
        widget->methods->setScroll(widget, 0.0f, screen->unk_2A8);
        return 1;
    } else if (event == 2 || event == 15) {
        if (screen->unk_2A8 < -50.0f) {
            screen->unk_2A8 = -50.0f;
        } else {
            scrollLimit = D_001DD524_sda;
            screen->unk_2A8 -= 0.03f;
            if (screen->unk_2A8 < scrollLimit) {
                screen->unk_2A8 = scrollLimit;
            }
            widget = screen->widget;
            widget->methods->setScroll(widget, 0.0f, screen->unk_2A8);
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
