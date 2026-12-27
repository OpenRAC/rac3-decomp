#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L39_006AF570 */
typedef struct {
    u8 pad0[0xC0];
    void (*setContent)(void *, s32);
} LicenseWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    LicenseWidgetMethods *methods;
} LicenseWidget;
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern s32 mp_menu_slot_pop(void *);
extern void mp_news_clear_licence(void *);
extern void mp_menu_close(void *);
extern void font_colour_codes_enable(s32);

/* mp_license_close: (screen) Release the license text, pop the screen and restore the saved
 * display mode. */
void mp_license_close(struct MpMainMenuInputItem *screen) {
    LicenseWidget *widget;
    mp_menu_slot_pop(screen);
    widget = screen->widget;
    widget->methods->setContent(widget, 0);
    if (mp_lobby_context->account->unk_2C == 0) {
        mp_news_clear_licence(mp_lobby_context->news);
    }
    mp_menu_close(screen);
    font_colour_codes_enable(1);
}
/* localdecomp:end func_L39_006AF570 */
